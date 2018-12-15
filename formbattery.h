#ifndef FORMBATTERY_H
#define FORMBATTERY_H

#include <QWidget>

namespace Ui {
class FormBattery;
}

class FormBattery : public QWidget
{
    Q_OBJECT

    float mCharge;// in percents
    bool mIsCharging = false;

public:
    explicit FormBattery(QWidget *parent = nullptr);
    ~FormBattery();

    void setCharge(float value);
    void setCharging(bool is);

private:
    void paintEvent(QPaintEvent *event);

private:
    Ui::FormBattery *ui;
};

#endif // FORMBATTERY_H
