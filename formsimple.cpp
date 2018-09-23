#include "guitools.h"
#include "formsimple.h"
#include "line.h"
#include "mainwindow.h"

#include "ui_formsimple.h"


FormSimple::FormSimple(Line* line, QWidget *parent) :
    QWidget(parent),
    mLine(line),
	ui(new Ui::FormSimple)
{
	ui->setupUi(this);

    GuiTools::setRadioIcons(ui->radioSControlManual, "simple_control_manual_on.svg", "simple_control_manual_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlSemi, "simple_control_semi_on.svg", "simple_control_semi_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlAuto, "simple_control_auto_on.svg", "simple_control_auto_off.svg");

    QColor backColor = gMainWindow->palette().color(QPalette::Window);
    QString style = QString( "QWidget{ background: url(:/res/emergency.png) no-repeat center center fixed; background-color:%1; }").arg(backColor.name());
    ui->widgetStop->setStyleSheet(style);


    GuiTools::setPushIcons(ui->btnStop, "start.png", "stop.png", 144, 142);

    for( int i = 0; i < 3; i ++)
        ui->tabWidget->removeTab(0);

    ui->radioSControlManual->setChecked(true);
    onModeChanged();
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

void FormSimple::on_btnSimpleManual_pressed(int dirh, int dirv)
{
    if( 0 != dirv  )
        mLine->craneMoveV(gMainWindow->selectedCrane(), dirv );
    else
    if( 0 != dirh  )
        mLine->craneMoveH(gMainWindow->selectedCrane(), dirh );
}

void FormSimple::on_btnSimpleManual_released(int dirh, int dirv)
{
    if( 0 != dirv  )
        mLine->craneMoveV(gMainWindow->selectedCrane(), 0 );
    else
    if( 0 != dirh  )
        mLine->craneMoveH(gMainWindow->selectedCrane(), 0 );
}

void FormSimple::onModeChanged()
{
    if( ui->radioSControlManual->isChecked() )
    {
        ui->tabWidget->addTab(ui->tabManual, "Ръчно");
        mLine->setMode(Line::Mode::Manual);
    }else
    if( ui->radioSControlSemi->isChecked() )
    {
        ui->tabWidget->addTab(ui->tabSemi, "Полуавтоматично");
        mLine->setMode(Line::Mode::Semi);
    }else
    if( ui->radioSControlAuto->isChecked() )
    {
        ui->tabWidget->addTab(ui->tabAuto, "Автоматично");
        mLine->setMode(Line::Mode::Auto);
    }

}

void FormSimple::on_radioSControlManual_toggled(bool checked)
{
    if( checked )
    {
        onModeChanged();
    }
}

void FormSimple::on_radioSControlSemi_toggled(bool checked)
{
    if( checked  )
    {
        if( !gMainWindow->isReadyForAutoAndSemi() )
        {
            ui->radioSControlManual->setChecked(true);
        }
        onModeChanged();
    }
}

void FormSimple::on_radioSControlAuto_toggled(bool checked)
{
    if( checked )
    {
        if( !gMainWindow->isReadyForAutoAndSemi() )
        {
            ui->radioSControlManual->setChecked(true);
        }
        onModeChanged();
    }
}
