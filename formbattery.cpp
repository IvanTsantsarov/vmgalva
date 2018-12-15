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
    if( qFloatDistance(value, mCharge) < (1 << 7) )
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

void FormBattery::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.begin(this);
    // implement this
    painter.drawRoundRect(rect());
    painter.end();
}
