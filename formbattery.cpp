#include <QPainter>
#include <QRectF>
#include "ui_formbattery.h"

#include "formbattery.h"
#include "macros.h"



#define FB_BAT_HW 1.5
#define FB_BORDER 0.2
#define FB_BORDER_BARS 0.02

#define FB_LINE 0.04
#define FB_BAR_CHARGE (1.0 / QFCAST(FB_BARS))
#define FB_PLUS_H 0.5
#define FB_PLUS_W 0.1

#define FB_FONT 0.5

#define FB_CHARGE_W 0.7
#define FB_CHARGE_H 0.4

#define FB_CHARGE_TH 0.2

#define FB_BLINK_INTERVAL 300


FormBattery::FormBattery(Battery *b, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormBattery),
    mBattery(b)
{
    ui->setupUi(this);

    connect(&mTimerUpdate, SIGNAL(timeout()), this, SLOT(update()) );
    mTimerUpdate.start(FB_BLINK_INTERVAL);
}

FormBattery::~FormBattery()
{
    delete ui;
}

void FormBattery::setFont(const QFont &f)
{
    mFont = f;
}

void FormBattery::setBarsCount(int barsCount)
{
    mBarsCount = barsCount;
}

void FormBattery::update()
{
    bool isRepaint = false;
    float floatDist = qAbs<float>(mBattery->charge() - mCharge);
    if( floatDist > 0.01f )
    {
        mCharge = mBattery->charge();
        mBarsAvailable = qRound(QFCAST(mCharge) / FB_BAR_CHARGE);
        isRepaint = true;
    }

    if( mIsCharging != mBattery->isCharging())
    {
        mIsCharging = mBattery->isCharging();
        isRepaint = true;
    }

    if( mBarsAvailable || mIsCharging )
    {
        mIsBlink = false;
        if( isRepaint )
            repaint();
        return;
    }

    mIsBlink = !mIsBlink;
    repaint();
}

void FormBattery::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    if(mIsBlink)
    {
        painter.end();
        return;
    }

    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, false);


    QColor batCol( 0, 0, 0 );
    QColor chargeCol(0, 0, 0);

    QColor barsCol;
    barsCol.setHslF(QFCAST(mCharge) * 0.3, 0.5, 0.5);

    QRectF r = rect();
    qreal unit = parentWidget()->height();
    qreal border = unit * FB_BORDER;
    qreal borderBars = unit * FB_BORDER_BARS;


    qreal batH = unit - 2.0 * border;
    QRectF rectBat( border, border, batH * FB_BAT_HW, batH);

    qreal plusW = rectBat.width() * FB_PLUS_W;
    qreal plusH = rectBat.height() * FB_PLUS_H;
    qreal plusY = rectBat.top() + (rectBat.height() - plusH) * 0.5;
    // rectBat = rectBat.marginsAdded(QMarginsF(0, 0, -plusW, 0));
    rectBat.setWidth(rectBat.width() - plusW);
    qreal plusX = rectBat.right();


    qreal lineW = FB_LINE * unit;

    qreal barX = rectBat.x() + 2.0 * lineW;
    qreal barY = rectBat.y() + 2.0 * lineW;
    qreal barH = rectBat.height() - 4.0 * lineW;
    qreal barBorders = QFCAST(mBarsCount-1) * borderBars + lineW*4.0;
    qreal barW = (rectBat.width() -  barBorders) / QFCAST(mBarsCount);

    // implement this
    if( mBarsAvailable )
        painter.setPen( QPen(batCol, lineW) );
    else
        painter.setPen( QPen(barsCol, lineW) );

    painter.drawRoundedRect(rectBat, 4, 4);
    painter.setPen( Qt::NoPen );

    if( mBarsAvailable )
        painter.setBrush( batCol );
    else
        painter.setBrush( barsCol );

    QRectF rectPlus(plusX, plusY, plusW, plusH);
    painter.drawRect(rectPlus);

    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setBrush( barsCol );
    qreal step = qRound(barW + borderBars);
    qreal x = barX;
    for( int i = 0; i < mBarsAvailable; i ++, x += step )
        painter.drawRect(QRectF(x, barY, barW, barH));


    if( mIsCharging )
    {
        painter.setBrush(chargeCol);
        painter.setPen(chargeCol);
        painter.setRenderHint(QPainter::Antialiasing, true);

        qreal chW = rectBat.width() * FB_CHARGE_W * 0.5;
        qreal chH = rectBat.height() * FB_CHARGE_H * 0.5;

        qreal chCX = rectBat.center().x();
        qreal chCY = rectBat.center().y();

        qreal chLeft = chCX - chW;
        qreal chRight = chCX + chW;
        qreal chTop = chCY - chH;
        qreal chBottom = chCY + chH;

        qreal chTh2 = FB_CHARGE_TH * unit;
        qreal chTh = chTh2 * 0.5;

        QPointF pt[10];
        pt[0] = QPointF(chLeft, chCY + chTh);
        pt[1] = QPointF(chCX, chTop);
        pt[2] = QPointF(chCX + chTh, chTop);
        pt[3] = QPointF(chCX + chTh, chBottom - chTh);
        pt[4] = QPointF(chRight - chTh, chCY - chTh);
        pt[5] = QPointF(chRight - chTh, chCY);
        pt[6] = QPointF(chCX + chTh, chBottom);
        pt[7] = QPointF(chCX, chBottom);
        pt[8] = QPointF(chCX, chTop + chTh);
        pt[9] = pt[0];

        painter.drawPolygon(pt, 10);
    }

    if( !mBarsAvailable )
        painter.setPen(barsCol);
    else
        painter.setPen(batCol);

    QFont f = mFont;
    f.setPixelSize(qRound(unit*FB_FONT));
    QFontMetrics fm(f);
    painter.setFont(f);
    QString str = QString("%1").arg(qRound(QFCAST(mCharge) * 100.0));
    qreal fh = fm.height();
    qreal fx = rectPlus.right() + 2.0 * lineW;
    qreal fy = (r.height() - fh) * 0.5;
    painter.drawText(QPointF(fx, fy + fh), str);
    painter.end();


    setMinimumWidth(qRound(rectPlus.right() + fm.size(Qt::TextSingleLine, "XXX").width() + 4.0 * lineW));
}
