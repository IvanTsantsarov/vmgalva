#include "manager.h"
#include "line.h"
#include "pool.h"
#include "crane.h"
#include "package.h"
#include "logger.h"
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

bool Manager::addPackage(Manifacture* manifacture)
{
	// add package to the first free pool of type "Loading"
	Pool* p = firstFreePool(Pool::Operation::Loading, -1);
	if( !p)
		return false;

	if( !canPass(manifacture) )
	{
		gLog.error("В момента не може да бъде добавен барабан! Ще предизвика задръстване по линията!");
		return false;
	}

	return mLine->addPackage(p->index(), manifacture) >= 0;
}

bool Manager::setError(Manager::Error err, CraneIndex crane, int poolSrc, int poolDst)
{
	mError = err;
	gLog.error( QString("Мениджър:Грешка '%1', кран %2%3%4")
				.arg(getErrorString())
				.arg(mLine->crane(crane) ? mLine->crane(crane)->name() : "Невалиден")
				.arg(0 <= poolSrc ? QString(", стартова вана %1" ).arg(poolSrc) : "")
				.arg(0 <= poolDst ? QString(", крайна вана %1" ).arg(poolDst) : "") );
	return false;
}

QString Manager::getErrorString()
{
	QString str;
	switch(mError)
	{
		case Error::Ok: str = ""; break;
		case Error::NoneStep: str = ""; break;
		case Error::NoFreePool: str = ""; break;
		case Error::NextPoolFull: str = ""; break;
	}

	return str;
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
			return setError(Error::NoneStep, CraneIndex::Invalid, currentPool, -1); // Jam
		break;

		case Manifacture::Step::Type::Exact:
			nextPool = s.pool();
			nextPoolPtr = mLine->pool(nextPool);
		break;

		case Manifacture::Step::Type::NextFree:
		case Manifacture::Step::Type::PrevFree:
			nextPoolPtr = firstFreePool(s.operation(), currentPool, s.type() == Manifacture::Step::Type::PrevFree);
			if( !nextPoolPtr)
				return setError(Error::NoFreePool, CraneIndex::Invalid, currentPool, -1); // Jam
			nextPool = nextPoolPtr->index();
		break;
	}


	// cannot move to next pool
	if( nextPoolPtr->isFull() )
		return setError(Error::NextPoolFull, CraneIndex::Invalid, currentPool, nextPool); // jam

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
		return true;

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
bool Manager::canPass(Manifacture* manifacture)
{
	// build line
	uint packCount = mLine->packagesCount() + 1;
	Manifacture all[packCount];

	// put tested manifacture in index 0
	all[0] = *manifacture;

	// start tested manifacture
	all[0].makeStep();

	// add other manifactures to the array
	for( uint i = 1; i < packCount; i ++)
		all[i] = *mLine->package(i)->manifacture();

	// simulate by seconds
	int duration = manifacture->duration();
	int addSeconds = 1;
	for( int sec = 0; sec < duration; sec += addSeconds)
	{
		for( uint i = 0; i < packCount; i ++)
		{
			all[i].current()->setElapsed(all[i].current()->elapsed() + addSeconds); // !!!!!!!!!!

			if( !all[i].remaining() )
			{
				all[i].makeStep();
				uint pool = all[i].current()->pool();

				for( uint ip = 0; ip < packCount; ip ++)
				{
					if( i == ip)
						continue;
					if( all[i].current()->pool() == pool)
						return false;// COLLISION
				}
			}
		}

		// find nearest in time step
		addSeconds = duration;
		for( uint i = 0; i < packCount; i ++)
		{
			uint rem = all[i].current()->seconds();
			if( rem < addSeconds )
				addSeconds = rem;
		}
	}

	return true;
}

