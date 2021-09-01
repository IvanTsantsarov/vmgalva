#include "manager.h"
#include "line.h"
#include "pool.h"
#include "crane.h"
#include "package.h"
#include "logger.h"
#include "recipe.h"
#include "clock.h"
#include <QString>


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
        gLog.error( tr("Loading pool busy or not available!"), true);
		return false;
    }

    bool result = mLine->addPackagePool(p->index(), recipe);
	if( !result )
        gLog.error( tr("Error adding package. Pool is busy!"), true);
    return result;
}

bool Manager::clearPackage()
{
    if( mLine->pool(0)->isFull() ) {
        mLine->removePackagePool(0);
        return true;
    }

    gLog.error(tr("Loading pool is empty!"), true);
    return false;
}

bool Manager::setError(Manager::Error err, int crane, int poolSrc, int poolDst)
{
	mError = err;
    gLog.error( QString( tr("Manager error") + "%1, " + tr("crane")+ " %2%3%4")
				.arg(getErrorString())
                .arg( -1 == crane ? tr("<unknown>") : mLine->crane(crane)->name())
                .arg(0 <= poolSrc ? QString(", " + tr("SRC pool") + " %1" ).arg(poolSrc) : "")
                .arg(0 <= poolDst ? QString(", " + tr("DEST pool") + " %1" ).arg(poolDst) : "") );
	return false;
}

QString Manager::getErrorString()
{
	QString str;
	switch(mError)
	{
		case Error::Ok: str = ""; break;
        case Error::NoneStep: str = tr("Invalid step"); break;
        case Error::NoFreePool: str = tr("No free pool"); break;
        case Error::NoFreePoolDipSeq: str = tr("No free pool after a sequece of sinks"); break;
        case Error::NextPoolFull: str = tr("Next pool is busy"); break;
        case Error::NextPoolLocked: str = tr("Next pool is locked"); break;
        case Error::PackageNowere: str = tr("The drum is nowhere"); break;
	}

	return str;
}


// must be called periodicaly
void Manager::update()
{
	if( !mIsOn || !mLine->isReadyForAuto() )
		return;

    // if package must be moved from/to loading pool
    if( mMovePackage ) {

        // if moving package is finished
        // clear operation
        if( ( !mMoveIsFromLoading && mMovePackage->pool() == 0) ||
            ( mMoveIsFromLoading && mMovePackage->pool() == mMovePool->index()) ) {
            mMovePackage = nullptr;
            mMoveIsStarted = false;
            return;
        }

        // if move is started - skipp choosing crane
        if( mMoveIsStarted ) {
            return;
        }

        // find a free crane
        for( int ci = 0; ci < mLine->cranesCount(); ci ++) {
            Crane* c = mLine->crane(ci);
            if(c->isBusy() || c->isFull() || c->currentTask().isValid() ) {
                continue;
            }

            if( mMoveIsFromLoading ) {
                mLine->cranePick( 0, 0, 0 );
                mLine->craneDrop( 0, mMovePool->index() );
            }else {
                mLine->cranePick( 0, mMovePool->index(), mMoveDrySec );
                mLine->craneDropret( 0, 0 );
            }

            mMoveIsStarted = true;
            return;
        }
    }

    // get remaining seconds for end of recipe
    mSecondsRemaining = -1;

    for( int i = 0; i < mLine->packagesCount(); i ++) {
        Package* pack = mLine->package(i);
        if( pack->recipe() && pack->recipe()->isValid() ) {
            pack->updateRecipe(mLine);

            const int rem = pack->recipe()->remaining();
             if( mSecondsRemaining < 0 || rem < mSecondsRemaining ) {
                 mSecondsRemaining = rem;
             }
        }        
    }


    // only packages end of the dip step (package is on crane)
    for( int i = 0; i < mLine->cranesCount(); i ++) {
        Crane* c = mLine->crane(i);
        Package* pack = c->package();
        if( pack &&
            pack->recipe() &&
            pack->recipe()->isValid() &&
            pack->recipe()->current() &&
            pack->recipe()->current()->isDip() &&
            pack->recipe()->current()->finished() &&
            !c->isPath() ) {
                nextStep(pack, true );
                return;
        }
    }

    ///// Check for events from pools
    testPools(0, mLine->poolsCount());
}

Manager::Step Manager::testPools(int poolStart, int poolEnd, Step exStep)
{
    int add = Step::dirByPools(poolStart, poolEnd);
    if( !add) {
        return Step();
    }

    int exStepCraneDir = exStep.craneDir(mLine);
    int exStepCraneDist = exStep.craneDist(mLine);

    Pool* choosenPool = nullptr;
    Step choosenStep;
    bool isEmergencyPool = false;

    for( int ii = poolStart; ii != poolEnd; ii += add  ) {

        Pool* pool = mLine->pool(ii);

        if( !pool->isFull() ||
            pool->isLocked() ||
            pool->isBlocked() ||
            !pool->package()->recipe() ||
            !pool->package()->recipe()->isValid() ||
            !pool->isStepReady() ||
            pool->package()->isWrongStep() ) {
            continue;
        }

        // check pool privilege
        if( choosenPool && pool->privilege() < choosenPool->privilege() ) {
            continue;
        }

        // just check if it's possible to make this move
        Step s = nextStep( pool->package(), false );
        if( !s){
            continue;
        }

        // test direction if exStep available
        if( exStep ) {
            int dir = s.dir();
            // check for available direction
            if( dir ) {
                // if crane moving not in the same direction
                // or distance from crane to initial start pool is less then
                //
                if( exStepCraneDir != dir ||
                    exStepCraneDist < s.dist(mLine)) {
                        continue;
                }
            }
        }

        if( nullptr == choosenPool ) {
            // directly use current pool
            choosenPool = pool;
            choosenStep = s;
        } else if ( pool->privilege() > choosenPool->privilege() ) {
            choosenPool = pool;
            choosenStep = s;
        } else if( pool->package()->recipe()->current() &&
            choosenPool->package()->recipe()->current() &&
            pool->package()->recipe()->current()->overtime() > choosenPool->package()->recipe()->current()->overtime() ) {
            // on equal privilege - get a pool with biggest overtime
            choosenPool = pool;
            choosenStep = s;
        }

        // if choosen pool seconds elapsed exceeded maximum
        // do not continue to test other pools
        if( choosenPool &&
            choosenPool->recipe()->current() &&
            choosenPool->recipe()->current()->hasMax() &&
            pool->recipe()->current()->secondsMax() > int(pool->clock()->elapsed()) )
        {
            isEmergencyPool = true;
            break;
        }

    }

    // proper step found
    if( choosenPool ) {
        if( !exStep.isValid() ) {
            // in this body is first call of testPools

            // if this is emergency pool
            // do not continue with recoursion
            if( isEmergencyPool ) {
                return nextStep(choosenPool->package(), true);
            }

            // make a recoursion call
            Step s = testPools( mLine->nearbyPool(choosenStep.craneIndex())->index(), choosenStep.poolStart() , choosenStep);
            if( !s ) {
                // if second pass not sucessful
                // execute step from the first pass
                return nextStep(choosenPool->package(), true);
            }
        } else {
            // executed step on second pass
            return nextStep(choosenPool->package(), true);
        }
    }

    // pool not found
    return Step();
}



// called from update()
// if justCheck is true - do not make this step, just check if
// it's possible to make it
Manager::Step Manager::nextStep(Package* p, bool isMakeStep )
{
    if( p->recipe()->isFinished() || mLine->isPaused() )
        return false; // manifacturing is finished

	// get next step
    // the will increment when package with recipe
	// drops at the next pool
    Recipe::Step* sNext = p->recipe()->next();
    if( nullptr == sNext ) {
        // WARNING!!! This kind of step must not persist in the recipe!!
        return setError(Error::NoneStep, -1, p->pool(), -1); // Jam
    }

    //clear all impossible steps
    p->recipe()->clearImpossibles();

    uchar currentPool = 0;

    // get current pool
    if( p->isInPool() ) {
        currentPool = p->pool(); // set in Pool::dropPackage()
    }else if( p->isOnCrane() ) {
        // it will be on the crane after isDip (drop-pick) operation
        currentPool = mLine->nearbyPool( p->crane() )->index();
    } else {
        // Error: package is not on the crane and not in the pool
        sNext->setPossible(false);
        return setError(Error::PackageNowere, -1, currentPool, -1);
    }

    Pool* currentPoolPtr = mLine->pool(currentPool);

	// decide the next pool
    Pool* nextPoolPtr = currentPoolPtr;
    Recipe::Step* sStart = sNext;
    Pool* startPoolPtr = nullptr;
    int nextIndex = 0;

    do {
        if( sNext->isExact() ) {
            nextPoolPtr = mLine->pool(sNext->poolIndex());

            if( !nextPoolPtr->isFree()) {
                break;
            }

        } else {
            nextPoolPtr = firstFreePool( sNext->operation(mLine), nextPoolPtr->index(), sNext->isPrev(), p );
        }

        if( !nextIndex) {
            startPoolPtr = nextPoolPtr;
        }

        if( nullptr == nextPoolPtr || !sNext->isDip() ) {
            break;
        }

        sNext = p->recipe()->next(++nextIndex);

    }while(1);


    if( nullptr == nextPoolPtr || !nextPoolPtr->isFree() ) {
        sNext->setPossible(false);
        // don't flood with this message
        // return setError(Error::NoFreePool, -1, currentPool, -1); // Next pool is not free
        return false;
    }

    // return back old value
    sNext = sStart;
    nextPoolPtr = startPoolPtr;

    // now select crane to do the next step
    Crane* crane = nullptr;

    // if it's on crane - use it
    if( p->isOnCrane() ) {
        crane = mLine->crane( p->crane() );
    } else {
        // find suitable crane to move the package
        // the crane must reach both source and destination pools
        // must be free and empty also
        for( int i = 0; i < mLine->cranesCount(); i ++ )
        {
            crane = mLine->crane((uint8_t)i);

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
    }

    // create step for return
    Step returnStep(currentPool, nextPoolPtr->index(), crane->craneIndex(), sNext->isDip());


    if( !isMakeStep ) {
        // if this is only test
        // return that test is succesfull
        return returnStep;
    }

    // store it
    p->recipe()->setNextStepPoolIndex(nextPoolPtr->index());

    // commit step when crane is available
    // and make it on crane pick
    p->recipe()->commitStep(currentPool);
    if( p->recipe()->current() && p->recipe()->current()->isDip()) {
        p->recipe()->update(currentPool);
    }


	// pick from current pool
    mLine->cranePick((uint8_t) crane->index(), currentPool, p->recipe()->drySeconds() );

	// drop it in the next pool
	// if this is the last step - drop and stay away from the pool
	// probably it's on Loading pool
    if( sNext->isDip()) {
        mLine->craneDropick((uint8_t) crane->index(), nextPoolPtr->index(), sNext->seconds(), p->recipe()->drySeconds() );
    } else {
        if( sNext->operation(mLine) != Pool::Operation::Loading ) {
            mLine->craneDrop((uint8_t) crane->index(), nextPoolPtr->index());
        } else {
            mLine->craneDropret((uint8_t) crane->index(), nextPoolPtr->index());
        }
    }


	// Now remove crane if it is in other's crane zone
	// to the first pool out of the zone
    for( uchar ci = 0; ci < mLine->cranesCount(); ci ++)
	{
		if( ci == crane->index())
			continue;

        Crane* c = mLine->crane((uint8_t)ci);
		if( c->isOutOfArea(nextPoolPtr) )
			continue; // this pool is not richable by crane "c", continue searching


		// if it's one right side of the crane's area center
		// found next reachable pool that is not reachable for the other crane
		bool isRightSide = nextPoolPtr->pos().x() > c->params().mArea.center().x();
        for( uchar pi = nextPoolPtr->index(); isRightSide ? (pi < mLine->poolsCount()) : (pi != 0); isRightSide ? pi ++ : pi --)
		{
			Pool* p = mLine->pool(pi);
			if( crane->isReachable(p) && c->isOutOfArea(p))
			{
                mLine->craneGoto((uint8_t)crane->index(), pi);
                return returnStep;
			}
		}

		break; // crane removed I hope..
	}

    return returnStep;
}


bool Manager::removePackageFromLoading(Pool *pool)
{
    Package* pack = mLine->pool(0)->package();

    if( mMoveIsStarted ) {
        gLog.error( tr("Package moving alread started!"), true );
        return false;
    }

    if( !pool ) {
        gLog.error( tr("Invalid pool!"), true);
        return false;
    }

    if( !pack ) {
        gLog.error( tr("Loading pool is empty!"), true);
        return false;
    }

    if( !pool->isFree() ) {
        gLog.error( tr("Destination pool is not free!"), true);
        return false;
    }

    pool->setRecipe(nullptr);

    mMoveIsFromLoading = true;
    mMoveIsStarted = false;
    mMovePool = pool;
    mMovePackage = pack;
    mMoveDrySec = 0;

    return true;
}

bool Manager::movePackageToLoading(Pool *pool)
{
    if( !pool ) {
        gLog.error( tr("Invalid pool!") );
        return false;
    }

    if( mMoveIsStarted ) {
        gLog.error( tr("Package movement already started!"), true );
        return false;
    }

    Package* pack = pool->package();

    if( !pack ) {
        gLog.error( QString( tr("Pool is empty!:") + "%1" ).arg(pool->index()), true );
        return false;
    }

    if( !mLine->pool(0)->isFree() ) {
        gLog.error( tr("Loading pool is not free!"), true);
        return false;
    }

    pool->setRecipe(nullptr);

    mMoveIsFromLoading = false;
    mMoveIsStarted = false;
    mMoveDrySec = pack->recipe() ? pack->recipe()->drySeconds() : 8;
    mMovePool = pool;
    mMovePackage = pack;

    return true;
}

int Manager::Step::dirByPools(int p1, int p2)
{
    if( p1 == p2 ){
        return 0;
    }
    return p1 < p2 ? 1 : -1;
}

int Manager::Step::craneDir(Line *line)
{
    if( !isValid() ) {
        return 0;
    }

    uint p1 = line->nearbyPool(mCraneIndex)->index();
    return dirByPools(p1, mPoolStart );
}

int Manager::Step::craneDist(Line *line)
{
    if( !isValid()) {
        return -1;
    }

    return qAbs( static_cast<int>(line->crane(mCraneIndex)->pos().x() -
                                  line->pool(mPoolStart)->pos().x()) );
}

int Manager::Step::dist(Line *line)
{
    if( !isValid()) {
        return -1;
    }

    return qAbs( static_cast<int>(line->pool(mPoolEnd)->pos().x() -
                                  line->pool(mPoolStart)->pos().x()) );
}
