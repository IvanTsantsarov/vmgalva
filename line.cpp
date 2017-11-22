#include <QGraphicsScene>

#include "line.h"
#include "task.h"
#include "package.h"
#include "crane.h"
#include "logger.h"
#include "serial.h"
#include "pool.h"
#include "manifacture.h"

#define PRODUCTION_RPM 6

#define CRANE_FRONT_COLOR QColor(183, 78, 78)
#define CRANE_BACK_COLOR QColor(78, 78, 183)

Line::Line(QGraphicsScene* scene, float width, float height, float minDistPool)
{
	mScene = scene;
	mSize = QSize(width, height);
	mMinDistPool = minDistPool;

	mCranes[(uchar)CraneIndex::Front] = new Crane("Преден манип.", CRANE_FRONT_COLOR, (uchar)CraneIndex::Front, QPointF(50, 0), scene);
	mCranes[(uchar)CraneIndex::Back] = new Crane("Заден манип.", CRANE_BACK_COLOR, (uchar)CraneIndex::Back, QPointF(200, 0), scene);

	mSerial = new Serial();
}

Line::~Line()
{
	delete mSerial;
}

void Line::simEnable(bool is)
{
	mSerial->sendInt(Cmd::Simulation, (int)is);
}

void Line::simSetSpeed(float k)
{
	mSimSpeed = k;
	mSerial->sendFloat(Cmd::SimulationSpeed, k);
}

bool Line::setMode(const Line::Mode m)
{
	if( m == mMode)
		return true;

	for(uchar i = 0; i < CRANES_COUNT; i ++)
	{
		mCranes[i]->taskCancelAll(mSerial);
		mCranes[i]->showAreaStart(false);
	}

	mIsReadyForAuto = false;
	mMode = m;
	return true;
}

int Line::addPool(uint op, float distance)
{
	int minDist = mPools.size() ? mPools.last()->distance() + mMinDistPool : mMinDistPool;
	if( distance < minDist )
	{
		gLog.error(QString("Ваната трябва да бъде на минимално разстояние от %1 см!").arg(minDist) );
		return -1;
	}

	Pool* pool = new Pool( mPools.size(), (Pool::Operation)op, QPointF(distance, mSize.height()), mScene );
	mPools.append(pool);

	return mPools.size()-1;
}

int Line::addPackage(int poolIndex, const QString& manifacture, uint initialSeconds)
{
	Manifacture* manifactureObject = new Manifacture();
	manifactureObject->load(manifacture);

	if( poolIndex < 0 )
	{
		if( !mCrane)
			return -1;

		if( mCrane->package())
			return -1;

		Package* package = new Package(mCrane->pos(), mScene, manifactureObject);
		mCrane->attach(package);
		return -1;
	}

	if( (uint)poolIndex >= (uint)mPools.size() )
		return -1;

	Pool* p = pool(poolIndex);
	if(p->package())
		return -1;

	Package* package = new Package(p->center(), mScene, manifactureObject);
	mPackages.append(package);
	p->dropPackage(package, initialSeconds);
	return mIndexPackage ++;
}

bool Line::removePackage(int poolIndex)
{
	Package* pack = nullptr;
	if( poolIndex < 0)
	{
		if( !mCrane )
			return -1;

		pack = mCrane->package();
		mCrane->detach();
	}else
	{
		Q_ASSERT( pool(poolIndex) );
		pack = pool(poolIndex)->package();
		if( pack )
			pool(poolIndex)->pickPackage();
	}

	if( !pack)
		return false;

	mPackages.removeOne(pack);
	delete pack;
	return true;
}

bool Line::removePool(uint index)
{
	if(index >= (uint) mPools.count())
		return false;

	delete mPools[index];
	mPools.removeAt(index);
	return true;
}

bool Line::startPool(const uint index, bool isOn)
{
	if( index > (uint)mPools.size() )
		return false;

	if( isOn)
		mPools[index]->setRotation(-PRODUCTION_RPM);
	else
		mPools[index]->setRotation(0);

	return true;
}


void Line::deselectAllPools()
{
	foreach (Pool* p, mPools)
		p->markSelected(false);
}


bool Line::selectPool(const uint index)
{
	if( index >= (uint)mPools.size() )
		return false;
	deselectAllPools();
	mPools[index]->markSelected();
	return true;
}

int Line::selectedPool()
{
	for( int i = 0; i < mPools.count(); i ++ )
		if( mPools[i]->isSelected())
			return i;

	return -1;
}


bool Line::hoverPool(const uint index)
{
	if( index >= (uint)mPools.size() )
		return false;
	mPools[index]->markSelected();
	return true;
}

int Line::poolsCount()
{
	return mPools.size();
}

int Line::packagesCount()
{
	return mPackages.size();
}

Pool* Line::pool(const uint index)
{
	if( index >= (uint)mPools.size() )
		return nullptr;
	return mPools[index];
}

Crane* Line::crane(CraneIndex index)
{
	Q_ASSERT( CRANES_COUNT > (uchar)index);
	return mCranes[(uchar) index];
}

void Line::sendParams()
{
	// send crane parameters
	for( uchar i = 0; i < CRANES_COUNT; i ++)
		mCranes[i]->sendParams(mSerial);
}

void Line::commandReady()
{
	Crane* c = mCranes[mSerial->index()];
	switch(mSerial->cmd())
	{
		case Cmd::CraneH:
			c->setVisualX( mSerial->toFloat() );
			gLog.ensureVisible(c->rect(), true);
		break;

		case Cmd::CraneV:
			c->setVisualY( mSerial->toFloat() );
			gLog.ensureVisible(c->rect(), true);
		break;

		case Cmd::CraneArrivedH:
			c->onPathNode(true, gLog.msec(), mSerial);
		break;

		case Cmd::CraneArrivedV:
			c->onPathNode(false, gLog.msec(), mSerial);
		break;

		case Cmd::MemFree:
			gLog.info(QString("Free mem:%1").arg(mSerial->toInt()));
		break;

		default:
		break;
	}
}



void Line::update()
{
	if( !mSerial->isOK())
		return;

	for( uchar i = 0; i < CRANES_COUNT; i ++ )
	{
		Crane* c = mCranes[i];
		c->pathUpdate(gLog.msec(), mSerial);

		if( !c->isPath() )
			if( (c->tasksAvailable() || c->currentTask().isValid()) && Task::Status::Error == c->taskNext())
			{
				gLog.error(QString("%1 грешка '%2' при задача '%3'")
						   .arg(c->name())
						   .arg(c->currentTask().errorString())
						   .arg(c->currentTask().typeString()) );
			}
	}

	// manage start rects
	if( !mIsReadyForAuto && (Mode::SemiAuto == mMode || Mode::Auto == mMode) )
	{
		mIsReadyForAuto = true;
		for(uchar i = 0; i < CRANES_COUNT; i ++)
		{

			if( !mCranes[i]->checkAreaStart() )
			{
				mCranes[i]->showAreaStart(true);
				mIsReadyForAuto = false;
			}else
				mCranes[i]->showAreaStart(false);
		}
	}

	while( mSerial->update() )
		commandReady();

	foreach (Pool* p, mPools)
		p->update();
}

QPointF Line::cranePos()
{
	return mCrane->pos();
}


bool Line::isReadyForAuto()
{
	return mIsReadyForAuto;
}

void Line::craneMoveH(int dir)
{
	if( !mCrane) return;
	mCrane->pathClear();
	mSerial->sendInt(Cmd::CraneMoveH, dir, mCrane->index());
}

void Line::craneMoveV(int dir)
{
	if( !mCrane) return;
	mCrane->pathClear();
	mSerial->sendInt(Cmd::CraneMoveV, dir, mCrane->index());
}

bool Line::craneTaskCheck(int poolIndex)
{
	return mCrane && isReadyForAuto() && pool(poolIndex);
}

bool Line::cranePick(int fromPool)
{
	if( !craneTaskCheck(fromPool) )
		return false;

	mCrane->taskPick(pool(fromPool), pool(fromPool)->operation() == Pool::Operation::Loading ? 0 : 5000);
	return true;
}

bool Line::craneDrop(int atPool)
{
	if( !craneTaskCheck(atPool) )
		return false;

	mCrane->taskDrop(pool(atPool));
	return true;
}

bool Line::craneDropick(int atPool, uint secDown, uint secDry)
{
	if( !craneTaskCheck(atPool) )
		return false;

	mCrane->taskDropick(pool(atPool), secDry * 1000, secDown * 1000);
	return true;
}

bool Line::craneDropret(int atPool)
{
	if( !craneTaskCheck(atPool) )
		return false;

	mCrane->taskDropret(pool(atPool));
	return true;
}

bool Line::craneGoto(int atPool)
{
	if( !craneTaskCheck(atPool) )
		return false;

	mCrane->taskGoto(pool(atPool));
	return true;

}

void Line::craneCancelCurrentTask()
{
	if( !mCrane) return;
	mCrane->taskCancelCurrent(mSerial);
}

void Line::craneCancelAllTasks()
{
	if( !mCrane) return;
	mCrane->taskCancelAll(mSerial);
}

void Line::craneSelect(CraneIndex crane)
{
	mCurrentCrane = crane;
	mCrane = mCranes[(uchar)crane];
}

Crane*Line::craneSelected()
{
	return mCrane;
}


bool Line::cranePool(Crane* c, Pool* p)
{
	mCrane->taskGoto(p);
	return false;
}
