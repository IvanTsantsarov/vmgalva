#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

#include <QList>
#include <QVector>
#include <QTimer>

#include "pool.h"

class Svg;
class ProductionPackage;
class Pool;
class Crane;
class QGraphicsScene;
class Serial;

class Line
{
	enum Mode
	{
		Off = 0,
		Manual = 1,
		Auto
	};

	QList<ProductionPackage*> mPackages;
	QVector<Pool*> mPools;
	QSize mSize;
	float mMinDistPool;
	QGraphicsScene* mScene = nullptr;

	int mIndexPackage = 0;

	void deselectAllPools();
	Crane *mCrane;
	Serial* mSerial;

	void commandReady();


public:
	struct CraneParams
	{
		// area of operation of the crane
		QRectF mArea;

		// vertical distance of the crane when loaded, emty and when it's dropping package
		float mLoadV = 0.0f, mEmptyV = 0.0f, mDropV = 0.0f;

		// horisontal approach of the crane's tool (hook) when picking or droping the package
		float mApprH = 0.0f;
	};

	CraneParams mCraneParams;

	Line(QGraphicsScene* scene, float width, float height, float minDistPool);
	~Line();

	int addPool(Pool::Operation op = Pool::Water, float distance = -1.0f);
	int addPackage(const uint poolIndex = 0);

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

	// manual movement
	// -1, 0, 1
	void craneMoveH(int dir = 0);
	void craneMoveV(int dir = 0);

	// pick package from the pool
	bool cranePick(int fromPool);

	// drop package from the pool
	bool craneDrop(int atPool, int nextPool = -1);
};

#endif // PRODUCTIONLINE_H
