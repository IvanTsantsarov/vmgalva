#ifndef ARROW_H
#define ARROW_H

#include <QPointF>
#include <QPen>

class QGraphicsLineItem;
class QGraphicsSimpleTextItem;
class QGraphicsScene;


class Arrow
{
	bool mIsH;
	int mAllign;
	//QGraphicsPolygonItem* mArrow1 = nullptr;
	//QGraphicsPolygonItem* mArrow2 = nullptr;
	QGraphicsLineItem* mLine = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;

public:
	Arrow(QGraphicsScene* scene, bool isHorizontal, const QPen& pen , int allign);
	void update(const QPointF& p1, float len , QString str = QString() );
};

#endif // ARROW_H
