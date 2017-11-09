#ifndef LABEL_H
#define LABEL_H

#include <QPointF>
#include <QPen>
#include <QFont>
#include <QSizeF>

class QGraphicsScene;
class QGraphicsSimpleTextItem;
class QGraphicsPathItem;
class QGraphicsPixmapItem;

class Label
{
	QGraphicsScene* mScene = nullptr;
	QGraphicsPathItem* mPath = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;
	QPen mPenText, mPenBack;
	QBrush mBrushText, mBrushBack;
	QSizeF mTextSize;
	QGraphicsPixmapItem* mShadow = nullptr;
	QPointF mPos;
	QPoint mScreenPos;
	QRectF mRect;


	void update();

	bool mIsShadow = false;
	float mShadowOffset = 3.0f;
	bool mIsVisible = true;

public:
	Label(QGraphicsScene* scene, const QFont& font);
	~Label();
	void setPos(QPointF p);
	void setScreenPos(QPoint p);
	void setPenText(const QPen& pen);
	void setPenBack(const QPen& pen) { mPenBack = pen; }
	void setBrushText(const QBrush& brush);
	void setBrushBack(const QBrush& brush){ mBrushBack = brush; }
	void enableShadow(bool is);
	void setShadowOffset(float offset){ mShadowOffset = offset; }
	void show(bool is = true);
	void hide(bool is = true){ show(!is); }
	bool isVisible(){ return mIsVisible; }

	void setText(const QString& str);
	QRectF rect(){ return mRect; }

	void updateScreenPos();
};

#endif // LABEL_H
