#ifndef PRODUCTIONPOOL_H
#define PRODUCTIONPOOL_H

#include <QString>
#include <QPointF>
#include <QRectF>
#include <QTime>
#include <QObject>

#include "controlelement.h"
#include "packageholder.h"
#include "schedule.h"
#include "Controller/Arduino/defines.h"

class Package;
class Svg;
class QGraphicsScene;
class QGraphicsProxyWidget;
class QGraphicsSimpleTextItem;
class Clock;
class Crane;
class DirAnim;

class Pool : public QObject, public ControlElement,  public PackageHolder
{
    Q_OBJECT
public:
	enum struct Operation
	{
        None = 0,

        // first pool - loading
        Loading,

        // common purpose water
        Water,

        // Operations are ordered by previlege
        Degreasing,
        DegreasingWater,

        DegreasingEl,
        DegreasingElWater,

		Pickling, // beizen
        PicklingWater,

        YellowPass,
        YellowPassWater,

        BluePass,
        BluePassWater,

        // next are waters
        Zinc,
        ZincWater,

        Last
	};

    class OperationDesc {
        int mPriv = -1;
        QString mName;
    public:
        OperationDesc() { }
        OperationDesc(const QString& _name, int _priv = 0)
        {
            mName = _name;
            mPriv = _priv;
        }

        QString name(){ return mName; }
        int priv(){ return mPriv; }

        void setPriv(int priv){ mPriv = priv; }
    };

    bool mIsStepReady = false;


private:

    QGraphicsScene* mScene = nullptr;

	Operation mOperation = Operation::None;
	QPoint mPos;
    float mOffsetV =  0.0f;
	ulong mDowntime = 0; // in milliseconds
	ulong mDowntimeAdd = 0; // additional downtime in milliseconds
    bool mIsBlocked = false;

    Svg *mPool = nullptr, *mGear = nullptr, *mLock = nullptr, *mBlock = nullptr;
    DirAnim* mAnimDropPick = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;

	Clock* mClock = nullptr;

	// QGraphicsProxyWidget* mForm = nullptr;
	int mRPM = 0;

	Crane* mCraneLock = nullptr;
    void updateVisuals();


public:
    Pool(uchar index, Operation op, QPointF pos, QGraphicsScene* scene, float offV);
	~Pool();

    static OperationDesc mOperations[static_cast<int>(Operation::Last)];
    static OperationDesc& opDesc(Operation op);
    static void setOperationPriv(Operation op, int priv);
    static inline QString opName(Pool::Operation op){ return opDesc(op).name(); }
    static inline int opPriv(Pool::Operation op){ return opDesc(op).priv(); }
    static void initOperations();

    static QString svgName(Pool::Operation op, bool *isGear = nullptr);

    void setOperation(Operation op);
	void setDistance(float distance);
    void setOffsetV(float v);

    inline QString operationName(){ return opName(mOperation); }
    inline int operationPriv(){ return opPriv(mOperation); }

    void dropPackage(Package* package, int secInitial = 0, bool isShowClock = true);
    Package* pickPackage(uint8_t ci = -1);
	Package* package(){ return mPackage; }

	float distance(){ return mPos.x(); }
    float offsetV(){ return mOffsetV; }
	Operation operation(){ return mOperation; }
	void setRotation(int rpm);

	QPointF pos(){ return mPos; }
    QPointF center(bool isOffsetV = false);
	QRectF rect();

	void update();

    bool lock(Crane* byCrane);
	bool isLockedByCrane(Crane* byCrane);
    inline bool isLocked(){ return nullptr != mCraneLock; }
    bool unlock(Crane* byCrane);
    void block(bool is = true);
    inline bool isBlocked(){ return mIsBlocked; }

    inline bool isLockedOrBlocked(){ return isLocked() || isBlocked(); }
    inline bool isFree() { return isEmpty() && !isLockedOrBlocked(); }

    void showDropAnim();
    void showPickAnim();
    void hideAnim();

    void save(QByteArray& ba);
    Recipe *load(QByteArray& ba, int& pos);

    bool isStepReady(){ return mIsStepReady; }

    Clock* clock(){ return mClock; }

    int privilege(){ return opPriv(mOperation); }

    bool hasRecipe();
    bool continueRecipe(Recipe *r);
    bool setRecipe(Recipe *r);

    void retranslate();
};

INCREMENT_ENUM_OPERATOR(Pool::Operation);


#endif // PRODUCTIONPOOL_H
