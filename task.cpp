#include "task.h"
#include "crane.h"
#include "pool.h"
#include "logger.h"
#include "macros.h"


QString Task::mTypeNames[(int)Task::Type::Last] =
{
	"Празна",
	"Взимане от",
	"Поставяне в",
	"За кратко в",
	"Изход в",
	"Отиване до"
};

Task::Task(Task::Type t, Crane *c, Pool *p, bool isPackage, uint msec1, uint msec2)
{
    Q_ASSERT(t != Type::None);
    Q_ASSERT(c);
    Q_ASSERT(p);
    Q_ASSERT(Task::isCompatible(t, isPackage));

    mType = t;
    mCrane = c;
    mPool = p;
    mMsec1 = msec1;
    mMsec2 = msec2;

    mIsPackageBefore = isPackage;

    if( Type::Drop == mType )
        mIsPackageAfter = false;
    else
    if( Type::Pick == mType )
        mIsPackageAfter = true;
    else
        mIsPackageAfter = mIsPackageBefore;
}


Task::Status Task::work(Task& lastTask)
{
	Crane::Params p = mCrane->params();
	float d = mPool->distance();

	if( !check() )
		return Status::Error;

    bool isNeighbourPool = lastTask.isValid() &&
            (((lastTask.mPool->index() + 1) == mPool->index()) ||
            (lastTask.mPool->index() == (mPool->index() + 1)));

	switch(mType)
	{
		case Type::Goto:
		case Type::Pick:

			if( Type::Drop == lastTask.type() )
			{
                float cx = mCrane->pos().x();

				// if on the same pool - just move verticaly
                if( (lastTask.mPool == mPool) && (Type::Pick == mType) )
				{
                    mCrane->pathGotoV( p.mSqueezV, mPool, true, mMsec1 );
                    mCrane->pathGotoV( p.mLoadV );
					break;
                }


                if( !isNeighbourPool ) {
                    // if it's not a neighbour - remove the crane horizontaly
                    mCrane->pathGotoH( d > cx ? cx + p.mApprH : cx - p.mApprH );

                    // and goto empty altitude to run above the drums
                    // if crane hits drums
                    // if creane runs freely in lowest position
                    // this V movement to mEmpty can be commented
                    // mCrane->pathGotoV( p.mEmptyV );
                }
            }


            // if it's not a neighbour pool
            // or the previous pool is on the different altitude
            // goto aproaching distance to the pool
            if( !isNeighbourPool ||
                (ICAST(mPool->offsetV()) != ICAST(lastTask.pool()->offsetV())) )  {
                mCrane->pathGotoH( d > mCrane->pos().x() ? d - p.mApprH : d + p.mApprH );
            }


			if( Type::Goto == mType )
				break;

            // Here is only Pick:

            // make the same altitude as the pool
            mCrane->pathGotoV( p.mDropV + mPool->offsetV() );

            // aproach horizontaly
            mCrane->pathGotoH( d );

            // rise to sqeeze altitude
            mCrane->pathGotoV( p.mSqueezV, mPool, true, mMsec1 );

            // goto loaded altitude
            mCrane->pathGotoV( p.mLoadV );
		break;

		case Type::Dropret:
		case Type::Dropick:
		case Type::Drop:

			mCrane->pathGotoH(d);
            mCrane->pathGotoV(p.mDropV + mPool->offsetV(), mPool, false, mMsec2 ); // mMsec2 is how long should stay in the pool

			if( Type::Dropick == mType)
            {
                mCrane->pathGotoV( p.mSqueezV, mPool, true, mMsec1 );
                mCrane->pathGotoV( p.mLoadV );
            }
			else
			if( Type::Dropret == mType)
			{
                float offset = mPool->operation() == Pool::Operation::Loading ?
                            p.mWidth : p.mApprH;

                mCrane->pathGotoH(d > mCrane->pos().x() ? d - offset : d + offset);
                mCrane->pathGotoV( p.mEmptyV );
			}
		break;

		default:
			return Status::Error;
	}

	lastTask = *this;

	return Status::Working;
}

bool Task::check()
{
	if( mPool->isLocked())
	{
		mError = Error::PoolLocked;
		return false;
	}

	if( !mCrane->params().mArea.contains(mPool->pos()) )
	{
		mError = Error::AutsideArea;
		return false;
	}

	switch(mType)
	{
		case Type::Goto:
		break;

		case Type::Pick:
			if( mCrane->package() )
			{
				mError = Error::CraneFull;
				return false;
			}
			if( !mPool->package() )
			{
				mError = Error::PoolEmpty;
				return false;
			}
		break;

		case Type::Dropret:
		case Type::Dropick:
		case Type::Drop:
			if( !mCrane->package() )
			{
				mError = Error::CraneEmpty;
				return false;
			}
			if( mPool->package() )
			{
				mError = Error::PoolFull;
				return false;
			}
		break;
		default:
			return false;
	}

	return true;
}

QString Task::errorString()
{
	QString result;

	switch(mError)
	{
		case Error::OK: result = "Няма грешка"; break;
		case Error::CraneEmpty: result = "Манип. е празен";  break;
		case Error::CraneFull: result = "Манип. е пълен";  break;
		case Error::PoolEmpty: result = "Ваната е празна";  break;
		case Error::PoolFull: result = "Ваната е пълна";  break;
		case Error::AutsideArea: result = "Манип. извън зоната";  break;
		case Error::PoolLocked: result = "Ваната е заключена";  break;
	}

	return result;
}

QString Task::typeString()
{
	QString result;

	switch(mType)
	{
	case Type::None: result = "Невалиден"; break;
	case Type::Pick: result = "Вземи"; break;
	case Type::Drop: result = "Остави"; break;
	case Type::Dropick: result = "Потопи"; break;
	case Type::Dropret: result = "Върни"; break;
	case Type::Goto: result = "Отиди до"; break;
	case Type::Last: result = "Последна"; break;
	};

	return result;
}


bool Task::isValid()
{
	return mType > Type::None && mType < Type::Last;
}

QString Task::makeInfo(bool newLines)
{
	if( !isValid())
		QString("Невалидна");

    return QString("%1 %2%4(%3)").arg(mTypeNames[(int)mType]).arg(mPool->index()).arg(mPool->operationName()).arg(newLines ? "\n" : " ");
}

bool Task::isCompatible(Type t, bool isPackage)
{
    return  (isPackage && Type::Pick != t) ||
            (!isPackage && Type::Drop != t);
}


