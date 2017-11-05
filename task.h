#ifndef TASK_H
#define TASK_H

#include <QLinkedList>
#include <QVector>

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
		Dropret, // return to loading pool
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


public:
	static QString mTypeNames[Type::Last];

	Task(){}
	Type type(){ return mType; }
	Pool*pool(){ return mPool; }

	static void pick(Crane* c, Pool* p, uint msec){ return create(Pick, c, p, msec); }
	static void drop(Crane* c, Pool* p){ return create(Drop, c, p); }
	static void dropick(Crane* c, Pool* p, uint msec){ return create(Dropick, c, p, msec); }
	static void dropret(Crane* c, Pool* p){ return create(Dropret, c, p); }

	static QVector<Task> tasks();
	static Status next();
	bool isValid();

	QString makeInfo(bool newLines = false);

	static void removeAll();

	static bool isWorking();
};
#endif // TASK_H
