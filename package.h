#ifndef PRODUCTIONPACKAGE_H
#define PRODUCTIONPACKAGE_H

#include <QPointF>

class Svg;
class QGraphicsScene;
class Pool;
class Manifacture;

class Package
{
	Svg* mDrum = nullptr;
	Svg* mHandle = nullptr;
	Manifacture* mManifacture = nullptr;
public:
	Package(QPointF pos, QGraphicsScene* scene, Manifacture* m = nullptr);
	Manifacture* manifacture(){ return mManifacture; }
	~Package();
	void setPos(QPointF pos);
	void setRotation(int rpm = true);
	float hookHeight();
};

#endif // PRODUCTIONPACKAGE_H
