#include <QScopedPointer>
#include <QSvgRenderer>
#include <QGraphicsScene>
#include <QGraphicsSvgItem>

#include "ElementScene.h"
#include "mainwindow.h"


ElementScene::ElementScene(QString fileName, QGraphicsScene* scene)
{
	Q_ASSERT(scene);
	QScopedPointer<QGraphicsSvgItem> svgItem(new QGraphicsSvgItem(fileName));
	Q_ASSERT(svgItem->renderer()->isValid());
	mSvgItem = svgItem.take();
	scene->addItem(mSvgItem);
	gMainWindow->registerElementScene(this);
}

QPointF ElementScene::center()
{
	QRectF r = mSvgItem->boundingRect();
	return r.center();
}

void ElementScene::setX(float distance)
{
	mSvgItem->setPos(QPointF(distance, mSvgItem->pos().y()) );
}

void ElementScene::setPos(QPointF pos)
{
	mSvgItem->setPos( pos );
}


void ElementScene::rotate(float angle)
{
	mSvgItem->setRotation(angle);
}

void ElementScene::startRotation(int rpm)
{
	mRotationTime = gMainWindow->elapsed();
	mRotationSpeed = (float)rpm / 60000.0f; // convert rpm in angles per millisecond
}

void ElementScene::stopRotation(bool isInit)
{
	mRotationTime = 0;
	if( isInit )
		rotate(0);
}

void ElementScene::update()
{
	if( mRotationTime > 0)
	{
		float angle = (gMainWindow->elapsed() - mRotationTime) * mRotationSpeed;
		rotate(angle);
	}
}
