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
	QList<ProductionPackage*> mPackages;
	QVector<Pool*> mPools;
	QSize mSize;
	float mMinDistPool;
	QGraphicsScene* mScene = nullptr;

	int mIndexPackage = 0;

	void deselectAllPools();
	Crane *mCrane;
	Serial* mSerial;

public:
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

	void commandReady();

};

#endif // PRODUCTIONLINE_H
