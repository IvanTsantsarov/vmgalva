#ifndef PRODUCTIONPOOL_H
#define PRODUCTIONPOOL_H

#include <QString>
#include <QPointF>
#include <QRectF>

class ProductionPackage;
class Svg;
class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsProxyWidget;

class Pool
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
	static QString mSolutionNames[Type::Last];

	QPoint mPos;

	int mIndex = -1;
	Type mType = Type::None;
	float mDistance = 0.0f;
	ulong mDowntime = 0; // in milliseconds
	ulong mDowntimeAdd = 0; // additional downtime in milliseconds

	ProductionPackage* mPackage = nullptr;
	Svg *mPool = nullptr, *mGear = nullptr;
	QGraphicsRectItem* mSelection = nullptr;
	// QGraphicsProxyWidget* mForm = nullptr;

public:
	Pool(int index, Type type, QPointF pos, QGraphicsScene* scene);
	void setType(Type type){ mType = type; }
	int index(){ return mIndex; }

	void setPackage(ProductionPackage* package);
	ProductionPackage* pickPackage();
	bool hasPackage();

	float distance(){ return mDistance; }
	void setRotation(int rpm);
	static QString typeString(Type type){ return mSolutionNames[type]; }

	QPointF pos(){ return mPos; }
	QRectF rect();

	void markSelected();
	void markError();
	void markHover();
	void unmark();
	bool isInside(QPointF pt);
};

#endif // PRODUCTIONPOOL_H
