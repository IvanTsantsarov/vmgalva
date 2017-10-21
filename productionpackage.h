#ifndef PRODUCTIONPACKAGE_H
#define PRODUCTIONPACKAGE_H

#include <QPointF>

class SceneElement;
class QGraphicsScene;
class ProductionPool;

class ProductionPackage
{
	SceneElement* mPackage = nullptr;
public:
	ProductionPackage(QGraphicsScene* scene, QPointF pos);
	void setDistance(float distance);
	void setPos(QPointF pos);
};

#endif // PRODUCTIONPACKAGE_H
