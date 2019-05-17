#ifndef DIALOGMAGNIFIER_H
#define DIALOGMAGNIFIER_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class DialogMagnifier;
}

class DialogMagnifier : public QDialog
{
    Q_OBJECT

    float mMagnify = 2.0;
    QPoint mDragPos;
    QDialog mField;
    QSize mFieldSize;

    QTimer mTimerMangifier;

    void updateMagnify();

public:
    explicit DialogMagnifier(QWidget *parent = nullptr);
    ~DialogMagnifier();
    void setVisible(bool is);

private slots:
    void onMagnify();
    void on_btn_pressed();

private:
    Ui::DialogMagnifier *ui;

    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
};

#endif // DIALOGMAGNIFIER_H
