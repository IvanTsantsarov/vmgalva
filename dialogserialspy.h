#ifndef DIALOGSERIALSPY_H
#define DIALOGSERIALSPY_H

#include <QDialog>


class EthernetPort;

namespace Ui {
class DialogSerialSpy;
}

class DialogSerialSpy : public QDialog
{
    Q_OBJECT

    EthernetPort* mEth = nullptr;

    void closeEvent(QCloseEvent *event);
    void sendFromUI();


public:
    explicit DialogSerialSpy(EthernetPort* eth, QWidget *parent = 0);
    void doIt(uint8_t ci, bool isHoriz);
    bool onMessage();
    void sendMsg(const QString& msg);

    ~DialogSerialSpy();

private slots:
    void on_lineEdit_returnPressed();

    void on_send_editingFinished();

    void on_btnClear_clicked();

private:
    Ui::DialogSerialSpy *ui;
};

#endif // DIALOGSERIALSPY_H
