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

	ProductionPackage* package = new ProductionPackage(mPools[poolIndex]->pos(), mScene);
	mPackages.append(package);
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

Pool*Line::pool(const uint index)
{
	if( index > (uint)mPools.size() )
		return nullptr;
	return mPools[index];
}

void Line::commandReady()
{
	switch(mSerial->cmd())
	{
		case Hello:
		break;
		case CraneH: mCrane->setVisualX( mSerial->toFloat() ); break;
		case CraneV: mCrane->setVisualY( mSerial->toFloat() ); break;
		case CraneArrivedH: mCrane->onArrived(true, gMainWindow->msec(), mSerial); break;
		case CraneArrivedV: mCrane->onArrived(false, gMainWindow->msec(), mSerial); break;
		default:
		break;
	}
}



void Line::update()
{
	if( !mSerial->isOK())
		return;

	mCrane->update(gMainWindow->msec(), mSerial);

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
		gMainWindow->setStatus("Connected!");
}

QPointF Line::cranePos()
{
	return mCrane->pos();
}

void Line::craneMoveH(int dir)
{
	mSerial->sendInt(Cmd::CraneMoveH, dir);
}

void Line::craneMoveV(int dir)
{
	mSerial->sendInt(Cmd::CraneMoveV, dir);
}
