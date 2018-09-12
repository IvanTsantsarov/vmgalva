#include "guitools.h"
#include "formsimple.h"

#include "ui_formsimple.h"


FormSimple::FormSimple(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::FormSimple)
{
	ui->setupUi(this);

    GuiTools::setRadioIcons(ui->radioSControlManual, "simple_control_manual_on.svg", "simple_control_manual_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlSemi, "simple_control_semi_on.svg", "simple_control_semi_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlAuto, "simple_control_auto_on.svg", "simple_control_auto_off.svg");

    QString style = "QWidget{ background: url(:/res/emergency.png) no-repeat center center fixed; background-color:#A0A0A0; }";
    ui->widgetStop->setStyleSheet(style);


    GuiTools::setPushIcons(ui->btnStop, "start.png", "stop.png", 144, 142);
    //ui->check

    //ui->tabAuto->hide();
    //ui->tabManual->hide();
    ui->tabWidget->removeTab(0);
    ui->tabWidget->removeTab(1);
}


void FormSimple::setButtonIcons(QPushButton* btn, const QString& imageUp, const QString& imageDown)
{

}


FormSimple::~FormSimple()
{
	delete ui;
}

bool bbb = true;
void FormSimple::on_btnStop_clicked()
{
    if( bbb )
        GuiTools::setPushIcons(ui->btnStop, "start.png","", 144, 142);
    else
        GuiTools::setPushIcons(ui->btnStop, "stop.png", "", 144, 142);

    bbb = !bbb;
}
