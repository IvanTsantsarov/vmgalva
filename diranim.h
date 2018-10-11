#ifndef DIRANIM_H
#define DIRANIM_H

#include <QVector>
class QGraphicsScene;
class Svg;

class DirAnim
{
    QVector<Svg*> mArrows;
    int mBlinkInterval, mBlinkPause;
    bool mIsHorizontal;
    int mBlinkDistance;

    bool mIsInvertedSeq;
    int mDir = 0;
    float mAngle = 0;
    int mIndex = 0;
    uint mTime = 0;
    float mWidth = 0.0f;
    float mHeight = 0.0f;
public:
    DirAnim(QGraphicsScene* scene, bool isHoriz, int arrowsCount = 5, int blinkInterval = 400, int blinkPause = 2000);

    void show();
    void hide();
    void setPos(float x, float y);
    void setDir(int dir);
    int dir(){ return mDir; }
    int width();
    int height();
    void scale(float s);
    void setZValue(uint z);

    void update();

};



#endif // DIRANIM_H
