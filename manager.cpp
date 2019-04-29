#include "manager.h"
#include "line.h"
#include "pool.h"
#include "crane.h"
#include "package.h"
#include "logger.h"
#include "recipe.h"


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

bool Manager::addPackage(Recipe* recipe)
{
	// add package to the first free pool of type "Loading"
	Pool* p = firstFreePool(Pool::Operation::Loading, -1);
    if( !p) {
        delete recipe;
		return false;
    }

	if( !canPass(recipe) )
	{
        delete recipe;
		gLog.error("В момента не може да бъде добавен барабан! Ще предизвика задръстване по линията!", true);
		return false;
	}

	bool result = mLine->addPackage(p->index(), recipe);
    if( !result ) {
        delete recipe;
		gLog.error("Грешка при зареждане на продукцията! Ваната не е свободна!", true);
    }

    return result;
}

bool Manager::setError(Manager::Error err, CraneIndex crane, int poolSrc, int poolDst)
{
	mError = err;
	gLog.error( QString("Мениджър:Грешка '%1', кран %2%3%4")
				.arg(getErrorString())
				.arg( CraneIndex::Invalid == crane ? "<неустановен>" : mLine->crane(crane)->name())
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
		case Error::NoneStep: str = "Невалидна стъпка"; break;
		case Error::NoFreePool: str = "Няма свободна вана"; break;
		case Error::NextPoolFull: str = "Следващата вана е заета"; break;
		case Error::NextPoolLocked: str = "Следващата вана е заключена"; break;
	}

	return str;
}

// must be called periodicaly
void Manager::update()
{
	if( !mIsOn || !mLine->isReadyForAuto() )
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
	if( p->recipe()->isFinished() )
		return true; // manifacturing is finished

	// get next step
	// the will increment when package with recipe
	// drops at the next pool
	Recipe::Step s = p->recipe()->next();
	uchar currentPool = p->pool(); // set in Pool::dropPackage()
	Pool* currentPoolPtr = mLine->pool(currentPool);

	// decide the next pool
	uchar nextPool;
	Pool* nextPoolPtr = nullptr;

    if( s.isExact() ) {
        nextPool = s.pool();
        nextPoolPtr = mLine->pool(nextPool);
    } else {
        nextPoolPtr = firstFreePool(s.operation(), currentPool, s.isPrev() );
        if( !nextPoolPtr)
            return setError(Error::NoFreePool, CraneIndex::Invalid, currentPool, -1); // Jam
        nextPool = nextPoolPtr->index();
    }

	// find suitable crane to move the package
	// the crane must reach both source and destination pools
	// must be free and empty also
	Crane* crane = nullptr;
    for( uchar i = 0; i < mLine->cranesCount(); i ++ )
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
	{
		return true;
	}


	// cannot move to next pool
	if( nextPoolPtr->isFull() )
		return setError(Error::NextPoolFull, CraneIndex::Invalid, currentPool, nextPool); // jam

	// cannot move to next pool
	if( nextPoolPtr->isLocked() )
		return setError(Error::NextPoolLocked, CraneIndex::Invalid, currentPool, nextPool); // jam

	// make step when crane is available
	p->recipe()->makeStep();

	// pick from current pool
	mLine->cranePick((CraneIndex) crane->index(), currentPool );

	// drop it in the next pool
    mLine->craneDrop((CraneIndex) crane->index(), nextPool);

	// Now remove crane if it is in other's crane zone
	// to the first pool out of the zone
    for( uchar ci = 0; ci < mLine->cranesCount(); ci ++)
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
bool Manager::canPass(Recipe* recipe)
{
    // build line
    uint packCount = mLine->packagesCount() + 1;
    Recipe all[packCount];

    // put tested recipe in index 0
    all[0] = *recipe;

    // start tested recipe
    all[0].makeStep();

    // add other manifactures to the array
    for( uint i = 1; i < packCount; i ++)
        all[i] = *mLine->package(i-1)->recipe();

    // simulate by seconds
    uint duration = recipe->duration();
    uint addSeconds = 1; // jumping interval of simulation
    for( uint sec = 0; sec < duration; sec += addSeconds)
    {
        for( uint i = 0; i < packCount; i ++)
        {
            Recipe::Step* s = all[i].current();

            // increment elapsed seconds with jumping interval of simulation
            s->setElapsed(all[i].current()->elapsed() + addSeconds);

            /// TODO
            uint pool = s->isExact() ? s->pool() : firstFreePool(s->operation(), )


            // find the collision with some other package
            // in the same pool
            for( uint ip = 0; ip < packCount; ip ++)
            {
                // if this is the same package - continue
                if( i == ip)
                    continue;

                // if there other package in this pool
                // register a collision and return false
                if( all[ip].current()->pool() == pool)
                    return false;
            }


            // if package should be removed
            if( !all[i].remaining() )
                // make a step
                all[i].makeStep();
        }


        // determine simulation step
        // as closest event in time
        addSeconds = duration;
        for( uint i = 0; i < packCount; i ++)
        {
            uint rem = all[i].current()->seconds();
            if( rem < addSeconds )
                addSeconds = rem;
        }
    }

    // there is no collision in the pools
	return true;
}

