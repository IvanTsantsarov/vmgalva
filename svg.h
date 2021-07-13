#ifndef ElementScene_H
#define ElementScene_H

#include <QString>
#include <QPointF>
#include <QRect>
#include <QColor>

#include "graphicsobjectblinker.h"

class QGraphicsSvgItem;
class QGraphicsScene;


class Svg : public GraphicsObjectBlinker
{
	QGraphicsSvgItem* mSvgItem = nullptr;

	int mRotationTime = 0;
	float mRotationSpeed = 0.0f;

public:
	Svg(QString fileName, QGraphicsScene* scene, float z = 0);
	~Svg();
	QGraphicsSvgItem* item(){ return mSvgItem; }
	operator QGraphicsSvgItem*() {return mSvgItem; }
	QPointF center();
	void setX(float distance);
	void setPos(QPointF pos);
	void rotate(float angle);
    void scale(float s);

	void startRotation(int rpm);
	void stopRotation(bool isInit = true);

    void update();
	QRectF rect();
	QPointF pos();
	bool isInside(QPointF pt);
    void setOpacity(float o); // 0..1
	void setZValue(int z);
    void show(bool is = true);
    inline void hide(bool is = true) { show(!is); }
    bool isVisible();
    void setColor(const QColor& c);
};


#endif // ElementScene_H
