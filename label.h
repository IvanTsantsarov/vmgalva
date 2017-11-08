#ifndef LABEL_H
#define LABEL_H

#include <QPointF>
#include <QPen>
#include <QFont>
#include <QSizeF>

class QGraphicsScene;
class QGraphicsSimpleTextItem;
class QGraphicsPathItem;


class Label
{
	QGraphicsScene* mScene = nullptr;
	QGraphicsPathItem* mPath = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;
	QPen mPenText, mPenBack;
	QBrush mBrushText, mBrushBack;
	QSizeF mTextSize;
	QPointF mPos;
	QRectF mRect;


	void update();

public:
	Label(QGraphicsScene* scene, const QFont& font);
	~Label();
	void setPos(QPointF p);
	void setPenText(const QPen& pen);
	void setPenBack(const QPen& pen) { mPenBack = pen; }
	void setBrushText(const QBrush& brush);
	void setBrushBack(const QBrush& brush){ mBrushBack = brush; }

	void setText(const QString& str);
	QRectF rect(){ return mRect; }
};

#endif // LABEL_H
