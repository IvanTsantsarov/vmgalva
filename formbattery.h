#ifndef FORMBATTERY_H
#define FORMBATTERY_H

#include <QWidget>

namespace Ui {
class FormBattery;
}

class FormBattery : public QWidget
{
    Q_OBJECT

    float mCharge;// 0..1
    bool mIsCharging = false;

public:
    explicit FormBattery(QWidget *parent = nullptr);
    ~FormBattery();

    void setCharge(float value);// 0..1
    void setCharging(bool is);

private:
    void paintEvent(QPaintEvent *event);

private:
    Ui::FormBattery *ui;
};

#endif // FORMBATTERY_H
