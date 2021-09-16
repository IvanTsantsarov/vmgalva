#ifndef TASK_H
#define TASK_H

#include <QLinkedList>
#include <QVector>
#include <QObject>

class Pool;
class Crane;
class Line;

typedef uint32_t TASK_ID;

#define TASK_ID_NONE 0
#define TASK_ID_INIT 1
#define TASK_ID_ESCAPE 2
#define TASK_ID_CONFIG 3
#define TASK_ID_START 4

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
        PoolBlocked,
        PoolUnreachable
	};

private:
    static TASK_ID mTaskIdUniq;
    TASK_ID mId = 0;
	Type mType = Type::None;
    bool mIsWait = false;
	Pool* mPool = nullptr;
	Crane* mCrane = nullptr;
	uint mMsec1 = 0;
	uint mMsec2 = 0;
	Error mError = Error::OK;

    // Is package ON THE CRANE
    bool mIsPackageBefore = false;
    bool mIsPackageAfter = false;


public:
	static QString mTypeNames[(int)Type::Last];

    Task();
    Task(const Task& t);
    Task(Crane* c, const Task& t);
    void operator = (const Task* t);
    void operator = (const Task& t);
    Task(bool isWait, Type t, Crane* c, Pool* p, bool isPackage, uint msec1 = 0, uint msec2 = 0);

    inline TASK_ID id(){ return mId; }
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
