#include "line.h"
#include "pool.h"
#include "package.h"
#include "crane.h"


#define PRODUCTION_RPM 6

Line::Line(QGraphicsScene* scene, float floorDistance)
{
	mScene = scene;
	mFloorDistance = floorDistance;
	new Crane(Crane::Front, QPointF(0, 0), scene);
}

int Line::addPool(Pool::Type type, float distance)
{
	if( distance < 0)
	{
		if( !mPools.size() )
			distance = 0;
		else
			distance = mPools.size() * mPools[0]->rect().width();
	}


	Pool* pool = new Pool( mPools.size(), type, QPointF(distance, mFloorDistance), mScene );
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
		p->unmark();
}


bool Line::selectPool(const uint index)
{
	if( index >= mPools.size() )
		return false;
	deselectAllPools();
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

