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
    mPoolsSchedules.reserve( mLine->poolsCount() );
    for( int i = 0; i < mLine->poolsCount(); i ++ ) {
        mPoolsSchedules.append(PoolSchedule());
    }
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
Pool*Manager::firstFreePool(const Pool::Operation op, int from,
                            bool isBackward, Package* excludePackage )
{
	for( int i = (int)from + (isBackward ? -1 : 1); isBackward ? i >= 0 : i < (int)mLine->poolsCount(); isBackward ? i-- : i++)
	{
		Pool* p = mLine->pool(i);

        if( op != p->operation() ) {
            continue;
        }

        if( p->isFree() ) {
            return p;
        }

      // if there is exclude package
      // and the pool is with it
      // mark it as free
      if( excludePackage && p->package() == excludePackage ) {
          return p;
      }

	}

    return nullptr;
}

Pool *Manager::freeLoadingPool()
{
    return firstFreePool(Pool::Operation::Loading, -1, false);
}


bool Manager::addPackage(Recipe* recipe)
{
	// add package to the first free pool of type "Loading"
	Pool* p = firstFreePool(Pool::Operation::Loading, -1);
    if( !p) {
        gLog.error("Ваната за зареждане не е свободна или налична!", true);
		return false;
    }

    if( !canPass(recipe) )
	{
        Recipe::Step s = recipe->impossibleStep();
        gLog.error(QString("В момента не може да бъде добавен барабан! Ще предизвика задръстване по линията в стъпка %1!").arg(s.info()), true);
		return false;
	}

    bool result = mLine->addPackage(p->index(), recipe);
	if( !result )
		gLog.error("Грешка при зареждане на продукцията! Ваната не е свободна!", true);
    return result;
}

bool Manager::clearPackage()
{
    if( mLine->pool(0)->isFull() ) {
        mLine->removePackage(0);
        return true;
    }

    gLog.error("Ваната за зареждане е празна!", true);
    return false;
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
        case Error::NoFreePoolDipSeq: str = "Няма свободна вана след поредица от потапяния"; break;
		case Error::NextPoolFull: str = "Следващата вана е заета"; break;
		case Error::NextPoolLocked: str = "Следващата вана е заключена"; break;
        case Error::PackageNowere: str = "Барабана е никъде"; break;
	}

	return str;
}

// must be called periodicaly
void Manager::update()
{
	if( !mIsOn || !mLine->isReadyForAuto() )
		return;

    // get remaining seconds for end of recipe
    mSecondsRemaining = -1;

    for( uint i = 0; i < mLine->packagesCount(); i ++) {
        Package* pack = mLine->package(i);
        if( pack->recipe() && pack->recipe()->isValid() ) {
            pack->updateRecipe();

            const int rem = pack->recipe()->remaining();
             if( mSecondsRemaining < 0 || rem < mSecondsRemaining ) {
                 mSecondsRemaining = rem;
             }
        }        
    }

    // only packages not in pool (end of the dip step for example)
    for( uint i = 0; i < mLine->cranesCount(); i ++) {
        Package* pack = mLine->crane(i)->package();
        if( pack &&
            pack->recipe() &&
            pack->recipe()->isValid() &&
            pack->recipe()->current() &&
            pack->recipe()->current()->isDip() &&
            pack->recipe()->current()->finished() ) {
                nextStep(pack, true );
                return;
        }
    }



	// check for events
    Pool* choosenPool = nullptr;
	for( uint i = 0; i < mLine->poolsCount(); i ++)
	{
		Pool* pool = mLine->pool(i);

        if( !pool->isFull() ||
            pool->isLocked() ||
            pool->isBlocked() ||
            nullptr == pool->package()->recipe() ||
            !pool->package()->recipe()->isValid() ||
            !pool->isStepReady()) {
            continue;
        }


        // check pool privilege
        if( choosenPool && pool->privilege() < choosenPool->privilege() ) {
            continue;
        }

        // just check if it's possible to make this move
        if( !nextStep(pool->package(), false) ) {
            continue;
        }

        if( nullptr == choosenPool ) {
            // directly use current pool
            choosenPool = pool;
        } else if ( pool->privilege() > choosenPool->privilege() ) {
            choosenPool = pool;
        } else if( pool->package()->recipe()->current() &&
            choosenPool->package()->recipe()->current() &&
            pool->package()->recipe()->current()->overtime() > choosenPool->package()->recipe()->current()->overtime() ) {
            // on equal privilege - get a pool with biggest overtime
             choosenPool = pool;
        }
	}


    if( nullptr != choosenPool ) {
        nextStep(choosenPool->package(), true );
    }

}

// called from update()
// if justCheck is true - do not make this step, just check if
// it's possible to make it
bool Manager::nextStep(Package* p, bool isMakeStep )
{
    if( p->recipe()->isFinished() || mLine->isPaused() )
        return false; // manifacturing is finished

	// get next step
    // the will increment when package with recipe
	// drops at the next pool
    Recipe::Step s = p->recipe()->next();
    uchar currentPool = 0;

    // get current pool
    if( p->isInPool() ) {
        currentPool = p->pool(); // set in Pool::dropPackage()
    }else if( p->isOnCrane() ) {
        // it will be on the crane after isDip (drop-pick) operation
        currentPool = mLine->nearbyPool( p->crane() )->index();
    } else {
        // Error: package is not on the crane and not in the pool
        return setError(Error::PackageNowere, CraneIndex::Invalid, currentPool, -1);
    }
	Pool* currentPoolPtr = mLine->pool(currentPool);

	// decide the next pool
	uchar nextPool;
	Pool* nextPoolPtr = nullptr;
    if( !s.isValid() )
	{
        // WARNING!!! This kind of step must not persist in the recipe!!
        return setError(Error::NoneStep, CraneIndex::Invalid, currentPool, -1); // Jam
    }

    // Check for free pool after the dipping sequence
    // if it's dip (drop and pick) operation
    if( s.isDip() ) {
        Pool* endPoolPtr = currentPoolPtr;

        int index = 0;
        for( Recipe::Step sNext = p->recipe()->next(index);
             endPoolPtr && sNext.isValid() && sNext.isDip();
             sNext = p->recipe()->next(index ++)) {

            if( !sNext.isValid() ) {
                return setError(Error::NoneStep, CraneIndex::Invalid, currentPool, -1); // Next next pool is not free
            }

            if( sNext.isExact() ) {
                endPoolPtr = mLine->pool(sNext.poolIndex());
            } else {
                if( nextPoolPtr ) {
                    endPoolPtr = firstFreePool(sNext.operation(), endPoolPtr->index(), sNext.isPrev(), p );
                }
            }
        }

        if( nullptr == endPoolPtr || !endPoolPtr->isFree() ) {
            return setError(Error::NoFreePool, CraneIndex::Invalid, currentPool, -1); // Next next pool is not free
        }
    }


    if( s.isExact() ) {
        nextPoolPtr = mLine->pool(s.poolIndex());
    } else {
        // find first free pool
        nextPoolPtr = firstFreePool( s.operation(), currentPool, s.isPrev(), p );
    }

    if( nullptr == nextPoolPtr || !nextPoolPtr->isFree() )
        return setError(Error::NoFreePool, CraneIndex::Invalid, currentPool, -1); // Next pool is not free


    // store it
    nextPool = nextPoolPtr->index();
    p->recipe()->setNextStepPoolIndex(nextPool);

    // now select crane to do the next step
    Crane* crane = nullptr;

    // if it's on crane - use it
    if( p->isOnCrane() ) {
        crane = mLine->crane( p->crane() );
    } else {
        // find suitable crane to move the package
        // the crane must reach both source and destination pools
        // must be free and empty also
        for( uint i = 0; i < mLine->cranesCount(); i ++ )
        {
            crane = mLine->crane((CraneIndex)i);

            if( crane->isEmpty() &&
                !crane->isBusy() &&
                crane->isReachable(currentPoolPtr) &&
                crane->isReachable(nextPoolPtr) )
                break;

            crane = nullptr; // clear crane
        }
    }

	// if there is no free crane - exit function
	// next time...
    if( !crane ) {
        return false;
    } else if( !isMakeStep ) {
        // if this is only test
        // return that test is succesfull
        return true;
    }

	// make step when crane is available
    p->recipe()->makeStep();

	// pick from current pool
    mLine->cranePick((CraneIndex) crane->index(), currentPool, p->recipe()->drySeconds() );

	// drop it in the next pool
	// if this is the last step - drop and stay away from the pool
	// probably it's on Loading pool
    if( p->recipe()->next().isValid() ) {
        if( p->recipe()->current()->isDip()) {
            mLine->craneDropick((CraneIndex) crane->index(), nextPool, s.seconds(), p->recipe()->drySeconds() );
        } else {
            mLine->craneDrop((CraneIndex) crane->index(), nextPool);
        }
    }
	else
		mLine->craneDropret((CraneIndex) crane->index(), nextPool);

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


bool Manager::fillSchedule(Recipe* recipe)
{
    Q_ASSERT(recipe);

    int poolIndex = 0;
    int poolsCount = static_cast<int>(mLine->poolsCount());

    QDateTime dt = QDateTime::currentDateTime();

    // Test all steps from recipe
    for( int si = recipe->current() ? recipe->current()->index() : 0; si < recipe->count(); si ++) {

        Recipe::Step& s = recipe->at(si);
        s.setPossible(true);

        // create new interval from current time and duration of the recipe step
        PoolSchedule::Record rec(dt.addSecs(s.elapsed()), s.remaining(), recipe );

        if( s.isExact() ) {
            // if production must be placed in exact pool
            // test this pool for availability in this interval of time
            poolIndex = s.poolIndex();

            Pool* p = mLine->pool(poolIndex);

            if( p->isBlocked() || (p->package() && !p->hasRecipe()) ){
                s.setPossible(false);
                return false;
            }

            if( !mPoolsSchedules[poolIndex].addRecord(rec) ){
                s.setPossible(false);
                return false;
            }

        } else {
            // on next/prev free pool
            int pi = poolIndex + (s.isPrev() ? -1 : 1);
            for(; s.isPrev() ? pi >= 0 : pi < poolsCount; s.isPrev() ? pi-- : pi++)
            {
                Pool* p = mLine->pool(pi);

                if( p->isBlocked() || (s.operation() != p->operation()) ) {
                    continue;
                }

                if( p->package() && !p->hasRecipe() ) {
                    continue;
                }

                if( !mPoolsSchedules[pi].addRecord(rec)) {
                    s.setPossible(false);
                    return false;
                }else {
                    poolIndex = pi;
                    break;
                }
            }

            if( pi != poolIndex) {
                s.setPossible(false);
                return false;
            }
        }

        dt = dt.addSecs( s.remaining() );
    }

    return true;
}

//////////////////////////////////////////////////////////////////
bool Manager::canPass(Recipe* recipe)
{
    /// TODO: Add time of transport!!!
    ///

    // clear all pools schedule
    for( int i = 0; i < mLine->poolsCount(); i ++) {
        mPoolsSchedules[i].clear();
    }

    for( int i = 0; i < mLine->packagesCount(); i ++) {

        if( nullptr == mLine->package(i)->recipe() || !mLine->package(i)->recipe()->isValid() ) {
            continue;
        }

        if( !fillSchedule( mLine->package(i)->recipe()) ) {
            return false;
        }
    }

    return fillSchedule(recipe);
}


bool Manager::moveReadyPackage(Pool *pool)
{
    Package* pack = mLine->pool(0)->package();

    if( !pool ) {
        gLog.error("Невалидна вана!");
        return false;
    }

    if( !pack ) {
        gLog.error("Ваната за зареждане няма барабан!");
        return false;
    }

    if( !pool->isFree() ) {
        gLog.error("Ваната за преместване не е свободна!");
        return false;
    }

    pack->setRecipe(nullptr);
    mLine->cranePick( CraneIndex::Front, 0, 0 );
    mLine->craneDrop( CraneIndex::Front, pool->index() );
    return true;
}
