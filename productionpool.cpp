#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include "productionpool.h"
#include "sceneelement.h"

ProductionPool::ProductionPool(QString name, QPointF pos, float distance, QGraphicsScene* scene)
{
	setName(name);
	mDistance = distance;

	mGear = new SceneElement(":/res/gear.svg", scene);
	mGear->startRotation(-60);
	mGear->setPos(pos);

	mPool = new SceneElement(":/res/pool.svg", scene);
	mPool->setPos(pos);

	QGraphicsSimpleTextItem* text = scene->addSimpleText(name);
	text->setPos(pos + QPointF(0, 50));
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
