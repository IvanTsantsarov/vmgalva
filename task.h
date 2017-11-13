#ifndef TASK_H
#define TASK_H

#include <QLinkedList>
#include <QVector>

class Pool;
class Crane;

class Task
{
public:
	enum struct Type
	{
		None = 0,
		Pick, // pick production from pool
		Drop, // drop production to pool
		Dropick, // drop and pick
		Dropret, // return to loading pool
		Last
	};

	enum struct Status
	{
		Error = 0,
		Working,
		NoTask
	};

private:
	Type mType = Type::None;
	Pool* mPool = nullptr;
	Crane* mCrane = nullptr;
	uint mMsec1 = 0;
	uint mMsec2 = 0;

public:
	static QString mTypeNames[(int)Type::Last];

	Task(){}
	Task(Type t, Crane* c, Pool* p, uint msec1 = 0, uint msec2 = 0);
	Type type(){ return mType; }
	Pool *pool(){ return mPool; }
	Status work(Task& lastTask);
	bool check();

	bool isValid();

	QString makeInfo(bool newLines = false);
};
#endif // TASK_H
