#include "ui_dialogname.h"

#include "dialogname.h"


DialogName::DialogName(const QString &caption, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogName)
{
    Q_UNUSED(caption);

    ui->setupUi(this);
}

DialogName::~DialogName()
{
    delete ui;
}

QString DialogName::str()
{
    return ui->edit->text();
}


void DialogName::on_btnOk_clicked()
{
    mIsOK = true;
    close();
}

void DialogName::on_btnCancel_clicked()
{
    close();
}
