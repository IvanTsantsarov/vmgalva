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

public:
	static QString mTypeNames[Type::Last];

	Task(){}
	Task(Type t, Crane* c, Pool* p, uint msec = 0);
	Type type(){ return mType; }
	Pool *pool(){ return mPool; }
	Status work(Task& lastTask);

	bool isValid();

	QString makeInfo(bool newLines = false);
};
#endif // TASK_H
