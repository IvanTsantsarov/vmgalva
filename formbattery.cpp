#include "formbattery.h"
#include "ui_formbattery.h"
#include <QPainter>

FormBattery::FormBattery(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormBattery)
{
    ui->setupUi(this);
}

FormBattery::~FormBattery()
{
    delete ui;
}

void FormBattery::setCharge(float value)
{
    if( qFloatDistance(value, mCharge) > 0.01f )
    {
        mCharge = value;
        repaint();
    }
}

void FormBattery::setCharging(bool is)
{
    if( mIsCharging != is)
    {
        mIsCharging = is;
        repaint();
    }
}


#define FB_BORDER 0.2f
#define FB_BORDER_BARS 0.1f

#define FB_LINE 0.03f
#define FB_BARS 5
#define FB_BAR_CHARGE (1.0f / (float)FB_BARS)
#define FB_PLUS 0.1f;

void FormBattery::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    QRect r = rect();
    float unit = r.width() < r.height() ?  r.width() : r.height();
    float border = unit * FB_BORDER;
    float borderBars = unit * FB_BORDER_BARS;
    int barsCount = mCharge / FB_BAR_CHARGE;

    QRect rectBat = r.marginsAdded(QMargins(-border, -border, -border, -border));

    float plusW = (float)rectBat.width() * FB_PLUS;
    float plusH = (float)rectBat.height() * FB_PLUS;
    float plusY = ((float)r.height() - plusH) * 0.5f;

    rectBat = r.marginsAdded(QMargins(0, 0, -plusW, 0));
    float plusX = r.right();

    float barX = rectBat.x() + borderBars;
    float barY = rectBat.y() + borderBars;
    float barH = rectBat.height() - 2.0f * borderBars;
    float barW = (rectBat.width() - (1.0f + (float)FB_BARS) * borderBars) / (float)FB_BARS;

    // implement this
    painter.setPen( QPen(QColor(0, 0, 0), FB_LINE * unit) );
    painter.drawRoundRect(rectBat);
    painter.drawRect(plusX, plusY, plusW, plusH);

    float step = barW + borderBars;
    float x = barX;
    for( int i = 0; i < barsCount; i ++, x += step )
    {
        painter.drawRect(QRect(x, barY, barW, barH));
    }

    painter.end();
}
