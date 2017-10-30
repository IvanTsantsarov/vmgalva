#include <QMutexLocker>

#include "task.h"
#include "crane.h"
#include "pool.h"


QMutex Task::mMutex;
QLinkedList<Task> Task::mList;
QLinkedList<Task>::Iterator Task::mListIt = Task::mList.end();
Task::Type Task::mLast = Task::None;

Task::Task(Type t, Crane* c, Pool* p)
{
	Q_ASSERT(t != None);
	Q_ASSERT(c);
	Q_ASSERT(p);

	mType = t;
	mCrane = c;
	mPool = p;
}


void Task::create(Type t, Crane* c, Pool* p)
{
	QMutexLocker m(&mMutex);

	mList.append(Task(t, c, p));

	// start ot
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

			if( Drop == Task::mLast )
			{
				float cx = mCrane->pos().x();
				mCrane->pathGotoH( d > cx ? cx + p.mApprH : cx - p.mApprH );
				mCrane->pathGotoV( p.mEmptyV );
			}

			mCrane->pathGotoH( d > mCrane->pos().x() ? d - p.mApprH : d + p.mApprH );
			mCrane->pathGotoV( p.mDropV );
			mCrane->pathGotoH( d );
			mCrane->pathGotoV( p.mLoadV, mPool, true, mPool->operation() == Pool::Loading ? 0 : 5000 );
		break;

		case Task::Drop:
			if( !mCrane->package() )
				return Error;
			if( mPool->package() )
				return Error;

			mCrane->pathGotoH(d);
			mCrane->pathGotoV(p.mDropV, mPool );
		break;

		default:
			return Error;
	}

	Task::mLast = mType;

	return Working;
}

Task::Status Task::next()
{
	QMutexLocker m(&mMutex);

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
