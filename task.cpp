#include "task.h"
#include "crane.h"
#include "pool.h"

#include "mainwindow.h"


QLinkedList<Task> Task::mList;
QLinkedList<Task>::Iterator Task::mListIt = Task::mList.end();
Task Task::mLast = Task();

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


void Task::create(Type t, Crane* c, Pool* p, uint msec)
{
	Task task(t, c, p, msec);
	mList.append(task);

	// update tasks in ui
	gMainWindow->addTask(&task);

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

	Task::mLast = *this;

	return Working;
}

QVector<Task> Task::tasks()
{
	QVector<Task> all;
	all.reserve(mList.count());

	foreach (Task t, mList)
		all.append(t);

	return all;
}

Task::Status Task::next()
{
	if( mListIt == mList.end() )
	{
		if( mLast.mCrane )
			mLast.mCrane->setVisualStatus("Чака задача...");
		gMainWindow->onNextTask();
		return NoTask;
	}

	// get next task
	Task t = *mListIt;

	// remove current task
	mListIt = mList.erase(mListIt);

	// update tasks in ui
	gMainWindow->onNextTask(&t);

	// show task on the crane
	t.mCrane->setVisualStatus(t.makeInfo(true));

	return t.work();
}

bool Task::isValid()
{
	return mType > None && mType < Last;
}

QString Task::makeInfo(bool newLines)
{
	return QString("%1 %2%4(%3)").arg(mTypeNames[mType]).arg(mPool->index() + 1).arg(mPool->operationName()).arg(newLines ? "\n" : " ");
}

void Task::removeAll()
{
	mList.clear();
	mListIt = mList.end();
}

bool Task::isWorking()
{
	return Task::mList.count() > 0;
}
