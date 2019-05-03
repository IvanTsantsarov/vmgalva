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
// return -1 if not available
int Manager::firstFreePool(Schedule::Record::TimeInterval interval, const Pool::Operation op, uint from, bool isForward)
{
    uint poolsCount = mLine->poolsCount();

    uint i = from;
    while( isForward ? i < poolsCount : i > 0 ) {

        if( mLine->pool(i)->operation() == op &&
            mPoolsSchadules[static_cast<int>(i)].isFreeIn(interval) ) {
            return static_cast<int>(i);
        }

        isForward ? i ++ : i --;
    }

    return -1;
}

bool Manager::addPackage(Recipe* recipe)
{
    if( !canPass(recipe) )
	{
        delete recipe;
		gLog.error("В момента не може да бъде добавен барабан! Ще предизвика задръстване по линията!", true);
		return false;
	}

    bool result = mLine->addPackage(0, recipe);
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
    foreach(const Schedule& s, mPoolsSchadules) {

	}
}



// this function should decide when the line is capable of
// inserting another package of production
bool Manager::canPass(Recipe* recipe)
{
    /// TODO: Add time of transport!!!

    // init with current time
    QDateTime dt = QDateTime::currentDateTime();

    uint poolIndex = 0;

    // Test all steps from recipe
    for( uint i = 0; i < recipe->count(); i ++) {
        Recipe::Step& s = recipe->at(i);

        // create new interval from current time and duration of the recipe step
        Schedule::Record::TimeInterval interval(dt, s.seconds());

        uint prevPoolIndex = poolIndex;

        if( s.isExact() ) {
            // if production must be placed in exact pool
            // test this pool for availability in this interval of time
            poolIndex = s.pool();
            if( !mPoolsSchadules[static_cast<int>(poolIndex)].isFreeIn(interval) ) {
                // if pool is not free
                // return false
                return false;
            }
        } else {
            // on next/prev free pool
            int index = firstFreePool( interval, s.operation(), poolIndex, s.isNext() );
            if( index < 0 ) {
                return false;
            }
            poolIndex = static_cast<uint>( index );
        }

        dt = dt.addSecs( interval.duration() );
    }
	return true;
}


// Pool is free in specified interval
bool Manager::Schedule::isFreeIn(const Record::TimeInterval &interval)
{
    foreach(const Record& r, mRecords) {
        if( r.isCollide(interval) )
            return false;
    }

    return true;
}
