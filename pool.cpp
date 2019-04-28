#include <QGraphicsScene>
#include <QGraphicsSvgItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsProxyWidget>
#include <QFontMetrics>

#include "pool.h"
#include "recipe.h"
#include "clock.h"
#include "package.h"
#include "diranim.h"

#include "svg.h"

#define POOL_TEXT_SIZE 160

QString Pool::mOperationNames[(int)Pool::Operation::Last] =
{
	"Празен",

    "Цинк",
    "Обезм.",
    "Ел. обезм",
	"Байц",
    "Жълто пас",
    "Синьо пас",

    "Вода",
    "Вода об",
    "Вода бц",
    "Вода пас",
    "Вода цинк",

    "Зареждане",
};

QString Pool::operationName()
{
    return opName(mOperation);
}

QString Pool::opName(Pool::Operation op)
{
    return mOperationNames[(int)op];
}

QString Pool::svgName(Pool::Operation op, bool* isGear)
{
    if(isGear) *isGear = true;

    QString opSvg;
    // decide witch svg file to open from the resource file for specified operation
    switch(op)
    {
        case Operation::None: opSvg = "pool_none"; if(isGear) *isGear = false; break;
        case Operation::Loading: opSvg = "pool_loading";  if(isGear) *isGear = false; break;
        case Operation::Degreasing: opSvg = "pool_degreasing"; break;
        case Operation::DegreasingElectro: opSvg = "pool_degreasing_electro"; break;

        case Operation::Pickling: opSvg = "pool_pickling"; break;
        case Operation::YellowPass: opSvg = "pool_yellow"; break;
        case Operation::BluePass: opSvg = "pool_blue"; break;
        case Operation::Zinc: opSvg = "pool_zinc"; break;
        case Operation::WaterDegreasingEl: opSvg = "pool_degreasing_electro_water"; break;
        case Operation::WaterPickling:
        case Operation::WaterBluePass:
        case Operation::WaterZinc:
        case Operation::Water: opSvg = "pool_water"; break;

        default:
            opSvg = "pool"; break;
        break;

    }

    return  QString(":/res/%1.svg").arg(opSvg);
}

Pool::Pool(uchar index, Operation op, QPointF pos, QGraphicsScene* scene, float offV ) :
	ControlElement(scene, ControlElement::Type::Pool, index)
{
    bool isGear;
    QString poolSvgName = svgName(op, &isGear);

	if( isGear )
	{
		mGear = new Svg(":/res/gear.svg", scene);
		addSvg(mGear);
	}

    mPool = new Svg(poolSvgName, scene, 2);
	mLock = new Svg(":/res/lock.svg", scene, 3);
	mLock->show(false);

	// add Svgs to ControlElement's list
	addSvg(mPool);


	// at last set type
	mText = scene->addSimpleText("");
	setOperation(op);

	// create clock for measuring downtime
	QRectF r = rect();
	mClock = new Clock(scene, QPointF(pos.x() - r.width()/2, pos.y() - r.height()), r.width() );

    // todo: show animation
    mAnimDropPick = new DirAnim(scene, false, 5, 250, 250);
    mAnimDropPick->setDir(0);
    mAnimDropPick->setZValue(200);
    //mAnimDropPick->scale(0.2);

    mPos.setY( pos.y() );
    setDistance( pos.x() );
    setOffsetV(offV );
}

Pool::~Pool()
{
	delete mPool;
	if( mGear)
		delete mGear;
}

// drop package in this pool
// secInitial is used in configuration mode only, not in real production
void Pool::dropPackage(Package* package, int secInitial)
{
	Q_ASSERT(package);
	mPackage = package;
	if( mGear )
		mPackage->setRotation(mRPM);
    mPackage->setPos(center(true));

	// set current pool index for using it in Manager
	mPackage->setPool(index());

	// if there is Recipe object in the package
	// must be required seconds downtime
	uint secRequired = 0;
	if( mPackage->recipe() && mPackage->recipe()->current() )
	{
		// proceed to the next step in manifacturing when package is droped
		secRequired = mPackage->recipe()->current()->seconds();
	}

    // for different then Loading operation pool clock will be used
	if( Operation::Loading < mOperation )
		mClock->start(secRequired, secInitial);
	else
    {
		// make mIsStepReady true for the Loading pool to trigger
		// manager to pick this package ;)
		mIsStepReady = true;
    }

    mAnimDropPick->setDir(0);
}

Package* Pool::pickPackage()
{
    mAnimDropPick->setDir(0);

    if( !mPackage)
        return nullptr;
	Package* p = mPackage;
	mPackage->setRotation(0);
	mPackage = nullptr;
	mClock->stop();
	mIsStepReady = false;
    mAnimDropPick->setDir(0);
	return p;
}

void Pool::setRotation(int rpm)
{
	if( !mGear )
		return;

	mRPM = rpm;

	if( rpm )
		mGear->startRotation(rpm);
	else
		mGear->stopRotation();
}

QPointF Pool::center(bool isOffsetV)
{
    return QPointF( mPos.x(), mPos.y() - mPool->rect().center().y() + (isOffsetV ? offsetV() : 0.0f) );
}

QRectF Pool::rect()
{
	QRectF r = mPool->rect();
	r.moveTo(mPos - QPointF(r.width()*0.5f, r.height()) );
	return r;
}

void Pool::setOperation(Pool::Operation op)
{
	mOperation = op;
    QString note = QString("%1 %2").arg(index()).arg(operationString(op));
	mText->setText(note);


	QFont f = mText->font();
    f.setPixelSize(POOL_TEXT_SIZE);
	mText->setFont(f);
}

// set distance from inital point in the map
void Pool::setDistance(float distance)
{
	mPos.setX(distance);
    updateVisuals();
}

void Pool::setOffsetV(float v)
{
    mOffsetV = v;
    updateVisuals();
}

void Pool::update()
{
	if( mPackage  && mClock )
	{
		mClock->update();
		if( mPackage->recipe() && !mIsStepReady && mPackage->recipe()->current() )
			mIsStepReady = mPackage->recipe()->current()->setElapsed(mClock->elapsed());
	}

    mAnimDropPick->update();
}


bool Pool::lock(Crane* byCrane)
{
	if( isLocked() && !isLockedByCrane(byCrane) )
		return false;
	mCraneLock = byCrane;
	mLock->show(true);
	return true;
}

bool Pool::isLockedByCrane(Crane* byCrane)
{
	return mCraneLock == byCrane;
}

bool Pool::unlock(Crane* byCrane)
{
	if( !isLocked() || !isLockedByCrane(byCrane) )
		return false;
	mCraneLock = nullptr;
	mLock->show(false);
    return true;
}

void Pool::showDropAnim()
{
    mAnimDropPick->setDir(1);
}

void Pool::showPickAnim()
{
    mAnimDropPick->setDir(-1);
}

void Pool::hideAnim()
{
    mAnimDropPick->setDir(0);
}



void Pool::updateVisuals()
{
    QRectF r = mPool->rect();
    QPointF posPool = QPointF(mPos.x() - r.width() * 0.5f,  mPos.y() - r.height() + mOffsetV);
    mPool->setPos( posPool );
    mLock->setPos( posPool );
    if( mGear )
    {
        mGear->setPos( QPointF(mPos.x(), mPos.y() - r.height() * 0.5f + mOffsetV) );
        mGear->rotate(0);
    }

    // udpate animation
    // mAnimDropPick->setPos(center().x(), mPos.y() - r.height() - mAnimDropPick->height());
    mAnimDropPick->setPos(center().x(), mPos.y() - r.height() - mAnimDropPick->height() + mOffsetV);

    r.moveTo(posPool);
    updateSelectionRect(r);
    // update text
    QFont f = mText->font();
    QFontMetrics fm(f);
    r = mPool->rect();
    float xpos = r.left() + (r.width() - fm.width(mText->text())) * 0.5f;
    float ypos = r.bottom() + 5;
    mText->setPos( mPool->pos().x() + xpos, mPool->pos().y() + ypos );
}



void Pool::save(QByteArray &ba)
{
    mClock->save(ba);
    PackageHolder::save(ba);
}

Recipe *Pool::load(QByteArray &ba, int &pos)
{
    mClock->load(ba, pos);
    return PackageHolder::load(ba, pos);
}
