#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

#include <QList>
#include <QVector>
#include <QTimer>

#include "pool.h"

class Svg;
class Package;
class Pool;
class Crane;
class QGraphicsScene;
class Serial;

class Line
{
public:
	enum Mode
	{
		Off = 0,
		Manual,
		SemiAuto,
		Auto,
		Game
	};
private:
	Mode mMode = Manual;

	QList<Package*> mPackages;
	QVector<Pool*> mPools;
	QSize mSize;
	float mMinDistPool;
	QGraphicsScene* mScene = nullptr;
	QGraphicsRectItem* mStartRect = nullptr;
	QGraphicsSimpleTextItem * mStartRectText = nullptr;

	int mIndexPackage = 0;

	void deselectAllPools();
	Crane *mCrane = nullptr;
	Serial* mSerial = nullptr;

	void commandReady();

	float mSimSpeed = 1.0f;

	bool mIsStartRect = false;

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
	bool isManual(){ return Manual == mMode; }
	bool isSemiAuto(){ return SemiAuto == mMode; }
	bool isAuto(){ return Auto == mMode; }
	bool isGame(){ return Game == mMode; }

	int addPool(Pool::Operation op = Pool::Water, float distance = -1.0f);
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

	void update();
	void updateSerialSetup();
	QPointF cranePos();

	bool initStartRect();

	// manual movement
	// -1, 0, 1
	void craneMoveH(int dir = 0);
	void craneMoveV(int dir = 0);

	// pick package from the pool
	bool cranePick(int fromPool);

	// drop package from the pool
	bool craneDrop(int atPool);

	// drop and pick for specified seconds
	bool craneDropick(int atPool, uint seconds);

	// drop and return back in mpty position
	bool craneDropret(int atPool);

	// cancel current task
	void craneCancelCurrentTask();

	void craneCancelAllTasks();

	// test crane initial position
	bool craneCheckStartRect();
	bool craneIsInStartRect(){ return mIsStartRect; }

	void craneHideStartRect();
};

#endif // PRODUCTIONLINE_H
