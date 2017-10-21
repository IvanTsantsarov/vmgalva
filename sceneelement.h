#ifndef SCENEELEMENT_H
#define SCENEELEMENT_H

#include <QString>
#include <QPointF>

class QGraphicsSvgItem;
class QGraphicsScene;

class SceneElement
{
	QGraphicsSvgItem* mSvgItem = nullptr;

public:
	SceneElement(QString fileName, QGraphicsScene* scene);
	QGraphicsSvgItem* item(){ return mSvgItem; }
	operator QGraphicsSvgItem*() {return mSvgItem; }
	QPointF center();
};

#endif // SCENEELEMENT_H
