#include "productionpackage.h"
#include "sceneelement.h"

ProductionPackage::ProductionPackage(QGraphicsScene* scene, QPointF pos)
{
	mPackage = new SceneElement(":/res/package.svg", scene);
	mPackage->setPos(pos);
	mPackage->startRotation(60);
}

void ProductionPackage::setDistance(float distance)
{
	mPackage->setX(distance);
}

void ProductionPackage::setPos(QPointF pos)
{
	mPackage->setPos(pos);
}

