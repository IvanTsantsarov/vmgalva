#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

#include <QList>
#include <QGraphicsScene>

#include "pool.h"


class ElementScene;
class ProductionPackage;
class Pool;
class Crane;
class QGraphicsScene;


class Line
{
	QList<ProductionPackage*> mPackages;
	QList<Pool*> mPools;
	float mFloorDistance = 0;
	QGraphicsScene* mScene = nullptr;

	int mIndexPackage = 0;

	void deselectAllPools();
public:
	Line(QGraphicsScene* scene, float floorDistance);

	int addPool(Pool::Type type = Pool::Water, float distance = -1.0f);
	int addPackage(const uint poolIndex = 0);

	bool startPool(const uint index, bool isOn);
	bool selectPool(const uint index);
	int poolsCount();
	int packagesCount();
};

#endif // PRODUCTIONLINE_H
