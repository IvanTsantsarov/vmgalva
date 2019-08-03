#include <QGraphicsItem>
#include <QGraphicsOpacityEffect>
#include "graphicsobjectblinker.h"
#include "mainwindow.h"

GraphicsObjectBlinker::GraphicsObjectBlinker(QGraphicsItem *graphItem) :
    mItem( graphItem )
{

}

void GraphicsObjectBlinker::startBlink(int interval, int pause)
{
    if( mTime > 0 ) {
        return;
    }

    mInterval = interval;
    mPause = pause;
    mTime = gMainWindow->msecReal();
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

    int delta = (int)gMainWindow->msecReal() - mTime;
    int intervals = delta / (mInterval + mPause);
    int tm = delta - intervals * (mInterval + mPause);
    if( tm > mInterval )
        return;

    int halfInterval = mInterval / 2;
    float opacity;
    if( tm < halfInterval )
        opacity = (float)tm / (float)halfInterval;
    else
        opacity = 1.0f - (float)(tm - halfInterval) / (float)halfInterval;

    if( mItem ) {
        mItem->setOpacity(opacity);
    }
}
