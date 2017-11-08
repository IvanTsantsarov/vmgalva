#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

#include <QList>
#include <QVector>
#include <QTimer>

#include "Controller/Arduino/defines.h"

class Svg;
class Package;
class Pool;
class Crane;
class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsSimpleTextItem;
class Serial;

class Line
{
public:
	enum struct Mode
	{
		Off = 0,
		Manual,
		SemiAuto,
		Auto,
		Game
	};

private:
	Mode mMode = Mode::Manual;

	QList<Package*> mPackages;
	QVector<Pool*> mPools;
	QSize mSize;
	float mMinDistPool;
	QGraphicsScene* mScene = nullptr;

	int mIndexPackage = 0;

	void deselectAllPools();
	Crane *mCranes[CRANES_COUNT];
	Crane *mCrane = nullptr;
	CraneIndex mCurrentCrane = CraneIndex::Front;

	Serial* mSerial = nullptr;

	void commandReady();

	float mSimSpeed = 1.0f;

	bool mIsReadyForAuto = false;


public:

	Line(QGraphicsScene* scene, float width, float height, float minDistPool,
		 float craneMinH, float craneMaxH, float craneMinV, float craneMaxV,
		 float craneLoadV, float craneEmptyV, float craneDropV, float craneApproach);

	~Line();

	void simEnable(bool is);
	void simSetSpeed(float k);
	float simSpeed(){ return mSimSpeed; }

	bool setMode(const Mode m);
	Mode mode(){ return mMode; }
	bool isManual(){ return Mode::Manual == mMode; }
	bool isSemiAuto(){ return Mode::SemiAuto == mMode; }
	bool isAuto(){ return Mode::Auto == mMode; }
	bool isGame(){ return Mode::Game == mMode; }

	int addPool(uint op, float distance = -1.0f);
	int addPackage(int poolIndex, uint initialSeconds = 0); // if poolIndex < 0 -> load crane
	bool removePackage(int poolIndex = -1);

	bool removePool(uint index);

	bool startPool(const uint index, bool isOn);
	bool selectPool(const uint index);
	int selectedPool();
	bool hoverPool(const uint index);

	int poolsCount();
	int packagesCount();
	Pool* pool(const uint index = 0);
	Crane* crane(CraneIndex index);

	void update();
	void updateSerialSetup();
	QPointF cranePos();



	// manual movement
	// -1, 0, 1
	void craneMoveH(int dir = 0);
	void craneMoveV(int dir = 0);

	// pick package from the pool
	bool cranePick(int fromPool);

	// drop package from the pool
	bool craneDrop(int atPool);

	// drop and pick for specified seconds
	bool craneDropick(int atPool, uint secDown, uint secDry);

	// drop and return back in mpty position
	bool craneDropret(int atPool);

	// cancel current task
	void craneCancelCurrentTask();

	void craneCancelAllTasks();

	// test crane initial position
	bool initCranesStartRect();

	bool isReadyForAuto();


	void selectCrane(CraneIndex crane);
	Crane* selectedCrane();
};

#endif // PRODUCTIONLINE_H
