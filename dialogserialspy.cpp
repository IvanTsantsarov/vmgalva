#include <QCloseEvent>
#include "ethernet.h"
#include "dialogserialspy.h"
#include "ui_dialogserialspy.h"

#define DSS_COLOR_SEND QColor(0, 0, 255)
#define DSS_COLOR_RCV QColor(0, 255, 0)

DialogSerialSpy::DialogSerialSpy(EthernetPort* eth, QWidget *parent) :
    QDialog(parent),
    mEth(eth),
    ui(new Ui::DialogSerialSpy)
{
    ui->setupUi(this);
    QFont f = font();
    f.setPointSize(20);
    setFont(f);
}

void DialogSerialSpy::doIt(uint8_t ci, bool isHoriz)
{
    show();
    mEth->sendBool(Cmd::SerialSpy, isHoriz, ci );
    setWindowTitle( QString("SerialSpy Crane %1, %2").arg(ci).arg(isHoriz? "H" : "V") );
}

bool DialogSerialSpy::onMessage()
{
    if( mEth->cmd() != Cmd::SerialSpy ) {
        return false;
    }

    QString msg;
    for( auto i = 1; i < CMD_SIZE; i ++) {
        msg += mEth->toByte(i);
    }

    ui->output->setTextColor(DSS_COLOR_RCV);
    ui->output->append(msg);

    return true;
}

void DialogSerialSpy::sendMsg(const QString& msg)
{
    int len = msg.length();
    int msgIndex = 1;

    for( auto i = 0; i < len; i ++) {
        mEth->setByte( msgIndex++, msg[i].toLatin1() );

        if( msgIndex < (CMD_SIZE-1) ) {
            continue;
        }

        mEth->setByte(0, uint8_t(Cmd::SerialSend));
        mEth->sendBuffer();
        msgIndex = 1;
    }

}

DialogSerialSpy::~DialogSerialSpy()
{
    delete ui;
}


void DialogSerialSpy::closeEvent(QCloseEvent *event)
{
    Q_UNUSED(event);
    mEth->sendByte(Cmd::SerialSpy, 255, 255 );
    hide();
    event->ignore();
}

void DialogSerialSpy::sendFromUI()
{
    QString msg = ui->send->text();

    sendMsg(msg);

    ui->send->clear();
    ui->output->setTextColor(DSS_COLOR_SEND);
    ui->output->append( QString(">%1").arg(msg) );

}

void DialogSerialSpy::on_lineEdit_returnPressed()
{
    sendFromUI();
}


void DialogSerialSpy::on_send_editingFinished()
{
    sendFromUI();
}

void DialogSerialSpy::on_btnClear_clicked()
{
    ui->output->clear();
}
