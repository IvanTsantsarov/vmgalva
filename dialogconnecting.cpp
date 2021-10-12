#include "ui_dialogconnecting.h"

#include "dialogconnecting.h"
#include "guitools.h"

DialogConnecting::DialogConnecting(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogConnecting)
{
    ui->setupUi(this);
    QPixmap pixmap(":/res/disconnected.png");
    ui->labelImage->setPixmap(pixmap);

    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);

    QFont f = font();
    f.setPointSize(18);
    setFont(f);
}

DialogConnecting::~DialogConnecting()
{
    delete ui;
}

void DialogConnecting::updatePosition()
{
    QRect r = parentWidget()->rect();
    QPoint p = parentWidget()->pos();

    move(QPoint(p.x() + r.width() - width(), p.y()));
}

void DialogConnecting::setConnecting(bool is)
{
    if( is )
        ui->labelText->setText(tr("Connecting..."));
    else
        ui->labelText->setText(tr("Disconected."));
}
