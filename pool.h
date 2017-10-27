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
	enum Type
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

	QPoint mPos;

	int mIndex = -1;
	Type mType = Type::None;
	float mDistance = 0.0f;
	ulong mDowntime = 0; // in milliseconds
	ulong mDowntimeAdd = 0; // additional downtime in milliseconds

	ProductionPackage* mPackage = nullptr;
	Svg *mPool = nullptr, *mGear = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;

	// QGraphicsProxyWidget* mForm = nullptr;

public:
	static QString mSolutionNames[Type::Last];

	Pool(int index, Type type, QPointF pos, QGraphicsScene* scene);
	~Pool();

	void setType(Type type);
	int index(){ return mIndex; }

	void setPackage(ProductionPackage* package);
	ProductionPackage* pickPackage();
	bool hasPackage();

	float distance(){ return mDistance; }
	Type type(){ return mType; }
	void setRotation(int rpm);
	static QString typeString(Type type){ return mSolutionNames[type]; }

	QPointF pos(){ return mPos; }
	QRectF rect();
};



#endif // PRODUCTIONPOOL_H
