#include "package.h"
#include "elementscene.h"

ProductionPackage::ProductionPackage(QPointF pos, QGraphicsScene* scene)
{
	mPackage = new ElementScene(":/res/package.svg", scene);
	mPackage->setPos(pos);
}

void ProductionPackage::setDistance(float distance)
{
	mPackage->setX(distance);
}

void ProductionPackage::setPos(QPointF pos)
{
	mPackage->setPos(pos);
}

void ProductionPackage::setRotation(int rpm)
{
	if( rpm )
		mPackage->startRotation(rpm);
	else
		mPackage->stopRotation();
}

