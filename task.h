#ifndef TASK_H
#define TASK_H

#include <QLinkedList>
#include <QVector>
#include <QObject>

class Pool;
class Crane;
class Line;

class Task : public QObject
{
    Q_OBJECT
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
        PoolLocked,
        PoolBlocked
	};

private:
    static uint64_t mTaskId;
    uint32_t mId = 0;
	Type mType = Type::None;
    bool mIsWait = false;
	Pool* mPool = nullptr;
	Crane* mCrane = nullptr;
	uint mMsec1 = 0;
	uint mMsec2 = 0;
	Error mError = Error::OK;
    bool mIsPackageBefore = false;
    bool mIsPackageAfter = false;


public:
	static QString mTypeNames[(int)Type::Last];

    Task();
    Task(const Task& t);
    void operator = (const Task* t);
    void operator = (const Task& t);
    Task(bool isWait, Type t, Crane* c, Pool* p, bool isPackage, uint msec1, uint msec2);

    inline uint64_t id(){ return mId; }
    inline Type type(){ return mType; }
    inline Pool* pool(){ return mPool; }
    inline Crane* crane(){ return mCrane; }
    inline bool isWait(){ return mIsWait; }
    inline void waitFinished(){ mIsWait = false; }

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

    void save(QByteArray &ba);
    void load(QByteArray& ba, int& pos, Line* line);

    void clearPool(){ mPool = nullptr; }

};
#endif // TASK_H
