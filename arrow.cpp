#include <QGraphicsLineItem>
#include <QFontMetricsF>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsScene>

#include "arrow.h"
#include "label.h"

Arrow::Arrow(QGraphicsScene* scene, bool isHorizontal, const QPen& pen, int allign)

{
	mIsH = isHorizontal;
    mLine = scene->addLine(0, 0, 0, 0, pen);
    mText = new Label(scene, scene->font());
	mText->setPenBack(pen);
	mText->setBrushText(pen.color());
	mText->setPenText(Qt::NoPen);
    mAllign = allign;
}

Arrow::~Arrow()
{
    delete mLine;
    delete mText;
}

void Arrow::update(const QPointF& p1, float len, QString str)
{
	QPointF p2 = mIsH ? QPointF(p1.x() + len, p1.y()) : QPointF(p1.x(), p1.y() + len);

	QLineF l(p1, p2) ;
	mLine->setLine(l);


    if( str.isEmpty() )
        str = QString("%1").arg((int)l.length());

    QPointF pt;

    mText->setText( str );
    float strW = mText->rect().width();
	float strH = mText->rect().height();
    float chW = strH;

	if( mIsH )
	{
		float strH_2 = strH*0.5f;

		if( mAllign == 0)
			pt = QPointF(p1.x() + (len - strW)*0.5f, p1.y() - strH_2 );
		else
		if( mAllign < 0)
			pt = QPointF(p1.x() + chW, p1.y() - strH_2);
		else
			pt = QPointF(p1.x() + len - strW - chW, p1.y() - strH_2);
	}else
	{
		float strW_2 = strW * 0.5f;

		if( mAllign == 0)
			pt = QPointF(p1.x() - strW_2, p1.y() + (len - strH)*0.5f );
		else
		if( mAllign < 0)
			pt = QPointF(p1.x() - strW_2, p1.y());
		else
			pt = QPointF(p1.x() - strW_2, p1.y() + len);
	}


    mText->setPos(pt);
}
