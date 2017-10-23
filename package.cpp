#include "package.h"
#include "svg.h"

ProductionPackage::ProductionPackage(QPointF pos, QGraphicsScene* scene)
{
	mPackage = new Svg(":/res/package.svg", scene);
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

