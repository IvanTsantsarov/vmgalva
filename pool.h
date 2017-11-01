#ifndef PRODUCTIONPOOL_H
#define PRODUCTIONPOOL_H

#include <QString>
#include <QPointF>
#include <QRectF>
#include <QTime>

#include "controlelement.h"

class Package;
class Svg;
class QGraphicsScene;
class QGraphicsProxyWidget;
class QGraphicsSimpleTextItem;

class Pool : public ControlElement
{
	/*
	class Clock
	{
		QGraphicsSimpleTextItem* mText = nullptr;
		
	public:		
		Clock();
		void setPos()
		void start();
		void stop();
	};
	*/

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
		Zinc,
		Last
	};

private:


	int mIndex = -1;
	Operation mOperation = Operation::None;
	QPoint mPos;
	ulong mDowntime = 0; // in milliseconds
	ulong mDowntimeAdd = 0; // additional downtime in milliseconds

	Package* mPackage = nullptr;
	Svg *mPool = nullptr, *mGear = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;
	

	QTime mTime;

	// QGraphicsProxyWidget* mForm = nullptr;
	int mRPM = 0;
public:
	static QString mOperationNames[Operation::Last];

	QString operationName();

	Pool(int index, Operation op, QPointF pos, QGraphicsScene* scene);
	~Pool();

	void setOperation(Operation op);
	void setDistance(float distance);
	int index(){ return mIndex; }

	void dropPackage(Package* package);
	Package* pickPackage();
	Package* package(){ return mPackage; }

	float distance(){ return mPos.x(); }
	Operation operation(){ return mOperation; }
	void setRotation(int rpm);
	static QString operationString(Operation op){ return mOperationNames[op]; }

	QPointF pos(){ return mPos; }
	QPointF center();
	QRectF rect();
	
	void update();
};



#endif // PRODUCTIONPOOL_H
