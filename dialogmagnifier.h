#ifndef DIALOGMAGNIFIER_H
#define DIALOGMAGNIFIER_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class DialogMagnifier;
}

class DialogMagnifier;

class DialogMagnifierLens : public QDialog
{
    Q_OBJECT

    QPoint mDragPos;
    QTimer mTimerMangifier;
    DialogMagnifier* mMonitor = nullptr;

public:
    DialogMagnifierLens(DialogMagnifier* monitor);
    void setVisible(bool is);
    void returnBackground();
private:
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
private slots:
    void onMagnify();
};

class DialogMagnifier : public QDialog
{
    Q_OBJECT

    float mMagnify = 1.0f;
    QPoint mDragPos;
    DialogMagnifierLens mField;

public:
    explicit DialogMagnifier(QWidget *parent = nullptr);
    ~DialogMagnifier();
    void setVisible(bool is);

    void updateMagnify();

private slots:
    void on_btn_pressed();

    void on_slider_valueChanged(int value);

private:
    Ui::DialogMagnifier *ui;

    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    bool event(QEvent* e);
};

#endif // DIALOGMAGNIFIER_H
