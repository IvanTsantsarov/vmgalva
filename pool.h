#ifndef PRODUCTIONPOOL_H
#define PRODUCTIONPOOL_H

#include <QString>
#include <QPointF>
#include <QRectF>
#include <QTime>

#include "controlelement.h"
#include "packageholder.h"

class Package;
class Svg;
class QGraphicsScene;
class QGraphicsProxyWidget;
class QGraphicsSimpleTextItem;
class Clock;
class Crane;
class DirAnim;

class Pool : public ControlElement,  public PackageHolder
{
public:
	enum struct Operation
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

	Operation mOperation = Operation::None;
	QPoint mPos;
	ulong mDowntime = 0; // in milliseconds
	ulong mDowntimeAdd = 0; // additional downtime in milliseconds

    Svg *mPool = nullptr, *mGear = nullptr, *mLock = nullptr;
    DirAnim* mAnimDropPick = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;

	Clock* mClock = nullptr;

	// QGraphicsProxyWidget* mForm = nullptr;
	int mRPM = 0;

	Crane* mCraneLock = nullptr;
	bool mIsStepReady = false; // is production ready for moving into new pool
    void updateVisuals();
public:
	Pool(uchar index, Operation op, QPointF pos, QGraphicsScene* scene);
	~Pool();

	static QString mOperationNames[(int)Operation::Last];

	QString operationName();
    static QString opName(Pool::Operation op);
    static QString svgName(Pool::Operation op, bool *isGear = nullptr);

	void setOperation(Operation op);
	void setDistance(float distance);

    void dropPackage(Package* package, uint secInitial = 0);
	Package* pickPackage();
	Package* package(){ return mPackage; }

	float distance(){ return mPos.x(); }
	Operation operation(){ return mOperation; }
	void setRotation(int rpm);
	static QString operationString(Operation op){ return mOperationNames[(int)op]; }

	QPointF pos(){ return mPos; }
	QPointF center();
	QRectF rect();

	void update();

    bool lock(Crane* byCrane);
	bool isLockedByCrane(Crane* byCrane);
    bool isLocked(){ return nullptr != mCraneLock; }
    bool unlock(Crane* byCrane);

    bool isStepReady(){ return mIsStepReady; }

    void showDropAnim();
    void showPickAnim();
    void hideAnim();

    void save(QByteArray& ba);
    Manifacture *load(QByteArray& ba, int& pos);
};

#endif // PRODUCTIONPOOL_H
