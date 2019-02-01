#ifndef DIALOGLOCK_H
#define DIALOGLOCK_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class DialogLock;
}

class DialogLock : public QDialog
{
    Q_OBJECT

    QTimer mTimerLock;
    quint32 mInterval = 0;
public:
    explicit DialogLock(QWidget *parent, quint32 interval);
    ~DialogLock();

    void setInterval(quint32 interval);
    void reset();
    void stop();

private slots:
    void onLock();
    void on_btnLock_clicked();

private:
    Ui::DialogLock *ui;
};

#endif // DIALOGLOCK_H
