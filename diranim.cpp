#include <QGraphicsScene>
#include "diranim.h"
#include "mainwindow.h"
#include "svg.h"


DirAnim::DirAnim(QGraphicsScene* scene, bool isHoriz, int arrowsCount, int blinkInterval, int blinkPause) :
    mArrows(arrowsCount),
    mBlinkInterval(blinkInterval),
    mBlinkPause(blinkPause),
    mIsHorizontal(isHoriz)
{
    Q_ASSERT(arrowsCount);

    for( int i = 0; i < arrowsCount; i ++)
        mArrows[i] = new Svg(isHoriz ? ":/res/arrow_left.svg" : ":/res/arrow_up.svg", scene);

    mWidth = mArrows[0]->rect().width();
    mHeight = mArrows[0]->rect().height();
    mBlinkDistance = blinkInterval / arrowsCount;

    hide();
}

void DirAnim::show()
{
    foreach( Svg* svg, mArrows)
        svg->show();

    if( !mIsInvertedSeq )
    {
        mArrows[0]->startBlink(mBlinkInterval, mBlinkPause);
        mIndex = 1;
    }else
    {
        mArrows[mArrows.count()-1]->startBlink(mBlinkInterval, mBlinkPause);
        mIndex = mArrows.count()-2;
    }

    mTime = gMainWindow->msec() + mBlinkDistance;
}

void DirAnim::hide()
{
    mTime = 0;
    mIndex = 0;

    foreach( Svg* svg, mArrows)
        svg->hide();
}

void DirAnim::setPos(float x, float y)
{
    for( int i = 0; i < mArrows.count(); i ++)
        mArrows[i]->setPos( mIsHorizontal ? QPointF(x + i*mWidth, y) : QPointF( x, y + i*mHeight) );
}

void DirAnim::setDir(int dir)
{
    mDir = dir;
    if( !dir )
    {
        hide();
        return;
    }

    mAngle = mDir < 0 ? 0 : 180;
    mIsInvertedSeq = mDir < 0;

    for( int i = 0; i < mArrows.count(); i ++)
        mArrows[i]->rotate(mAngle);

    show();
}

void DirAnim::update()
{
    if( !gMainWindow->isLoaded())
        return;

    if( mDir && mTime && gMainWindow->msec() > mTime )
    {
        mTime = gMainWindow->msec() + mBlinkDistance;

        mArrows[mIndex]->startBlink(mBlinkInterval, mBlinkPause);

        mIndex += mIsInvertedSeq ? -1 : 1;
        if( (!mIsInvertedSeq && mIndex >= mArrows.count()) ||
            (mIsInvertedSeq && mIndex < 0) )
        {
            mTime = 0;
        }
    }
}

int DirAnim::width()
{
    return mIsHorizontal ? mWidth * mArrows.count() : mWidth;
}

int DirAnim::height()
{
    return mIsHorizontal ? mHeight : mHeight * mArrows.count();
}

void DirAnim::scale(float s)
{
    for( int i = 0; i < mArrows.count(); i ++)
        mArrows[i]->scale(s);
}

void DirAnim::setZValue(uint z)
{
    for( int i = 0; i < mArrows.count(); i ++)
        mArrows[i]->setZValue(z);
}
