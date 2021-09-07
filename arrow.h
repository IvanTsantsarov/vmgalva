#ifndef ARROW_H
#define ARROW_H

#include <QPointF>
#include <QPen>

class QGraphicsLineItem;
class QGraphicsSimpleTextItem;
class QGraphicsScene;
class Label;


class Arrow
{
	bool mIsH;
	int mAllign;
	QGraphicsLineItem* mLine = nullptr;
	Label* mText = nullptr;

public:
	Arrow(QGraphicsScene* scene, bool isHorizontal, const QPen& pen , int allign);
    ~Arrow();
    void update(const QPointF& p1, float len , QString str = QString() );
};

#endif // ARROW_H
