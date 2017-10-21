#include <QGraphicsScene>
#include "productionpool.h"
#include "sceneelement.h"

ProductionPool::ProductionPool(QString name, float distance, QPointF pos, QGraphicsScene* scene)
{
	setName(name);
	mDistance = distance;

	mGear = new SceneElement(":/res/gear.svg", scene);
	mPool = new SceneElement(":/res/pool.svg", scene);
}

void ProductionPool::setPackage(ProductionPackage* package)
{
	mPackage = package;
}

ProductionPackage* ProductionPool::pickPackage()
{
	ProductionPackage* p = mPackage;
	mPackage = nullptr;
	return p;
}

bool ProductionPool::hasPackage()
{
	return mPackage != nullptr;
}
