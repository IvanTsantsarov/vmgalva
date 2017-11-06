#include "task.h"
#include "crane.h"
#include "pool.h"

#include "mainwindow.h"


QString Task::mTypeNames[Task::Type::Last] =
{
	"Празна",
	"Взимане от",
	"Поставяне в",
	"Закратко в",
	"Поставяне осв. в"
};

Task::Task(Type t, Crane* c, Pool* p, uint msec)
{
	Q_ASSERT(t != None);
	Q_ASSERT(c);
	Q_ASSERT(p);

	mType = t;
	mCrane = c;
	mPool = p;
	mMsec = msec;
}



Task::Status Task::work(Task& lastTask)
{
	Crane::Params p = mCrane->params();
	float d = mPool->distance();

	switch(mType)
	{
		case Task::Pick:
			if( mCrane->package() )
				return Error;
			if( !mPool->package() )
				return Error;

			if( Drop == lastTask.type() )
			{
				float cx = mCrane->pos().x();

				// if on the same pool - just move verticaly
				if( lastTask.mPool == mPool)
				{
					mCrane->pathGotoV( p.mLoadV, mPool, true, mMsec );
					break;
				}

				mCrane->pathGotoH( d > cx ? cx + p.mApprH : cx - p.mApprH );
				mCrane->pathGotoV( p.mEmptyV );
			}

			mCrane->pathGotoH( d > mCrane->pos().x() ? d - p.mApprH : d + p.mApprH );
			mCrane->pathGotoV( p.mDropV );
			mCrane->pathGotoH( d );
			mCrane->pathGotoV( p.mLoadV, mPool, true, mMsec );
		break;

		case Task::Dropret:
		case Task::Dropick:
		case Task::Drop:
			if( !mCrane->package() )
				return Error;
			if( mPool->package() )
				return Error;

			mCrane->pathGotoH(d);
			mCrane->pathGotoV(p.mDropV, mPool, false, mMsec );

			if( Task::Dropick == mType)
				mCrane->pathGotoV( p.mLoadV, mPool, true);
			else
			if( Task::Dropret == mType)
			{
				mCrane->pathGotoH(d > mCrane->pos().x() ? d - p.mApprH : d + p.mApprH);
				mCrane->pathGotoV( p.mEmptyV );
			}
		break;

		default:
			return Error;
	}

	lastTask = *this;

	return Working;
}


bool Task::isValid()
{
	return mType > None && mType < Last;
}

QString Task::makeInfo(bool newLines)
{
	return QString("%1 %2%4(%3)").arg(mTypeNames[mType]).arg(mPool->index() + 1).arg(mPool->operationName()).arg(newLines ? "\n" : " ");
}


