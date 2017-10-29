#include <QGraphicsScene>

#include "line.h"
#include "pool.h"
#include "package.h"
#include "crane.h"
#include "mainwindow.h"
#include "serial.h"

#define PRODUCTION_RPM 6

Line::Line(QGraphicsScene* scene, float width, float height, float minDistPool)
{
	mScene = scene;
	mSize = QSize(width, height);
	mMinDistPool = minDistPool;

	mCrane = new Crane(QPointF(50, 0), scene);
	mSerial = new Serial();
}

Line::~Line()
{
	delete mSerial;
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

int Line::addPackage(const uint poolIndex)
{
	if( poolIndex >= (uint)mPools.size() )
		return -1;

	Pool* p = pool(poolIndex);
	if(p->package())
		return -1;

	Package* package = new Package(p->center(), mScene);
	mPackages.append(package);
	p->dropPackage(package);
	return mIndexPackage ++;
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
	if( index > (uint)mPools.size() )
		return nullptr;
	return mPools[index];
}

void Line::commandReady()
{
	switch(mSerial->cmd())
	{
		case CraneH: mCrane->setVisualX( mSerial->toFloat() ); break;
		case CraneV: mCrane->setVisualY( mSerial->toFloat() ); break;
		case CraneArrivedH: mCrane->onPathNode(true, gMainWindow->msec(), mSerial); break;
		case CraneArrivedV: mCrane->onPathNode(false, gMainWindow->msec(), mSerial); break;
		default:
		break;
	}
}



void Line::update()
{
	if( !mSerial->isOK())
		return;

	mCrane->pathUpdate(gMainWindow->msec(), mSerial);

	while( mSerial->update() )
		commandReady();
}

void Line::updateSerialSetup()
{
	if( mSerial->isOK() )
		return;

	if( !mSerial->findCorrect())
		gMainWindow->setStatus("Not connected!");
	else
	{
		// send crane parameters
		mSerial->sendFloat(Cmd::CraneMinH, mCraneParams.mArea.left());
		mSerial->sendFloat(Cmd::CraneMaxH, mCraneParams.mArea.right());
		mSerial->sendFloat(Cmd::CraneMinV, mCraneParams.mArea.top());
		mSerial->sendFloat(Cmd::CraneMaxV, mCraneParams.mArea.bottom());

		gMainWindow->setStatus("Connected!");
	}
}

QPointF Line::cranePos()
{
	return mCrane->pos();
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
	Q_ASSERT( pool(fromPool) );

	// if pool doesn't have a package, return false
	if( !pool(fromPool)->package())
		return false;

	// if crane have a package, return false
	if( mCrane->package())
		return false;

	float d = pool(fromPool)->distance();

	mCrane->pathGotoH( d > mCrane->pos().x() ? d - mCraneParams.mApprH : d + mCraneParams.mApprH );
	mCrane->pathGotoV(mCraneParams.mDropV);
	mCrane->pathGotoH(d);
	mCrane->pathGotoV(mCraneParams.mLoadV, pool(fromPool), true, 5000);
	return true;
}

bool Line::craneDrop(int atPool, int nextPool)
{
	Q_ASSERT( pool(atPool) );

	// if pool have a package, return false
	if( pool(atPool)->package())
		return false;

	// if crane doesn't have a package, return false
	if( !mCrane->package())
		return false;

	float d = pool(atPool)->distance();

	mCrane->pathGotoH(d);
	mCrane->pathGotoV(mCraneParams.mDropV, pool(atPool) );

	float dnext;
	if( nextPool < 0 )
	{
		dnext = mCraneParams.mArea.center().x();
		mCrane->pathGotoH( dnext > d ? d + mCraneParams.mApprH : d - mCraneParams.mApprH);
	}else
	{
		Q_ASSERT( pool(nextPool) );
		dnext = pool(nextPool)->distance();
		mCrane->pathGotoH( dnext > d ? dnext - mCraneParams.mApprH : dnext + mCraneParams.mApprH);
	}


	mCrane->pathGotoV( mCraneParams.mEmptyV );
	return true;
}
