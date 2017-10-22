#ifndef PRODUCTIONPACKAGE_H
#define PRODUCTIONPACKAGE_H

#include <QPointF>

class ElementScene;
class QGraphicsScene;
class Pool;

class ProductionPackage
{
	ElementScene* mPackage = nullptr;
public:
	ProductionPackage(QPointF pos, QGraphicsScene* scene);
	void setDistance(float distance);
	void setPos(QPointF pos);
	void setRotation(int rpm = true);
};

#endif // PRODUCTIONPACKAGE_H
