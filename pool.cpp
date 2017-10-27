#include <QGraphicsScene>
#include <QGraphicsSvgItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsProxyWidget>
#include <QFontMetrics>

#include "pool.h"
#include "svg.h"


QString Pool::mSolutionNames[Pool::Type::Last] =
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

Pool::Pool(int index, Type type, QPointF pos, QGraphicsScene* scene) :
	ControlElement(scene)
{
	mIndex = index;

	mDistance = pos.x();

	mGear = new Svg(":/res/gear.svg", scene);
	mPool = new Svg(":/res/pool.svg", scene);

	QRectF r = mPool->rect();
	QPointF posPool = QPointF(pos.x() - r.width() * 0.5f,  pos.y() - r.height());
	mPool->setPos( posPool );
	mGear->setPos( QPointF(pos.x(), pos.y() - r.height() * 0.5f) );
	mGear->startRotation(8);

	// set rectangle from ControlElement
	r.moveTo(posPool);
	addSelectionRect(r);

	// add Svgs to ControlElement's list
	addSvg(mPool);
	addSvg(mGear);


	// at last set type
	mText = scene->addSimpleText("");
	setType(type);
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

void Pool::setType(Pool::Type type)
{
	mType = type;
	QString note = QString("%1 %2").arg(index() + 1).arg(typeString(type));
	mText->setText(note);

	QRectF r = mPool->rect();
	QFont f = mText->font();
	f.setPixelSize(r.height() / 8);
	mText->setFont(f);
	QFontMetrics fm(f);

	float xpos = r.left() + (r.width() - fm.width(note)) * 0.5f;
	float ypos = r.bottom() + fm.height();
	mText->setPos( mPool->pos().x() + xpos, mPool->pos().y() + ypos );
}
