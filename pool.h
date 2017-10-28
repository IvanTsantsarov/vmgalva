#ifndef PRODUCTIONPOOL_H
#define PRODUCTIONPOOL_H

#include <QString>
#include <QPointF>
#include <QRectF>

#include "controlelement.h"

class ProductionPackage;
class Svg;
class QGraphicsScene;
class QGraphicsProxyWidget;
class QGraphicsSimpleTextItem;

class Pool : public ControlElement
{
public:
	enum Operation
	{
		None = 0,
		Loading,
		Degreasing,
		DegreasingElectro,
		Water,
		Pickling, // beizen
		YellowPass,
		BluePass,
		Zink,
		Last
	};

private:



	int mIndex = -1;
	Operation mOperation = Operation::None;
	QPoint mPos;
	ulong mDowntime = 0; // in milliseconds
	ulong mDowntimeAdd = 0; // additional downtime in milliseconds

	ProductionPackage* mPackage = nullptr;
	Svg *mPool = nullptr, *mGear = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;

	// QGraphicsProxyWidget* mForm = nullptr;

public:
	static QString mOperationNames[Operation::Last];

	Pool(int index, Operation op, QPointF pos, QGraphicsScene* scene);
	~Pool();

	void setOperation(Operation op);
	void setDistance(float distance);
	int index(){ return mIndex; }

	void setPackage(ProductionPackage* package);
	ProductionPackage* pickPackage();
	bool hasPackage();

	float distance(){ return mPos.x(); }
	Operation operation(){ return mOperation; }
	void setRotation(int rpm);
	static QString operationString(Operation op){ return mOperationNames[op]; }

	QPointF pos(){ return mPos; }
	QRectF rect();
};



#endif // PRODUCTIONPOOL_H
