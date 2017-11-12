#include <QGraphicsScene>


#include "line.h"
#include "task.h"
#include "package.h"
#include "crane.h"
#include "mainwindow.h"
#include "serial.h"
#include "pool.h"

#define PRODUCTION_RPM 6

#define CRANE_FRONT_COLOR QColor(183, 78, 78)
#define CRANE_BACK_COLOR QColor(78, 78, 183)

Line::Line(QGraphicsScene* scene, float width, float height, float minDistPool,
		   float craneMinH, float craneMaxH, float craneMinV, float craneMaxV,
		   float craneLoadV, float craneEmptyV, float craneDropV, float craneApproach)
{
	mScene = scene;
	mSize = QSize(width, height);
	mMinDistPool = minDistPool;

	Crane::Params craneParams;
	craneParams.mArea = QRectF( QPointF(craneMinH, craneMinV), QPoint(craneMaxH, craneMaxV) );
	craneParams.mLoadV = craneLoadV;
	craneParams.mEmptyV = craneEmptyV;
	craneParams.mDropV = craneDropV;
	craneParams.mApprH = craneApproach;

	mCranes[(uchar)CraneIndex::Front] = new Crane("Преден манип.", CRANE_FRONT_COLOR, (uchar)CraneIndex::Front, QPointF(50, 0), scene, craneParams);
	mCranes[(uchar)CraneIndex::Back] = new Crane("Заден манип.", CRANE_BACK_COLOR, (uchar)CraneIndex::Back, QPointF(200, 0), scene, craneParams);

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
		mCranes[i]->showStartRect(false);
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
		gMainWindow->msgError(QString("Ваната трябва да бъде на минимално разстояние от %1 см!").arg(minDist) );
		return -1;
	}

	Pool* pool = new Pool( mPools.size(), (Pool::Operation)op, QPointF(distance, mSize.height()), mScene );
	mPools.append(pool);

	return mPools.size()-1;
}

int Line::addPackage(int poolIndex, uint initialSeconds)
{
	if( poolIndex < 0 )
	{
		if( !mCrane)
			return -1;

		if( mCrane->package())
			return -1;

		Package* package = new Package(mCrane->pos(), mScene);
		mCrane->attach(package);
		return -1;
	}

	if( (uint)poolIndex >= (uint)mPools.size() )
		return -1;

	Pool* p = pool(poolIndex);
	if(p->package())
		return -1;

	Package* package = new Package(p->center(), mScene);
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

void Line::commandReady()
{
	switch(mSerial->cmd())
	{
		case Cmd::CraneH: mCranes[mSerial->index()]->setVisualX( mSerial->toFloat() ); break;
		case Cmd::CraneV: mCranes[mSerial->index()]->setVisualY( mSerial->toFloat() ); break;
		case Cmd::CraneArrivedH: mCranes[mSerial->index()]->onPathNode(true, gMainWindow->msec(), mSerial); break;
		case Cmd::CraneArrivedV: mCranes[mSerial->index()]->onPathNode(false, gMainWindow->msec(), mSerial); break;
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
		c->pathUpdate(gMainWindow->msec(), mSerial);

		if( !c->isPath() )
		{
			Task::Status status = c->taskNext();
			switch(status)
			{
				case Task::Status::Error:
					gMainWindow->outputError(QString("%1 %2").arg(c->name()).arg(c->currentTask().makeInfo()));
				break;
				case Task::Status::Working:
				break;
				case Task::Status::NoTask:
				break;
			}
		}else
			gMainWindow->ensureVisible(mCranes[i]->rect(), true);
	}

	// manage start rects
	if( !mIsReadyForAuto && (Mode::SemiAuto == mMode || Mode::Auto == mMode) )
	{
		mIsReadyForAuto = true;
		for(uchar i = 0; i < CRANES_COUNT; i ++)
		{

			if( !mCranes[i]->checkStartRect() )
			{
				mCranes[i]->showStartRect(true);
				mIsReadyForAuto = false;
			}else
				mCranes[i]->showStartRect(false);
		}
	}

	while( mSerial->update() )
		commandReady();

	foreach (Pool* p, mPools)
		p->update();
}

void Line::updateSerialSetup()
{
	if( mSerial->isOK() )
		return;

	if( !mSerial->findCorrect())
		gMainWindow->setStatus("Not connected!");
	else
	{
		gMainWindow->onConnected();

		// send crane parameters
		for( uchar i = 0; i < CRANES_COUNT; i ++)
		{
			Crane::Params p = mCranes[i]->params();
			mSerial->sendFloat(Cmd::CraneMinH, p.mArea.left(), i);
			mSerial->sendFloat(Cmd::CraneMaxH, p.mArea.right(), i);
			mSerial->sendFloat(Cmd::CraneMinV, p.mArea.top(), i);
			mSerial->sendFloat(Cmd::CraneMaxV, p.mArea.bottom(), i);
		}

		gMainWindow->setStatus("Connected!");
	}
}

QPointF Line::cranePos()
{
	return mCrane->pos();
}

bool Line::initCranesStartRect()
{
	if( !mPools.count() )
		return false;

	Pool* p = mPools[0];

	QRectF r = p->rect();
	float w = mCranes[0]->rect().width() + 10;
	float h = mCranes[0]->rect().height() + 10;
	r.moveTo(p->pos().x() + mCranes[0]->params().mApprH - w*0.5f, 0);
	r.setHeight(h);
	r.setWidth(w);
	mCranes[(uchar)CraneIndex::Front]->initStartRect(r);

	r.moveTo(400, 0);
	mCranes[(uchar)CraneIndex::Back]->initStartRect(r);

	return true;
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

bool Line::cranePick(int fromPool)
{
	if( !mCrane) return false;

	if( !isReadyForAuto() )
		return false;

	if( !pool(fromPool) )
		return false;

	mCrane->taskPick(pool(fromPool), pool(fromPool)->operation() == Pool::Operation::Loading ? 0 : 5000);
	return true;
}

bool Line::craneDrop(int atPool)
{
	if( !mCrane) return false;

	if( !isReadyForAuto() )
		return false;

	if( !pool(atPool) )
		return false;

	mCrane->taskDrop(pool(atPool));
	return true;
}

bool Line::craneDropick(int atPool, uint secDown, uint secDry)
{
	if( !mCrane) return false;

	if( !isReadyForAuto() )
		return false;

	if( !pool(atPool) )
		return false;

	mCrane->taskDropick(pool(atPool), secDry * 1000, secDown * 1000);
	return true;
}

bool Line::craneDropret(int atPool)
{
	if( !mCrane) return false;

	if( !isReadyForAuto() )
		return false;

	if( !pool(atPool) )
		return false;

	mCrane->taskDropret(pool(atPool));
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
