#include <QGraphicsScene>
#include <QGraphicsSvgItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsRectItem>
#include <QGraphicsProxyWidget>

#include "pool.h"
#include "elementscene.h"
#include "formpool.h"

#define PRODUCTION_POOL_SELECTION_WIDTH 5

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

Pool::Pool(int index, Type type, QPointF pos, QGraphicsScene* scene)
{
	setType(type);


	mGear = new ElementScene(":/res/gear.svg", scene);
	mPool = new ElementScene(":/res/pool.svg", scene);

	pos += QPointF(-mPool->rect().width() * 0.5f,  -mPool->rect().height());
	mDistance = pos.x();

	mGear->setPos(pos);
	mPool->setPos(pos);

	QGraphicsSimpleTextItem* text = scene->addSimpleText( QString("%1 %2").arg(index+1).arg(typeString(type)) );
	text->setPos( pos + QPointF(mPool->rect().left(), mPool->rect().bottom()) );

	QFont f = text->font();
	f.setPixelSize(mPool->rect().height() / 6);
	text->setFont(f);

	mSelection = scene->addRect( mPool->rect(), QPen(Qt::transparent, 5) );
	mSelection->setPos(pos);

	// mForm = scene->addWidget(new FormPool());
	// mForm->setPos(mSelection->rect().bottomLeft());
	// mForm->show();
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

void Pool::markSelected()
{
	mSelection->setPen(QPen( Qt::green, PRODUCTION_POOL_SELECTION_WIDTH));
}

void Pool::markError()
{
	mSelection->setPen(QPen( Qt::red, PRODUCTION_POOL_SELECTION_WIDTH));
}

void Pool::unmark()
{
	mSelection->setPen(QPen( Qt::transparent, PRODUCTION_POOL_SELECTION_WIDTH));
}

bool Pool::isInside(QPointF pt)
{
	return mPool->isInside(pt) && mGear->isInside(pt);
}

