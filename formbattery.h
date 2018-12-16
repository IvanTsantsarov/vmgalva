#ifndef FORMBATTERY_H
#define FORMBATTERY_H

#include <QWidget>
#include <QTimer>

namespace Ui {
class FormBattery;
}

#define FB_BARS 4

class FormBattery : public QWidget
{
    Q_OBJECT

    Ui::FormBattery *ui;

    float mCharge = 0.0f;// 0..1
    bool mIsCharging = false;

    int mBarsCount = FB_BARS;
    int mBarsAvailable = 0;

    QTimer mTimerUpdate;
    bool mIsBlink = false;

    void paintEvent(QPaintEvent *);

    QFont mFont;
public:
    explicit FormBattery(QWidget *parent = nullptr);
    ~FormBattery();

    void setFont(const QFont& f);
    void setBarsCount(int barsCount);
    int barsCount(){ return mBarsCount; }

    void setCharge(float value);// 0..1
    void setCharging(bool is);

private slots:
    void update();

};

#endif // FORMBATTERY_H
