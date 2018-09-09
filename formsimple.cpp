#include "formsimple.h"
#include "ui_formsimple.h"


FormSimple::FormSimple(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::FormSimple)
{
	ui->setupUi(this);

    setRadioIcons(ui->radioSControlManual, "simple_control_manual_on.svg", "simple_control_manual_off.svg");
    setRadioIcons(ui->radioSControlSemi, "simple_control_semi_on.svg", "simple_control_semi_off.svg");
    setRadioIcons(ui->radioSControlAuto, "simple_control_auto_on.svg", "simple_control_auto_off.svg");
}

void FormSimple::setRadioIcons(QRadioButton* radio, const QString& imageOn, const QString& imageOff)
{
	Q_ASSERT(radio);

	QString styleStr = QString("\
			   QRadioButton::indicator\
			   {\
				   width: 64px;\
				   height: 64px;\
			   }\
			   QRadioButton::indicator:checked {\
			   image: url(:/res/%1);\
			   }\
			   \
			   QRadioButton::indicator:unchecked {\
			   image: url(:/res/%2);\
			   };").arg(imageOn).arg(imageOff);

	radio->setStyleSheet(styleStr);
}

void FormSimple::setButtonIcons(QPushButton* btn, const QString& imageUp, const QString& imageDown)
{

}


FormSimple::~FormSimple()
{
	delete ui;
}
