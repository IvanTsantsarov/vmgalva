#include <QGraphicsItem>
#include <QGraphicsOpacityEffect>
#include "graphicsobjectblinker.h"
#include "mainwindow.h"

GraphicsObjectBlinker::GraphicsObjectBlinker(QGraphicsItem *graphItem) :
    mItem( graphItem )
{

}

void GraphicsObjectBlinker::startBlink(int interval, int pause, float phase)
{
    if( mTime > 0 ) {
        return;
    }

    mInterval = interval;
    mPause = pause;
    mWholeTime = interval + pause;
    mTime = gMainWindow->msecReal() - phase * mInterval;
}

void GraphicsObjectBlinker::stopBlink(bool isHide)
{
    if( mTime <= 0 ) {
        return;
    }

    mTime = 0;
    if( mItem ) {
        mItem->setOpacity(isHide ? 0 : 1.0);
    }
}

void GraphicsObjectBlinker::updateBlink()
{
    if( mTime <= 0 ) {
        return;
    }

    int delta = gMainWindow->msecReal() - mTime;
    int intervals = delta / mWholeTime;
    int tm = delta - intervals * mWholeTime;
    if( tm > mInterval )
        return;

    float halfInterval = float(mInterval) * 0.5f;
    float opacity;
    if( tm < halfInterval )
        opacity = (float)tm / (float)halfInterval;
    else
        opacity = 1.0f - (float)(tm - halfInterval) / (float)halfInterval;

    if( mItem ) {
        mItem->setOpacity(opacity);
    }
}
