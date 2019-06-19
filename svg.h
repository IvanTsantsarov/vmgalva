#ifndef ElementScene_H
#define ElementScene_H

#include <QString>
#include <QPointF>
#include <QRect>

class QGraphicsSvgItem;
class QGraphicsScene;

class Svg
{
	QGraphicsSvgItem* mSvgItem = nullptr;

	int mRotationTime = 0;
	float mRotationSpeed = 0.0f;

    int mBlinkTime = 0;
    int mBlinkInterval = 0;
    int mBlinkPause = 0;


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
    void startBlink(int interval = 400, int pause = 400);
    void stopBlink(bool isHide = true);
    inline bool isBlinking(){ return mBlinkTime > 0; }

    void update();
	QRectF rect();
	QPointF pos();
	bool isInside(QPointF pt);
	void setOpacity(float o); // 0..1
	void setZValue(int z);
	void show(bool is);
    bool isVisible();
};


#endif // ElementScene_H
