#include "task.h"
#include "crane.h"
#include "pool.h"



QLinkedList<Task> Task::mList;
QLinkedList<Task>::Iterator Task::mListIt = Task::mList.end();
Task Task::mLast = Task();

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


void Task::create(Type t, Crane* c, Pool* p, uint msec)
{
	mList.append(Task(t, c, p, msec));

	// start
	if( 1 == mList.count() )
		mListIt = mList.begin();
}

Task::Status Task::work()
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

			if( Drop == mLast.type() )
			{
				float cx = mCrane->pos().x();

				// if on the same pool - just move verticaly
				if( mLast.mPool == mPool)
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

		case Task::Dropick:
		case Task::Drop:
			if( !mCrane->package() )
				return Error;
			if( mPool->package() )
				return Error;

			mCrane->pathGotoH(d);
			mCrane->pathGotoV(p.mDropV, mPool, false, mMsec );

			if( Task::Drop == mType)
				break;
			mCrane->pathGotoV( p.mLoadV, mPool, true);
		break;

		default:
			return Error;
	}

	Task::mLast = *this;

	return Working;
}

Task::Status Task::next()
{
	if( mListIt == mList.end() )
		return NoTask;

	// get next task
	Task t = *mListIt;

	// remove current task
	mListIt = mList.erase(mListIt);
	return t.work();
}

bool Task::isValid()
{
	return mType > None && mType < Last;
}

bool Task::isWorking()
{
	return Task::mList.count() > 0;
}
