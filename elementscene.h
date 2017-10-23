#ifndef ElementScene_H
#define ElementScene_H

#include <QString>
#include <QPointF>
#include <QRect>

class QGraphicsSvgItem;
class QGraphicsScene;

class ElementScene
{
	QGraphicsSvgItem* mSvgItem = nullptr;

	int mRotationTime = 0;
	float mRotationSpeed = 0.0f;

public:
	ElementScene(QString fileName, QGraphicsScene* scene);
	QGraphicsSvgItem* item(){ return mSvgItem; }
	operator QGraphicsSvgItem*() {return mSvgItem; }
	QPointF center();
	void setX(float distance);
	void setPos(QPointF pos);
	void rotate(float angle);

	void startRotation(int rpm);
	void stopRotation(bool isInit = true);
	void update();
	QRectF rect();
	QPointF pos();
	bool isInside(QPointF pt);
};


#endif // ElementScene_H
