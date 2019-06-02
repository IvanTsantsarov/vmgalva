#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

#include <QList>
#include <QVector>
#include <QTimer>
#include <QSize>

#include "Controller/Arduino/defines.h"

class Svg;
class Package;
class Pool;
class Crane;
class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsSimpleTextItem;
class EthernetPort;
class Recipe;

class Line
{
public:
	enum struct Mode
	{
		Off = 0,
		Manual,
		Semi,
		Auto,
		Game
	};

private:
    Mode mMode = Mode::Off;
    Mode mModePrev = Mode::Off;

	QList<Package*> mPackages;
	QVector<Pool*> mPools;
	QSize mSize;
	float mMinDistPool;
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

    Line(QGraphicsScene* scene, float width, float height, float minDistPool);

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
    bool addPackage(uint poolIndex, const QString& recipe = "", uint initialSeconds = 0);
    bool addPackage(uint poolIndex, Recipe* recipe, int initialSeconds = 0);
    bool addPackage(CraneIndex ci, const QString& recipe = "", uint initialSeconds = 0);
    bool addPackage(CraneIndex ci, Recipe* recipe, uint initialSeconds = 0);

	bool removePackage(uint poolIndex);
	bool removePackage(CraneIndex ci);

	bool removePool(uint index);

	bool startPool(const uint index, bool isOn);
	bool selectPool(const uint index);
	int selectedPool();
	bool hoverPool(const uint index);

    inline uint cranesCount() { return static_cast<uint> (mCranes.count()); }
    inline uint poolsCount() { return static_cast<uint> (mPools.count()); }
    inline int packagesCount() { return mPackages.size(); }
	Pool* pool(const uint index = 0);
	Package* package(const uint index = 0);
    Crane* crane(CraneIndex craneIndex);
    Crane* crane(uint index);
	EthernetPort* eth(){ return mEth; }

    Pool* nearbyPool(CraneIndex ci);

	void sendParams();

    bool update();

	QPointF cranePos(CraneIndex ci);


	// manual movement
	// -1, 0, 1
	void craneMoveH(CraneIndex ci, int dir = 0);
	void craneMoveV(CraneIndex ci, int dir = 0);

	// pick package from the pool
    bool cranePick(CraneIndex ci, int fromPool, uint secDry);

	// drop package from the pool
	bool craneDrop(CraneIndex ci, int atPool);

	// drop and pick for specified seconds
	bool craneDropick(CraneIndex ci, int atPool, uint secDown, uint secDry);

	// drop and return back in mpty position
	bool craneDropret(CraneIndex ci, int atPool);

	// go to pool
	bool craneGoto(CraneIndex ci, int atPool);

    // goto initial posision
    void craneGotoInitial(CraneIndex ci);

	// cancel current task
	void craneCancelCurrentTask(CraneIndex ci);

	void craneCancelAllTasks(CraneIndex ci);

	bool cranePool(CraneIndex ci, uint pi);

    void showInMM(bool is = true);

    bool stateSave();
    bool stateLoad();

    qint64 secondsBetweenPools( uint pool1, uint pool2 );

    Crane* firstFullCrane();
};

#endif // PRODUCTIONLINE_H
