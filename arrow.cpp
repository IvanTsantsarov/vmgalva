#include "arrow.h"

#include <QGraphicsLineItem>
#include <QFontMetricsF>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsScene>

Arrow::Arrow(QGraphicsScene* scene, bool isHorizontal, const QPen& pen, int allign)
{
	mIsH = isHorizontal;
	mLine = scene->addLine(0, 0, 0, 0, pen);
	mText = scene->addSimpleText("");
	mText->setPen(pen);
	mAllign = allign;
}

void Arrow::update(const QPointF& p1, float len, QString str)
{
	QPointF p2 = mIsH ? QPointF(p1.x() + len, p1.y()) : QPointF(p1.x(), p1.y() + len);

	QLineF l(p1, p2) ;
	mLine->setLine(l);


	if( str.isEmpty() )
		str = QString("%1").arg((int)l.length());

	QPointF pt;
	QFontMetricsF fm(mText->font());
	float strW = fm.width(str);
	float strH = fm.height();

	if( mIsH )
	{
		if( mAllign == 0)
			pt = QPointF(p1.x() + (len - strW)*0.5f, p1.y());
		else
		if( mAllign < 0)
			pt = QPointF(p1.x(), p1.y());
		else
			pt = QPointF(p1.x() + len - strW, p1.y());
	}else
	{
		if( mAllign == 0)
			pt = QPointF(p1.x(), p1.y() + (len - strH)*0.5f );
		else
		if( mAllign < 0)
			pt = QPointF(p1.x(), p1.y());
		else
			pt = QPointF(p1.x(), p1.y() + len);
	}

	mText->setPos(pt);

	mText->setText( str );
}
