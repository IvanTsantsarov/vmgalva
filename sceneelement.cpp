#include "sceneelement.h"
#include <QScopedPointer>
#include <QSvgRenderer>
#include <QGraphicsScene>
#include <QGraphicsSvgItem>


SceneElement::SceneElement(QString fileName, QGraphicsScene* scene)
{
	Q_ASSERT(scene);
	QScopedPointer<QGraphicsSvgItem> svgItem(new QGraphicsSvgItem(fileName));
	Q_ASSERT(svgItem->renderer()->isValid());
	mSvgItem = svgItem.take();
	scene->addItem(mSvgItem);
}

QPointF SceneElement::center()
{
	QRectF r = mSvgItem->boundingRect();
	return r.center();
}
