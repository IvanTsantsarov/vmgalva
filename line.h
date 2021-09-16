#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

#include <QList>
#include <QVector>
#include <QTimer>
#include <QSize>
#include <QSize>

#include "Controller/Arduino/defines.h"
#include "task.h"

class Svg;
class Package;
class Pool;
class Crane;
class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsSimpleTextItem;
class EthernetPort;
class Recipe;
class Task;

class Line: public QObject
{
    Q_OBJECT
public:
	enum struct Mode
	{
		Off = 0,
		Manual,
		Semi,
		Auto,
		Game
	};

    struct Params {
        float mMinDistPool = 0.0f;
        float mMinDistCrane = 0.0f;
        float mMinDistCraneOk = 0.0f;
    };

private:
    Mode mMode = Mode::Off;
    Mode mModePrev = Mode::Off;
    Params mParams;

	QList<Package*> mPackages;
	QVector<Pool*> mPools;
	QSize mSize;
	QGraphicsScene* mScene = nullptr;

	void deselectAllPools();
    QVector<Crane*> mCranes;

	EthernetPort* mEth = nullptr;

	void commandReady();
	void handleError();

    bool mIsSimulation = false;
	float mSimSpeed = 1.0f;

	bool mIsReadyForAuto = false;

	bool craneTaskCheck(Crane* c, int poolIndex);
    bool mIsPaused = false;
    bool mIsLoadingState = false;

public:
    Line(uint8_t cranesCount, QGraphicsScene* scene, float width, float height, float minDistPool);
    void addCrane();
    void removeCrane(uint8_t index);

    void setParams(float minDistCrane, float minDistCraneOk){
        mParams.mMinDistCrane = minDistCrane;
        mParams.mMinDistCraneOk = minDistCraneOk;
    }
    Params params(){ return mParams; }

	~Line();

	void simEnable(bool is);
	void simSetSpeed(float k);
	float simSpeed(){ return mSimSpeed; }
    bool simIsEnabled(){ return mIsSimulation; }

	bool setMode(const Mode m);
	Mode mode(){ return mMode; }
    Mode modePrev(){ return mModePrev; }
	bool isManual(){ return Mode::Manual == mMode; }
	bool isSemiAuto(){ return Mode::Semi == mMode; }
	bool isAuto(){ return Mode::Auto == mMode; }
	bool isGame(){ return Mode::Game == mMode; }
    bool isPaused(){ return mIsPaused; }

	bool isReadyForAuto();

    int addPool(uint op, float distance = -1.0f, float offV = 0.0f);
    bool addPackagePool(int poolIndex, const QString& recipe = "", uint initialSeconds = 0);
    bool addPackagePool(int poolIndex, Recipe* recipe, int initialSeconds = 0);
    bool addPackageCrane(int ci, const QString& recipe = "", uint initialSeconds = 0);
    bool addPackageCrane(int ci, Recipe* recipe, uint initialSeconds = 0);

    bool removePackagePool(int poolIndex);
    bool removePackageCrane(int ci);

    bool removePool(int index);

    bool startPool(const int index, bool isOn);
    bool selectPool(const int index);
	int selectedPool();
    bool hoverPool(const int index);

    inline int cranesCount() { return mCranes.count(); }
    inline int poolsCount() { return mPools.count(); }
    inline int packagesCount() { return mPackages.size(); }
    Pool* pool(const int index = 0);
    Package* package(const int index = 0);
    Crane* crane(int index);
	EthernetPort* eth(){ return mEth; }

    Pool* nearbyPool(int ci);
    Pool* nearbyPool(float pos);

	void sendParams();

    bool update();

	QPointF cranePos(uint8_t ci);


	// manual movement
	// -1, 0, 1
	void craneMoveH(uint8_t ci, int dir = 0);
	void craneMoveV(uint8_t ci, int dir = 0);

    // pick best crane for the task
    void craneChooseBest(uint8_t& ci, Task::Type taskType, Crane** c, int poolIndex);

	// pick package from the pool
    bool cranePick(uint8_t ci, int fromPool, uint secDry, bool isWait = false);

	// drop package from the pool
    bool craneDrop(uint8_t ci, int atPool, bool isWait  = false);

	// drop and pick for specified seconds
    bool craneDropick(uint8_t ci, int atPool, uint secDown, uint secDry, bool isWait  = false);

	// drop and return back in mpty position
    bool craneDropret(uint8_t ci, int atPool, bool isWait  = false);

	// go to pool
	bool craneGoto(uint8_t ci, int atPool);

    // all cranes goes in initial position
    void cranesGotoInitial();

    // returns true if all cranes goes in initial position
    bool areCranesInitial();


	// cancel current task
	void craneCancelCurrentTask(uint8_t ci);

	void craneCancelAllTasks(uint8_t ci);

	bool cranePool(uint8_t ci, uint pi);

    void showInMM(bool is = true);

    bool stateSave();
    bool stateLoad();

    qint64 secondsBetweenPools( uint pool1, uint pool2 );

    Crane* firstFullCrane();

    void retranslate();

    Crane *bestCraneForTheTask(Task::Type taskType, int poolIndex);

    void onConnected();
};

#endif // PRODUCTIONLINE_H
