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
    bool mIsPermitted = true;
    bool mIsEnabled = false;

    bool mIsSimpleLock = false;


public:
    explicit DialogLock(QWidget *parent);
    ~DialogLock();

    void setInterval(quint32 interval);
    void reset();
    void start(bool is);
    void stop(){ start(false); }
    void setPermitted(bool is);

    void setEnabled(bool is);

    void lock();

private slots:
    void onLock();

    void on_btnLock_clicked();

private:
    Ui::DialogLock *ui;
};

#endif // DIALOGLOCK_H
