#include "task.h"
#include "crane.h"
#include "pool.h"

#include "mainwindow.h"


QString Task::mTypeNames[(int)Task::Type::Last] =
{
	"Празна",
	"Взимане от",
	"Поставяне в",
	"Закратко в",
	"Поставяне осв. в"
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

	switch(mType)
	{
		case Type::Pick:
			if( mCrane->package() )
				return Status::Error;
			if( !mPool->package() )
				return Status::Error;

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
			mCrane->pathGotoV( p.mDropV );
			mCrane->pathGotoH( d );
			mCrane->pathGotoV( p.mLoadV, mPool, true, mMsec1 );
		break;

		case Type::Dropret:
		case Type::Dropick:
		case Type::Drop:
			if( !mCrane->package() )
				return Status::Error;
			if( mPool->package() )
				return Status::Error;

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


bool Task::isValid()
{
	return mType > Type::None && mType < Type::Last;
}

QString Task::makeInfo(bool newLines)
{
	return QString("%1 %2%4(%3)").arg(mTypeNames[(int)mType]).arg(mPool->index() + 1).arg(mPool->operationName()).arg(newLines ? "\n" : " ");
}


