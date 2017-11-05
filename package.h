#ifndef PRODUCTIONPACKAGE_H
#define PRODUCTIONPACKAGE_H

#include <QPointF>

class Svg;
class QGraphicsScene;
class Pool;

class Package
{
	Svg* mDrum = nullptr;
	Svg* mHandle = nullptr;
public:
	Package(QPointF pos, QGraphicsScene* scene);
	~Package();
	void setPos(QPointF pos);
	void setRotation(int rpm = true);
	float handleHeight();
};

#endif // PRODUCTIONPACKAGE_H
