#ifndef MANAGER_H
#define MANAGER_H

#include <QVector>
#include "pool.h"
#include "Controller/Arduino/defines.h"

class Line;
class Package;
class Manifacture;

class Manager : public QObject
{
    Q_OBJECT

	enum struct Error
	{
		Ok = 0, // not an error
		NoneStep, // step is type None
		NoFreePool, // no free pool (jam)
        NoFreePoolDipSeq, // no free pool after dipping sequence (jam)
		NextPoolFull, // Next pool is full (jam)
		NextPoolLocked, // Next pool is locked (jam)
        PackageNowere, // Package is not the crane and not in the pool
	};

	Error mError = Error::Ok;

	Line* mLine = nullptr;
	bool mIsOn = false;

    class Step {
        int mPoolStart = -1;
        int mPoolEnd = -1;
        int mCraneIndex = -1;
        bool mIsDip = false;
    public:
        Step( int _poolStart = -1, int _poolEnd = -1, int ci = -1, bool _isDip = false) :
            mPoolStart(_poolStart), mPoolEnd(_poolEnd), mCraneIndex(ci), mIsDip(_isDip) {}
        inline bool isValid() const { return -1 != mCraneIndex; }
        inline operator bool() const { return isValid(); }
        inline int poolStart(){ return mPoolStart; }
        inline int poolEnd(){ return mPoolEnd; }
        inline int craneIndex(){ return mCraneIndex; }
        inline bool isDip(){ return mIsDip; }
        static int dirByPools(int p1, int p2);
        inline int dir() {return dirByPools(mPoolStart, mPoolEnd);}
        inline int craneDir(Line* line);
        inline int craneDist(Line* line);
        inline int dist(Line* line);
    };

    Step nextStep(Package* p, bool isMakeStep );
    Step testPools(int poolStart, int poolEnd, Step exStep = Step());

    Pool* firstFreePool(const Pool::Operation op, int from,
                        bool isBackward = false, Package *excludePackage = nullptr);

    typedef Schedule<Recipe> PoolSchedule;
    QVector<PoolSchedule> mPoolsSchedules;
    int mSecondsRemaining = -1;

    bool mMoveIsFromLoading = false;
    Pool* mMovePool = nullptr;
    Package* mMovePackage = nullptr;
    int mMoveDrySec = 0;
    bool mMoveIsStarted = false;

public:
    Manager(Line* line);
    void on(bool is = true);
	void off(bool is = true);
    void update();
    bool addPackage(Recipe *recipe);
    bool clearPackage();
    bool setError(Error err, int crane = -1, int poolSrc = -1, int poolDst = -1);
	QString getErrorString();
    Pool* freeLoadingPool();

    int secondsRemaining(){ return mSecondsRemaining; }

    bool removePackageFromLoading(Pool* pool);
    bool movePackageToLoading(Pool* pool);
};

#endif // MANAGER_H
