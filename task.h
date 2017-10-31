#ifndef TASK_H
#define TASK_H

#include <QLinkedList>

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
	uint mMsec = 0;
	static Task mLast;

	static QLinkedList<Task> mList;
	static QLinkedList<Task>::Iterator mListIt;
	Task(Type t, Crane* c, Pool* p, uint msec = 0);
	static void create(Type t, Crane* c, Pool* p, uint msec = 0);

	Status work();
	Task(){}

public:

	Type type(){ return mType; }
	Pool*pool(){ return mPool; }

	static void pick(Crane* c, Pool* p, uint msec){ return create(Pick, c, p, msec); }
	static void drop(Crane* c, Pool* p){ return create(Drop, c, p); }
	static void dropick(Crane* c, Pool* p, uint msec){ return create(Dropick, c, p, msec); }
	static Status next();
	bool isValid();

	static bool isWorking();
};
#endif // TASK_H
