#include <QGraphicsScene>
#include <QGraphicsSvgItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsProxyWidget>
#include <QFontMetrics>

#include "logger.h"
#include "pool.h"
#include "recipe.h"
#include "clock.h"
#include "package.h"
#include "diranim.h"
#include "macros.h"

#include "svg.h"

#define POOL_TEXT_SIZE 160

Pool::OperationDesc Pool::mOperations[static_cast<int>(Pool::Operation::Last)];

void Pool::initOperations()
{
    mOperations[0] = OperationDesc( tr("Empty"), 0);

    mOperations[1] = OperationDesc( tr("Load"), 2);

    mOperations[2] = OperationDesc( tr("Water"), 0 );

    mOperations[3] = OperationDesc( tr("Degr"), 1 );
    mOperations[4] = OperationDesc( tr("Water D"), 0 );

    mOperations[5] = OperationDesc( tr("El Deg"), 1 );
    mOperations[6] = OperationDesc( tr("Water ED"), 0 );

    mOperations[7] = OperationDesc( tr("Pickl"), 1 );
    mOperations[8] = OperationDesc( tr("Water P"), 0 );

    mOperations[9] = OperationDesc( tr("Yellow"), 5 );
    mOperations[10] = OperationDesc( tr("Water Y"), 4 );

    mOperations[11] = OperationDesc( tr("Blue"), 5 );
    mOperations[12] = OperationDesc( tr("Water B"), 4 );

    mOperations[13] = OperationDesc( tr("Zn"), 6 );
    mOperations[14] = OperationDesc( tr("Water Zn"), 3 );
}

Pool::OperationDesc &Pool::opDesc(Pool::Operation op)
{
    uint index = static_cast<uint>(op);
    Q_ASSERT(index < static_cast<uint>(Operation::Last) );
    return mOperations[static_cast<int>(op)];
}

void Pool::setOperationPriv(Pool::Operation op, int priv)
{
    opDesc(op).setPriv(priv);
}


QString Pool::svgName(Pool::Operation op, bool* isGear)
{
    if(isGear) *isGear = false;/// TODO: here this should be depending on something

    QString opSvg;
    // decide witch svg file to open from the resource file for specified operation
    switch(op)
    {
        case Operation::None: opSvg = "pool_none"; if(isGear) *isGear = false; break;
        case Operation::Loading: opSvg = "pool_loading";  if(isGear) *isGear = false; break;
        case Operation::Degreasing: opSvg = "pool_degreasing"; break;
        case Operation::DegreasingEl: opSvg = "pool_degreasing_electro"; break;
        case Operation::Pickling: opSvg = "pool_pickling"; break;
        case Operation::YellowPass: opSvg = "pool_yellow"; break;
        case Operation::BluePass: opSvg = "pool_blue"; break;
        case Operation::Zinc: opSvg = "pool_zinc"; break;

        case Operation::DegreasingElWater: opSvg = "pool_degreasing_electro_water"; break;
        case Operation::DegreasingWater:
        case Operation::PicklingWater:
        case Operation::BluePassWater:
        case Operation::YellowPassWater:
        case Operation::ZincWater:
        case Operation::Water: opSvg = "pool_water";
        break;

        default:
            opSvg = "pool";
        break;

    }

    return  QString(":/res/%1.svg").arg(opSvg);
}

Pool::Pool(uchar index, Operation op, QPointF pos, QGraphicsScene* scene, float offV ) :
    ControlElement(scene, ControlElement::Type::Pool, index), mScene(scene)
{
    Q_ASSERT(mScene);

	mLock = new Svg(":/res/lock.svg", scene, 3);
	mLock->show(false);

    mBlock = new Svg(":/res/pool_block.svg", scene, 4);
    mBlock->show(false);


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
    removeSvg( mPool );

    if( mGear) {
        removeSvg( mGear );
		delete mGear;
    }
}

// drop package in this pool
// secInitial is used in configuration mode only, not in real production
void Pool::dropPackage(Package* package, int secInitial, bool isShowClock )
{
	Q_ASSERT(package);
	mPackage = package;
	if( mGear )
		mPackage->setRotation(mRPM);
    mPackage->setPos(center(true));

	// set current pool index for using it in Manager
	mPackage->setPool(index());

    // remove package from crane
    mPackage->removeCrane();

	// if there is Recipe object in the package
	// must be required seconds downtime
    int secRequired = 0;
    int secMax = 0;
	if( mPackage->recipe() && mPackage->recipe()->current() )
	{
		// proceed to the next step in manifacturing when package is droped
		secRequired = mPackage->recipe()->current()->seconds();
        secMax = mPackage->recipe()->current()->secondsMax();
	}

    // for different then Loading operation pool clock will be used
    if( Operation::Loading < mOperation ) {
        mClock->start(isShowClock, secRequired, secInitial, secMax);
    } else {
        // to force manager to pick the package
        mIsStepReady = true;
    }

    mAnimDropPick->setDir(0);

    // notify log
    gLog.onAddToPool(index());
}

Package* Pool::pickPackage(uint8_t ci)
{
    mAnimDropPick->setDir(0);

    if( !mPackage)
        return nullptr;

    if( mPackage->recipe() ) {
        mPackage->recipe()->update(index());
        if( mPackage->recipe()->current() ) {
            mPackage->recipe()->current()->setElapsed(mClock->elapsed());
        }
    }

    mPackage->removePool();
	mPackage->setRotation(0);
	mClock->stop();
    mAnimDropPick->setDir(0);
    mIsStepReady = false;
    mPackage->setCrane(ci);

    Package* p = mPackage;
    mPackage = nullptr;

    // notify log
    gLog.onRemoveFromPool(index());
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
    bool isGear;
    QString poolSvgName = svgName(op, &isGear);

    if( isGear )
    {
        if( mGear ) {
            removeSvg(mGear);
            delete mGear;
        }

        mGear = new Svg(":/res/gear.svg", mScene);
        addSvg(mGear);
    }

    if( mPool ) {
        removeSvg(mPool);
        delete mPool;
    }

    mPool = new Svg(poolSvgName, mScene, 2);

    // add Svgs to ControlElement's list
    addSvg(mPool);

	mOperation = op;
    QString note = QString("%1 %2").arg(index()).arg(opName(op));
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
    if( mPackage && mClock ) {
		mClock->update();


        if( mPackage->recipe() ) {

            if( mPackage->recipe()->current() ) {
                mIsStepReady = mPackage->recipe()->current()->setElapsed(mClock->elapsed());
            }
        }
	}

    mAnimDropPick->update();
}


bool Pool::lock(Crane* byCrane)
{
	if( isLocked() && !isLockedByCrane(byCrane) )
		return false;
	mCraneLock = byCrane;
	mLock->show(true);
    gLog.onLockPool(index(), true);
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
    gLog.onLockPool(index(), false);
    return true;
}

void Pool::block(bool is)
{
    if( mBlock ) {
        mBlock->show(is);
    }

    mIsBlocked = is;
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
    mBlock->setPos( posPool );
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
    BYTE_ARRAY_APPEND(ba, mIsBlocked);

    mClock->save(ba);
    PackageHolder::save(ba);
}

Recipe *Pool::load(QByteArray &ba, int &pos)
{
    bool is;
    BYTE_ARRAY_READ(ba, is, pos);
    block(is);

    mClock->load(ba, pos);
    return PackageHolder::load(ba, pos);
}

bool Pool::hasRecipe()
{
    if( nullptr == mPackage ) {
        return false;
    }
    return mPackage->recipe() && mPackage->recipe()->isValid();
}

bool Pool::continueRecipe(Recipe* r)
{
    if( !setRecipe(r)) {
        return false;
    }

    if( r->current() ) {
        mClock->setRequired(r->current()->seconds());
        mClock->setMax(r->current()->secondsMax());
    } else {
        mClock->setRequired(0);
        mClock->setMax(0);
    }
    return true;
}

bool Pool::setRecipe(Recipe *r)
{
    if( !mPackage || !r || !r->isValid() ) {
        mClock->setRequired(0);
        mClock->setMax(0);
    }

    if( mPackage ) {
        mPackage->setRecipe(r);
    }
    return true;
}

void Pool::retranslate()
{
    mText->setText( QString("%1 %2").arg(index()).arg(operationName()) );
}
