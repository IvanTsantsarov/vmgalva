#include "guitools.h"
#include "formsimple.h"

#include "formsimplemanual.h"

#include "ui_formsimple.h"


FormSimple::FormSimple(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::FormSimple)
{
	ui->setupUi(this);

    GuiTools::setRadioIcons(ui->radioSControlManual, "simple_control_manual_on.svg", "simple_control_manual_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlSemi, "simple_control_semi_on.svg", "simple_control_semi_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlAuto, "simple_control_auto_on.svg", "simple_control_auto_off.svg");


    FormSimpleManual* f = new FormSimpleManual(this);
    QHBoxLayout* layout = new QHBoxLayout(this);
    ui->horizontalLayout->addLayout(layout);

    layout->addWidget(f);
}


void FormSimple::setButtonIcons(QPushButton* btn, const QString& imageUp, const QString& imageDown)
{

}


FormSimple::~FormSimple()
{
	delete ui;
}
