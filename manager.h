#ifndef MANAGER_H
#define MANAGER_H

#include <QVector>
#include "pool.h"
#include "Controller/Arduino/defines.h"

class Line;
class Package;
class Manifacture;

class Manager
{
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
    bool nextStep(Package* p, bool isMakeStep );

    Pool* firstFreePool(const Pool::Operation op, int from,
                        bool isBackward = false, Package *excludePackage = nullptr);

    typedef Schedule<Recipe> PoolSchedule;
    QVector<PoolSchedule> mPoolsSchedules;
    bool fillSchedule(Recipe* recipe);
    int mSecondsRemaining = -1;
public:
    Manager(Line* line);
    void on(bool is = true);
	void off(bool is = true);
    void update();
    bool addPackage(Recipe *recipe);
    bool clearPackage();
	bool setError(Error err, CraneIndex crane = CraneIndex::Invalid, int poolSrc = -1, int poolDst = -1);
	QString getErrorString();
    bool canPass(Recipe *recipe);
    Pool* freeLoadingPool();

    int secondsRemaining(){ return mSecondsRemaining; }

    bool moveReadyPackage(Pool* pool);
};

#endif // MANAGER_H
