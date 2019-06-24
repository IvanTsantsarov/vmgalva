#ifndef LABEL_H
#define LABEL_H

#include <QPointF>
#include <QPen>
#include <QFont>
#include <QSizeF>

#include "graphicsobjectblinker.h"

class Svg;
class QGraphicsScene;
class QGraphicsSimpleTextItem;
class QGraphicsPathItem;
class QGraphicsView;

class Label : public GraphicsObjectBlinker
{
	QGraphicsScene* mScene = nullptr;
	QGraphicsPathItem* mPath = nullptr;
	QGraphicsSimpleTextItem* mText = nullptr;
	Svg* mIcon = nullptr;

	QPen mPenText, mPenBack;
	QBrush mBrushText, mBrushBack;
	QSizeF mTextSize;

	QPointF mPos;
	QPoint mScreenPos;
	QRectF mRect;

	bool mIsShadow = false;

	void update();

	bool mIsVisible = true;

	QGraphicsView* view();

	int mMaxWidth = 0;


public:
	Label(QGraphicsScene* scene, const QFont& font);
	~Label();
	void setPos(QPointF p);
	void setScreenPos(QPoint p);
	void setPenText(const QPen& pen);
    void setPenBack(const QPen& pen);
	void setBrushText(const QBrush& brush);
    void setBrushBack(const QBrush& brush);
	void enableShadow(bool is);
	void setShadowOffset(float offset);
	void show(bool is = true);
	void hide(bool is = true){ show(!is); }
	bool isVisible(){ return mIsVisible; }
	void setOpacity(float v = 1.0f); // 0..1
	void setIcon(const QString& svgPath);
	void removeIcon();
	void setMaxWidth(int maxWidth){ mMaxWidth = maxWidth; }
    QFont font();

	void setText(const QString& str);
	QRectF rect(){ return mRect; }
	QRect screenRect();

	void updateScreenPos();
    QString text();
    int textWidth();
    int textHeight();
};

#endif // LABEL_H
