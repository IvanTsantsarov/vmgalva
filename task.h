#ifndef TASK_H
#define TASK_H

#include <QLinkedList>
#include <QMutex>

class Pool;
class Crane;

class Task
{
public:
	enum Type
	{
		None = 0,
		Pick, // pick production from pool
		Drop, // drop production to pool
		Dropick, // drop and pick
		Last
	};

	enum Status
	{
		Error = 0,
		Working,
		NoTask
	};

private:
	Type mType = None;
	Pool* mPool = nullptr;
	Crane* mCrane = nullptr;
	static Type mLast;

	static QMutex mMutex;
	static QLinkedList<Task> mList;
	static QLinkedList<Task>::Iterator mListIt;
	Task(Type t, Crane* c, Pool* p);
	static void create(Type t, Crane* c, Pool* p);

	Status work();

public:

	Type type(){ return mType; }
	Pool*pool(){ return mPool; }

	static void pick(Crane* c, Pool* p){ return create(Pick, c, p); }
	static void drop(Crane* c, Pool* p){ return create(Drop, c, p); }
	static Status next();
	bool isValid();

	static bool isWorking();
};
#endif // TASK_H
