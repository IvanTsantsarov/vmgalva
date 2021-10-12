#include "ui_dialogpooltime.h"

#include "dialogpooltime.h"
#include <QPushButton>

DialogPoolTime::DialogPoolTime(uint poolIndex, QWidget *parent) :
	QDialog(parent),
	ui(new Ui::DialogPoolTime)
{
	ui->setupUi(this);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText(tr("Ready"));
	ui->buttonBox->button(QDialogButtonBox::Cancel)->setVisible(false);
    setWindowTitle(QString(tr("Pool")+"%1").arg(poolIndex));
}

DialogPoolTime::~DialogPoolTime()
{
	delete ui;
}

QTime DialogPoolTime::time()
{
	return ui->timeEdit->time();
}

uint DialogPoolTime::sec()
{
	QTime tm = ui->timeEdit->time();
	return tm.second() + tm.minute() * 60;
}
