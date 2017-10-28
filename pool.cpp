#include <QGraphicsScene>
#include <QGraphicsSvgItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsProxyWidget>
#include <QFontMetrics>

#include "pool.h"
#include "svg.h"


QString Pool::mOperationNames[Pool::Operation::Last] =
{
	"Празен",
	"Зареждане",
	"Обезмасляване",
	"Електрическо обезмасляване"
	"Вода",
	"Байц",
	"Жълто пасивиране",
	"Синьо пасивиране",
	"Цинк"
};

Pool::Pool(int index, Operation op, QPointF pos, QGraphicsScene* scene) :
	ControlElement(scene, ControlElement::Pool)
{
	mGear = new Svg(":/res/gear.svg", scene);
	mPool = new Svg(":/res/pool.svg", scene);

	mIndex = index;
	mPos.setY( pos.y() );
	setDistance( pos.x() );

	// add Svgs to ControlElement's list
	addSvg(mPool);
	addSvg(mGear);

	// at last set type
	mText = scene->addSimpleText("");
	setOperation(op);
}

Pool::~Pool()
{
	delete mPool;
	delete mGear;
}

void Pool::setPackage(ProductionPackage* package)
{
	mPackage = package;
}

ProductionPackage* Pool::pickPackage()
{
	ProductionPackage* p = mPackage;
	mPackage = nullptr;
	return p;
}

bool Pool::hasPackage()
{
	return mPackage != nullptr;
}

void Pool::setRotation(int rpm)
{
	if( rpm )
		mGear->startRotation(rpm);
	else
		mGear->stopRotation();
}

QRectF Pool::rect()
{
	return mPool->rect();
}

void Pool::setOperation(Pool::Operation op)
{
	mOperation = op;
	QString note = QString("%1 %2").arg(index() + 1).arg(operationString(op));
	mText->setText(note);

	QRectF r = mPool->rect();
	QFont f = mText->font();
	f.setPixelSize(r.height() / 6);
	mText->setFont(f);
	QFontMetrics fm(f);

	float xpos = r.left() + (r.width() - fm.width(note)) * 0.5f;
	float ypos = r.bottom() + fm.height();
	mText->setPos( mPool->pos().x() + xpos, mPool->pos().y() + ypos );
}

void Pool::setDistance(float distance)
{
	mPos.setX(distance);
	QRectF r = mPool->rect();
	QPointF posPool = QPointF(mPos.x() - r.width() * 0.5f,  mPos.y() - r.height());
	mPool->setPos( posPool );
	mGear->setPos( QPointF(mPos.x(), mPos.y() - r.height() * 0.5f) );
	mGear->rotate(0);
	r.moveTo(posPool);

	if( !hasSelectionRect())
		addSelectionRect(r);
	else
		updateSelectionRect(r);
}
