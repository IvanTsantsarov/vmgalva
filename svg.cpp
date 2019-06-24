#include <QScopedPointer>
#include <QSvgRenderer>
#include <QGraphicsScene>
#include <QGraphicsSvgItem>
#include <QGraphicsOpacityEffect>

#include "svg.h"
#include "mainwindow.h"


Svg::Svg(QString fileName, QGraphicsScene* scene, float z)
{
    Q_ASSERT(scene);
    QScopedPointer<QGraphicsSvgItem> svgItem(new QGraphicsSvgItem(fileName));
    Q_ASSERT(svgItem->renderer()->isValid());
    mSvgItem = svgItem.take();
    // mSvgItem->setScale(10.0);
    scene->addItem(mSvgItem);
    gMainWindow->registerElementScene(this);

	// mSvgItem->setGraphicsEffect()

    mSvgItem->setZValue(z);
}

Svg::~Svg()
{
    gMainWindow->unregisterElementScene(this);
    delete mSvgItem;
}

QPointF Svg::center()
{
    QRectF r = mSvgItem->boundingRect();
    return r.center();
}

void Svg::setX(float distance)
{
    mSvgItem->setPos(QPointF(distance, mSvgItem->pos().y()) );
}

void Svg::setPos(QPointF pos)
{
    mSvgItem->setPos( pos );
}



void Svg::rotate(float angle)
{
    //mSvgItem->resetTransform();

    QTransform t1, t2;
    t1 = t1.translate( -mSvgItem->boundingRect().width()/2, -mSvgItem->boundingRect().height()/2);
    t2 = t2.rotate(angle);
    mSvgItem->setTransform(t1*t2);
    // mSvgItem->setRotation(angle);
}

void Svg::scale(float s)
{
    mSvgItem->setScale(s);
}

void Svg::startRotation(int rpm)
{
	mRotationTime = 1;
    mRotationSpeed = (float)rpm * (360.0f / 60000.0f); // convert rpm in angles per millisecond
}

void Svg::stopRotation(bool isInit)
{
    mRotationTime = 0;
    if( isInit )
        rotate(0);
}

void Svg::startBlink(int interval, int pause)
{
    if( mBlinkTime ) {
        return;
    }

    QGraphicsOpacityEffect* effect = new QGraphicsOpacityEffect;
    mSvgItem->setGraphicsEffect(effect);

    mBlinkInterval = interval;
    mBlinkPause = pause;
    mBlinkTime = gMainWindow->msecReal();
}

void Svg::stopBlink(bool isHide )
{
    if( !mBlinkTime ) {
        return;
    }

    mBlinkTime = 0;
    mSvgItem->setOpacity(isHide ? 0 : 1.0);
}

void Svg::update()
{
    if( mRotationTime > 0)
    {
		float angle = (gMainWindow->msec() - mRotationTime) * mRotationSpeed;
        rotate(angle);
    }

    if( mBlinkTime > 0 )
    {
        int delta = (int)gMainWindow->msecReal() - mBlinkTime;
        int intervals = delta / (mBlinkInterval + mBlinkPause);
        int tm = delta - intervals * (mBlinkInterval + mBlinkPause);
        if( tm > mBlinkInterval )
            return;

        int halfInterval = mBlinkInterval / 2;
        float opacity;
        if( tm < halfInterval )
            opacity = (float)tm / (float)halfInterval;
        else
            opacity = 1.0f - (float)(tm - halfInterval) / (float)halfInterval;

        mSvgItem->setOpacity(opacity);
    }
}

QRectF Svg::rect()
{
    return mSvgItem->boundingRect();
}

QPointF Svg::pos()
{
    return mSvgItem->pos();
}

bool Svg::isInside(QPointF pt)
{
    QRectF r = mSvgItem->boundingRect();
    r.moveTo(mSvgItem->pos());
    bool is = r.contains(pt);
	return is;
}

void Svg::setOpacity(float o)
{
	QGraphicsOpacityEffect* effect = new QGraphicsOpacityEffect;
	mSvgItem->setGraphicsEffect(effect);
	effect->setOpacity(o);
}

void Svg::setZValue(int z)
{
	mSvgItem->setZValue(z);
}

void Svg::show(bool is)
{
    mSvgItem->setVisible(is);
}

bool Svg::isVisible()
{
    return mSvgItem->isVisible();
}

