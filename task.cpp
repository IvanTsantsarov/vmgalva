#include "task.h"
#include "crane.h"
#include "pool.h"
#include "logger.h"


QString Task::mTypeNames[(int)Task::Type::Last] =
{
	"Празна",
	"Взимане от",
	"Поставяне в",
	"За кратко в",
	"Изход в",
	"Отиване до"
};

Task::Task(Type t, Crane* c, Pool* p, uint msec1, uint msec2)
{
	Q_ASSERT(t != Type::None);
	Q_ASSERT(c);
	Q_ASSERT(p);

	mType = t;
	mCrane = c;
	mPool = p;
	mMsec1 = msec1;
	mMsec2 = msec2;
}



Task::Status Task::work(Task& lastTask)
{
	Crane::Params p = mCrane->params();
	float d = mPool->distance();

	if( !check() )
		return Status::Error;

	if( Type::Goto == mType )
	{
		if( mCrane->isEmpty() && mPool->isFull() )
			mType = Type::Pick;
		else
		if( mCrane->isFull() && mPool->isEmpty())
		{
			mMsec1 = 0;
			mType = Type::Drop;
		}else
			mMsec1 = 0;
		// else just stay same type
	}


	switch(mType)
	{
		case Type::Goto:
		case Type::Pick:

			if( Type::Drop == lastTask.type() )
			{
				float cx = mCrane->pos().x();

				// if on the same pool - just move verticaly
				if( lastTask.mPool == mPool)
				{
					mCrane->pathGotoV( p.mLoadV, mPool, true, mMsec1 );
					break;
				}

				mCrane->pathGotoH( d > cx ? cx + p.mApprH : cx - p.mApprH );
				mCrane->pathGotoV( p.mEmptyV );
			}

			mCrane->pathGotoH( d > mCrane->pos().x() ? d - p.mApprH : d + p.mApprH );

			if( Type::Goto == mType )
				break;

			mCrane->pathGotoV( p.mDropV );
			mCrane->pathGotoH( d );
			mCrane->pathGotoV( p.mLoadV, mPool, true, mMsec1 );
		break;

		case Type::Dropret:
		case Type::Dropick:
		case Type::Drop:

			mCrane->pathGotoH(d);
			mCrane->pathGotoV(p.mDropV, mPool, false, mMsec2 );

			if( Type::Dropick == mType)
				mCrane->pathGotoV( p.mLoadV, mPool, true, mMsec1 );
			else
			if( Type::Dropret == mType)
			{
				mCrane->pathGotoH(d > mCrane->pos().x() ? d - p.mApprH : d + p.mApprH);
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
			if( mCrane->isFull() && mPool->isFull() )
			{
				gLog.error("Манип е пълен и ваната е пълна!");
				return false;
			}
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

	return QString("%1 %2%4(%3)").arg(mTypeNames[(int)mType]).arg(mPool->index() + 1).arg(mPool->operationName()).arg(newLines ? "\n" : " ");
}


