#ifndef GUIARROW_H
#define GUIARROW_H

#include <QDialog>

class QHideEvent;

namespace Ui {
class GuiArrow;
}

class GuiArrow : public QDialog
{
    Q_OBJECT
    QSize mSize;
    QWidget* mWidget = nullptr;

    void show();
public:
    explicit GuiArrow();
    ~GuiArrow();

    void put(QWidget *widget, int msec = 5000);

private:
    Ui::GuiArrow *ui;

    void hideEvent(QHideEvent *event);
    void mousePressEvent(QMouseEvent *event);
private slots:
    void onTimer();
};

#endif // GUIARROW_H
