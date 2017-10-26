#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

#include <QList>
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
	QList<Pool*> mPools;
	float mFloorDistance = 0;
	QGraphicsScene* mScene = nullptr;

	int mIndexPackage = 0;

	void deselectAllPools();
	Crane *mCrane;
	Serial* mSerial;

public:
	Line(QGraphicsScene* scene, float floorDistance);
	~Line();

	int addPool(Pool::Type type = Pool::Water, float distance = -1.0f);
	int addPackage(const uint poolIndex = 0);

	bool startPool(const uint index, bool isOn);
	bool selectPool(const uint index);
	bool hoverPool(const uint index);

	int poolsCount();
	int packagesCount();
	Pool* pool(const uint index = 0);

	void update();
	void updateSerialSetup();

	void commandReady();

};

#endif // PRODUCTIONLINE_H
