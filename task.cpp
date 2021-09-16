#include "crane.h"
#include "line.h"
#include "task.h"
#include "crane.h"
#include "pool.h"
#include "logger.h"
#include "macros.h"

TASK_ID Task::mTaskIdUniq = TASK_ID_START;

QString Task::mTypeNames[(int)Task::Type::Last] =
{
    tr("Empty"),
    tr("Picking from"),
    tr("Droping into"),
    tr("For "),
    tr("Exit in"),
    tr("Going to")
};

Task::Task(){
    mId = ++mTaskIdUniq;
}

Task::Task(bool isWait, Task::Type t, Crane *c, Pool *p, bool isPackage, uint msec1, uint msec2)
{
    Q_ASSERT(t != Type::None);
    Q_ASSERT(c);
    Q_ASSERT(p);
    Q_ASSERT(Task::isCompatible(t, isPackage));

    mId = ++mTaskIdUniq;


    mType = t;
    mIsWait = isWait;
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

Task::Task(const Task &t) : QObject(nullptr)
{
    *this = &t;
}

Task::Task(Crane *c, const Task &t) : QObject(nullptr)
{
    *this = &t;
    mCrane = c;
}


void Task::operator =(const Task &t)
{
   *this = &t;
}

void Task::operator = (const Task* t)
{
    mId = t->mId;
    mIsWait = t->mIsWait;
    mType = t->mType;
    mPool = t->mPool;
    mCrane = t->mCrane;
    mMsec1 = t->mMsec1;
    mMsec2 = t->mMsec2;
    mError = t->mError;
    mIsPackageBefore = t->mIsPackageBefore;
    mIsPackageAfter = t->mIsPackageAfter;
}

Task::Status Task::work(Task& lastTask)
{
	Crane::Params p = mCrane->params();
	float d = mPool->distance();

	if( !check() )
		return Status::Error;

	switch(mType)
	{
		case Type::Goto:
        case Type::Pick:
        {
            if( (Type::Drop == lastTask.type()) &&
                (Type::Pick == mType)  &&
                (nullptr != mPool) &&
                (lastTask.mPool == mPool) )

			{
				// if on the same pool - just move verticaly
                mCrane->pathGotoV( id(), p.mSqueezV, mPool, true, mMsec1 );
                mCrane->pathGotoV( id(), p.mLoadV );
                break;
            }

            // destination height
            float h = p.mDropV + mPool->offsetV();

            // if crane is at the different level
            // or it needs to go to the pools
            // approach at specified distance
            if( (Type::Goto == mType) ||
                (ICAST(mCrane->pos().y()) != int(h)) )
            {
                // first interruptable path element (there are only two interruptable H elements)
                mCrane->pathGotoH( id(), d > mCrane->pos().x() ? d - p.mApprH : d + p.mApprH, true );
            }


            if( Type::Goto == mType ) {
				break;
            }

            // Here is only Pick:

            // make the same altitude as the pool
            mCrane->pathGotoV( id(), h );

            // aproach horizontaly
            mCrane->pathGotoH( id(), d );

            // rise to sqeeze altitude
            mCrane->pathGotoV( id(), p.mSqueezV, mPool, true, mMsec1 );

            // goto loaded altitude
            mCrane->pathGotoV( id(), p.mLoadV );
            break;
        }
		case Type::Dropret:
		case Type::Dropick:
		case Type::Drop:

            // second interruptable path element (there are only two interruptable H elements)
            mCrane->pathGotoH(id(), d, true);

            // drop to pool's height
            mCrane->pathGotoV(id(), p.mDropV + mPool->offsetV(), mPool, false, mMsec2 ); // mMsec2 is how long should stay in the pool

			if( Type::Dropick == mType)
            {
                mCrane->pathGotoV( id(), p.mSqueezV, mPool, true, mMsec1 );
                mCrane->pathGotoV( id(), p.mLoadV );
            }
			else
			if( Type::Dropret == mType)
			{
                float offset = mPool->operation() == Pool::Operation::Loading ?
                            p.mWidth : p.mApprH;

                mCrane->pathGotoH( id(), d > mCrane->pos().x() ? d - offset : d + offset);
                mCrane->pathGotoV( id(), p.mEmptyV );
			}
		break;

		default:
			return Status::Error;
	}

    lastTask = this;

	return Status::Working;
}

bool Task::check()
{
    if( mPool && !mCrane->canReachPool(mPool->index()) ) {
        mError = Error::PoolUnreachable;
        return false;
    }

    if( mPool->isLocked() && !isWait() )
	{
		mError = Error::PoolLocked;
		return false;
	}

    if( mPool->isBlocked() )
    {
        mError = Error::PoolBlocked;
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
            if( !mPool->package() && !isWait() )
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
            if( mPool->package() && !isWait() )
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
        case Error::OK: result = tr("No error"); break;
        case Error::CraneEmpty: result = tr("Crane is empty");  break;
        case Error::CraneFull: result = tr("Crane is not empty");  break;
        case Error::PoolEmpty: result = tr("Pool is empty");  break;
        case Error::PoolFull: result = tr("Pool is not empty");  break;
        case Error::AutsideArea: result = tr("Crane outside of the zone");  break;
        case Error::PoolLocked: result = tr("Pool is locked");  break;
        case Error::PoolBlocked: result = tr("Pool is blocked");  break;
        case Error::PoolUnreachable: result = tr("Pool is unreachable");  break;
	}

	return result;
}

QString Task::typeString()
{
	QString result;

	switch(mType)
	{
    case Type::None: result = tr("Invalid"); break;
    case Type::Pick: result = tr("Pick"); break;
    case Type::Drop: result = tr("Drop"); break;
    case Type::Dropick: result = tr("Sink"); break;
    case Type::Dropret: result = tr("Return"); break;
    case Type::Goto: result = tr("Go to"); break;
    case Type::Last: result = tr("Last"); break;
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
        QString( tr("Invalid"));

    return QString("%1%2 %3%4(%5)")
            .arg(mTypeNames[(int)mType])
            .arg( Type::Dropick == mType ? QString(" %1 " + tr("сек в")).arg(mMsec2/1000) : " ")
            .arg(mPool->index())
            .arg(newLines ? "\n" : " ")
            .arg(mPool->operationName());
}

bool Task::isCompatible(Type t, bool isPackage)
{
    return  (isPackage && Type::Pick != t) ||
            (!isPackage && Type::Drop != t);
}

float Task::calculateDuration()
{
    // TODO
    return -1.0f;
}

void Task::save(QByteArray &ba)
{
    BYTE_ARRAY_APPEND(ba, mType);

    qint8 idx =  mPool ? mPool->index() : -1;
    BYTE_ARRAY_APPEND(ba, idx);
    idx =  mCrane ? mCrane->index() : -1;
    BYTE_ARRAY_APPEND(ba, idx);

    BYTE_ARRAY_APPEND(ba, mMsec1);
    BYTE_ARRAY_APPEND(ba, mMsec2);
    BYTE_ARRAY_APPEND(ba, mIsPackageBefore);
    BYTE_ARRAY_APPEND(ba, mIsPackageAfter);
}

void Task::load(QByteArray &ba, int &pos, Line *line)
{
    BYTE_ARRAY_READ(ba, mType, pos);
    qint8 idx;

    BYTE_ARRAY_READ(ba, idx, pos);
    mPool = 0 <= idx ? line->pool(idx) : nullptr;
    BYTE_ARRAY_READ(ba, idx, pos);
    mCrane = 0 <= idx ? line->crane(static_cast<uint8_t>(idx)) : nullptr;
    BYTE_ARRAY_READ(ba, mMsec1, pos);
    BYTE_ARRAY_READ(ba, mMsec2, pos);
    BYTE_ARRAY_READ(ba, mIsPackageBefore, pos);
    BYTE_ARRAY_READ(ba, mIsPackageAfter, pos);
}
