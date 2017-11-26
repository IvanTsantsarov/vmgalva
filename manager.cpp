#include "manager.h"
#include "line.h"
#include "pool.h"
#include "crane.h"
#include "package.h"
#include "manifacture.h"


Manager::Manager(Line* line) :
	mLine (line )
{

}

void Manager::on(bool is)
{
	mIsOn = is;
}

void Manager::off(bool is)
{
	mIsOn = !is;
}

// finds first free pool with specified operation, starting from index in "from" argument
// isBackward gives the direction
Pool*Manager::firstFreePool(const Pool::Operation op, int from, bool isBackward)
{
	for( int i = (int)from + (isBackward ? -1 : 1); isBackward ? i >= 0 : i < (int)mLine->poolsCount(); isBackward ? i-- : i++)
	{
		Pool* p = mLine->pool(i);
		if( op == p->operation() && p->isEmpty() && !p->isLocked() )
			return p;
	}

	return nullptr;
}

bool Manager::addPackage(const QString& manifacture)
{
	// add package to the first free pool of type "Loading"
	Pool* p = firstFreePool(Pool::Operation::Loading, -1);
	if( !p)
		return false;

	return mLine->addPackage(p->index(), manifacture) >= 0;
}

// must be called periodicaly
void Manager::update()
{
	if( !mIsOn )
		return;

	// check for events
	for( uint i = 0; i < mLine->poolsCount(); i ++)
	{
		Pool* pool = mLine->pool(i);
		// switch(p->operation())
		if( pool->isFull() && pool->isStepReady() && !pool->isLocked() )
			nextStep(pool->package());
	}
}

// called from update()
bool Manager::nextStep(Package* p)
{
	if( p->manifacture()->isFinished() )
		return true; // manifacturing is finished

	// get next step
	// the will increment when package with manifacture
	// drops at the next pool
	Manifacture::Step s = p->manifacture()->next();
	uchar currentPool = p->pool(); // set in Pool::dropPackage()
	Pool* currentPoolPtr = mLine->pool(currentPool);

	// decide the next pool
	uchar nextPool;
	Pool* nextPoolPtr = nullptr;
	switch( s.type() )
	{
		case Manifacture::Step::Type::None:
			// WARNING!!! This kind of step must not persist in the manifacturing process!!
			return false;
		break;

		case Manifacture::Step::Type::Exact:
			nextPool = s.pool();
			nextPoolPtr = mLine->pool(nextPool);
		break;

		case Manifacture::Step::Type::NextFree:
		case Manifacture::Step::Type::PrevFree:
			nextPoolPtr = firstFreePool(s.operation(), currentPool, s.type() == Manifacture::Step::Type::PrevFree);
			if( !nextPoolPtr)
				return false; // WARNING!!! This is a jam in the manifacturign process and should be reported!!!!
			nextPool = nextPoolPtr->index();
		break;
	}

	// find suitable crane to move the package
	// the crane must reach both source and destination pools
	// must be free and empty also
	Crane* crane = nullptr;
	for( uchar i = 0; i < CRANES_COUNT; i ++ )
	{
		crane = mLine->crane((CraneIndex)i);

		if( crane->isReachable(currentPoolPtr) &&
			crane->isReachable(nextPoolPtr) &&
			crane->isEmpty() &&
			!crane->isBusy() )
			break;

		crane = nullptr; // clear crane
	}

	// if there is no free crane - exit function
	// next time...
	if( !crane )
		return false;

	// make step when crane is available
	p->manifacture()->makeStep();

	// pick from current pool
	mLine->cranePick((CraneIndex) crane->index(), currentPool );

	// drop it in the next pool
	// if this is the last step - drop and stay away from the pool
	// probably it's on Loading pool
	if( p->manifacture()->next().isValid() )
		mLine->craneDrop((CraneIndex) crane->index(), nextPool);
	else
		mLine->craneDropret((CraneIndex) crane->index(), nextPool);

	// Now remove crane if it is in other's crane zone
	// to the first pool out of the zone
	for( uchar ci = 0; ci < CRANES_COUNT; ci ++)
	{
		if( ci == crane->index())
			continue;

		Crane* c = mLine->crane((CraneIndex)ci);
		if( c->isOutOfArea(nextPoolPtr) )
			continue; // this pool is not richable by crane "c", continue searching


		// if it's one right side of the crane's area center
		// found next reachable pool that is not reachable for the other crane
		bool isRightSide = nextPoolPtr->pos().x() > c->params().mArea.center().x();
		for( uchar pi = nextPool; isRightSide ? (pi < mLine->poolsCount()) : (pi != 0); isRightSide ? pi ++ : pi --)
		{
			Pool* p = mLine->pool(pi);
			if( crane->isReachable(p) && c->isOutOfArea(p))
			{
				mLine->craneGoto((CraneIndex)crane->index(), pi);
				return true;
			}
		}

		break; // crane removed I hope..
	}

	return true;
}


// this function should decide when the line is capable of
// inserting another package of production
bool Manager::isHungry()
{
	return true;
}

