#ifndef PRODUCTIONPOOL_H
#define PRODUCTIONPOOL_H

#include <QString>
#include <QPointF>

class ProductionPackage;
class SceneElement;
class QGraphicsScene;

class ProductionPool
{
	ProductionPackage* mPackage = nullptr;
	QString mName;
	SceneElement *mPool = nullptr, *mGear = nullptr, *mEngine = nullptr;
	float mDistance = 0.0f;

public:
	ProductionPool(QString name, QPointF pos, float distance, QGraphicsScene* scene);
	void setName(QString name){ mName = name; }

	void setPackage(ProductionPackage* package);
	ProductionPackage* pickPackage();
	bool hasPackage();

	float distance(){ return mDistance; }
};

#endif // PRODUCTIONPOOL_H
