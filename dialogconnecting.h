#ifndef DIALOGCONNECTING_H
#define DIALOGCONNECTING_H

#include <QDialog>

namespace Ui {
class DialogConnecting;
}

class DialogConnecting : public QDialog
{
    Q_OBJECT

public:
    explicit DialogConnecting(QWidget *parent = 0);
    ~DialogConnecting();
    void updatePosition();

private:
    Ui::DialogConnecting *ui;
};

#endif // DIALOGCONNECTING_H
