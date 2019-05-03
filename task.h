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
		Goto, // goto to pool
		Last
	};

	enum struct Status
	{
		Error = 0,
		Working,
		NoTask
	};

	enum struct Error
	{
		OK = 0,
		CraneEmpty,
		CraneFull,
		PoolEmpty,
		PoolFull,
		AutsideArea,
		PoolLocked
	};

private:
	Type mType = Type::None;
	Pool* mPool = nullptr;
	Crane* mCrane = nullptr;
	uint mMsec1 = 0;
	uint mMsec2 = 0;
	Error mError = Error::OK;
    bool mIsPackageBefore = false;
    bool mIsPackageAfter = false;

public:
	static QString mTypeNames[(int)Type::Last];

	Task(){}
    Task(Type t, Crane* c, Pool* p, bool isPackage, uint msec1, uint msec2);

	Type type(){ return mType; }
	Pool *pool(){ return mPool; }
	Status work(Task& lastTask);
	bool check();
	Error error(){ return mError; }
	QString errorString();
	QString typeString();

	bool isValid();

	QString makeInfo(bool newLines = false);
    bool isPackageBefore(){ return mIsPackageBefore; }
    bool isPackageAfter(){ return mIsPackageAfter; }
    static bool isCompatible(Type t, bool isPackage);
    float calculateDuration();
};
#endif // TASK_H
