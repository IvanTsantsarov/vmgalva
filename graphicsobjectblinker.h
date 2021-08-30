#ifndef GRAPHICSOBJECTBLINKER_H
#define GRAPHICSOBJECTBLINKER_H


class QGraphicsItem;

class GraphicsObjectBlinker
{
    QGraphicsItem* mItem = nullptr;
    int mTime = 0;
    int mInterval = 0;
    int mPause = 0;
    int mWholeTime;

public:
    GraphicsObjectBlinker() { }
    GraphicsObjectBlinker(QGraphicsItem* graphItem);

    void setBlinkObject(QGraphicsItem* graphItem){ mItem = graphItem; }
    void startBlink(int interval = 400, int pause = 400, float phase = 0.0f);
    void stopBlink(bool isHide = true);
    inline bool isBlinking(){ return mTime > 0; }
    void updateBlink();
};

#endif // GRAPHICSOBJECTBLINKER_H
