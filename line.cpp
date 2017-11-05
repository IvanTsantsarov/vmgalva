#include <QGraphicsScene>

#include "line.h"
#include "task.h"
#include "pool.h"
#include "package.h"
#include "crane.h"
#include "mainwindow.h"
#include "serial.h"

#define PRODUCTION_RPM 6

#define START_RECT_PEN  QPen(QColor(104, 12, 99, 20), 2, Qt::DashLine)
#define START_RECT_BRUSH QBrush(QColor(173, 22, 165, 20), Qt::Dense4Pattern )
#define START_RECT_TEXT_BRUSH QColor(173, 22, 165, 100)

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

	mCrane = new Crane(QPointF(50, 0), scene, craneParams);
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

	if( Manual == m)
	{
		craneHideStartRect();
		craneCancelAllTasks();
		mIsStartRect = false;
	}
	else
	if( Manual == mMode)
	{
		if( SemiAuto == m  || Auto == m )
		{
			if( !craneIsInStartRect() )
			{
				mStartRect->show();
				mStartRectText->show();
				gMainWindow->msgError("Моля, позиционирайте първо крана в Стартовата зона с бутоните за ръчно управление!");
			}
		}
	}

	mMode = m;
	return true;
}


int Line::addPool(Pool::Operation op, float distance)
{
	int minDist = mPools.size() ? mPools.last()->distance() + mMinDistPool : mMinDistPool;
	if( distance < minDist )
	{
		gMainWindow->msgError(QString("Ваната трябва да бъде на минимално разстояние от %1 см!").arg(minDist) );
		return -1;
	}

	Pool* pool = new Pool( mPools.size(), op, QPointF(distance, mSize.height()), mScene );
	mPools.append(pool);

	return mPools.size()-1;
}

int Line::addPackage(int poolIndex, uint initialSeconds)
{
	if( poolIndex < 0 )
	{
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

void Line::commandReady()
{
	switch(mSerial->cmd())
	{
		case Cmd::CraneH: mCrane->setVisualX( mSerial->toFloat() ); break;
		case Cmd::CraneV: mCrane->setVisualY( mSerial->toFloat() ); break;
		case Cmd::CraneArrivedH: mCrane->onPathNode(true, gMainWindow->msec(), mSerial); break;
		case Cmd::CraneArrivedV: mCrane->onPathNode(false, gMainWindow->msec(), mSerial); break;
		default:
		break;
	}
}



void Line::update()
{
	if( !mSerial->isOK())
		return;

	mCrane->pathUpdate(gMainWindow->msec(), mSerial);

	if( !mCrane->isPath() )
	{
		Task::Status status = Task::next();
		switch(status)
		{
			case Task::Error:
			case Task::Working:
			break;
			case Task::NoTask:
			break;
		}
	}else
		gMainWindow->ensureVisible(mCrane->rect(), true);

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
		Crane::Params p = mCrane->params();
		mSerial->sendFloat(Cmd::CraneMinH, p.mArea.left());
		mSerial->sendFloat(Cmd::CraneMaxH, p.mArea.right());
		mSerial->sendFloat(Cmd::CraneMinV, p.mArea.top());
		mSerial->sendFloat(Cmd::CraneMaxV, p.mArea.bottom());

		gMainWindow->setStatus("Connected!");
	}
}

QPointF Line::cranePos()
{
	return mCrane->pos();
}

bool Line::initStartRect()
{
	if( !mPools.count() )
		return false;

	if( mStartRect )
		delete mStartRect;

	Pool* p = mPools[0];


	QRectF r = p->rect();
	float w = mCrane->rect().width() + 10;
	float h = mCrane->rect().height() + 10;
	r.moveTo(p->pos().x() + mCrane->params().mApprH - w*0.5f, 0);
	r.setHeight(h);
	r.setWidth(w);
	mStartRect = mScene->addRect(r, START_RECT_PEN, START_RECT_BRUSH);
	mStartRectText = mScene->addSimpleText("Стартова зона");
	mStartRect->hide();
	mStartRectText->hide();

	QFontMetricsF fm(mStartRectText->font());
	mStartRectText->setPos(r.topLeft().x() + (r.width() - fm.width(mStartRectText->text())) * 0.5f, r.bottom() - fm.height());
	mStartRectText->setPen(Qt::NoPen);
	mStartRectText->setBrush(START_RECT_TEXT_BRUSH);


	return true;
}

void Line::craneMoveH(int dir)
{
	mCrane->pathClear();
	mSerial->sendInt(Cmd::CraneMoveH, dir);
}

void Line::craneMoveV(int dir)
{
	mCrane->pathClear();
	mSerial->sendInt(Cmd::CraneMoveV, dir);
}

bool Line::cranePick(int fromPool)
{
	if( !craneIsInStartRect() )
		return false;

	if( !pool(fromPool) )
		return false;

	Task::pick(mCrane, pool(fromPool), pool(fromPool)->operation() == Pool::Loading ? 0 : 5000);
	return true;
}

bool Line::craneDrop(int atPool)
{
	if( !craneIsInStartRect() )
		return false;

	if( !pool(atPool) )
		return false;

	Task::drop(mCrane, pool(atPool));
	return true;
}

bool Line::craneDropick(int atPool, uint seconds)
{
	if( !craneIsInStartRect() )
		return false;

	if( !pool(atPool) )
		return false;

	Task::dropick(mCrane, pool(atPool), seconds * 1000);
	return true;
}

bool Line::craneDropret(int atPool)
{
	if( !craneIsInStartRect() )
		return false;

	if( !pool(atPool) )
		return false;

	Task::dropret(mCrane, pool(atPool));
	return true;
}

void Line::craneCancelCurrentTask()
{
	if( !mCrane )
		return;

	mCrane->pathClear();
	mSerial->sendCmd(Cmd::CraneStop);
}

void Line::craneCancelAllTasks()
{
	craneCancelCurrentTask();
	Task::removeAll();
}

bool Line::craneCheckStartRect()
{
	if( !mStartRect)
		return false;
	mIsStartRect = mStartRect->rect().contains(mCrane->rect());
	return mIsStartRect;
}

void Line::craneHideStartRect()
{
	mStartRect->hide();
	mStartRectText->hide();
}
