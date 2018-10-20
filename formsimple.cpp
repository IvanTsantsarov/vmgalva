#include "guitools.h"
#include "formsimple.h"
#include "line.h"
#include "crane.h"
#include "ethernet.h"
#include "mainwindow.h"
#include "dialogsimplerecipe.h"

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

    GuiTools::setWidgetImage(ui->widgetStop, "emergency.png");

    GuiTools::setPushIcons(ui->btnStop, "start.png", "stop.png", 144, 142);
    GuiTools::setCheckIcons(ui->checkCraneEnsureVisible, "ensure_visible_on.png", "ensure_visible_off.png", 50, 50);
    GuiTools::setCheckIcons(ui->checkCraneM, "mm.png", "m.png", 50, 50);
    GuiTools::setPushIcons(ui->btnCraneGotoInitial, "crane_in_area.png", "crane_in_area.png", 50, 50);
    GuiTools::setPushIcons(ui->btnCraneGotoInitialCancel, "crane_in_area_cancel.png", "crane_in_area_cancel.png", 50, 50);
    GuiTools::setPushIcons(ui->btnRecipe, "sequence.png", "sequence.png", 50, 50);

    GuiTools::setCheckIcons(ui->checkManualFast, "fast.png", "fast_unchecked.png", 100, 100);

    ui->checkManualFast->setVisible(!gMainWindow->isTouchscreen());
    ui->btnSimpleManualFast->setVisible(gMainWindow->isTouchscreen());

    for( int i = 0; i < 3; i ++)
        ui->tabWidget->removeTab(0);

    ui->radioSControlManual->setChecked(true);
}



FormSimple::~FormSimple()
{
	delete ui;
}

void FormSimple::showPause(bool is)
{
    mIsPaused = is;

    if( mIsPaused )
    {
        GuiTools::setPushIcons(ui->btnStop, "start.png","", 144, 142);
        GuiTools::setWidgetImage(ui->widgetStop, "emergency_start.png");
    }
    else
    {
        GuiTools::setPushIcons(ui->btnStop, "stop.png", "", 144, 142);
        GuiTools::setWidgetImage(ui->widgetStop, "emergency.png");
    }
}

void FormSimple::on_btnStop_clicked()
{
    mLine->eth()->sendPause(!mIsPaused);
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
    ui->tabWidget->removeTab(0);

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

bool FormSimple::isEnsureVisibleCrane()
{
    return ui->checkCraneEnsureVisible->isChecked();
}

void FormSimple::on_radioSControlManual_toggled(bool checked)
{
    if( checked )
    {
        onModeChanged();
    }
}

void FormSimple::checkAuto(bool checked)
{
    if( checked  )
    {
        if( !mLine->isReadyForAuto() )
        {
            ui->radioSControlManual->setChecked(true);
            gMainWindow->msgInfo("Моля, позиционирайте манипулаторите в съответните им стартови зони докато те изчезнат!");
            mLine->crane(gMainWindow->selectedCrane())->blinkAreaStart(3000);
            return;
        }
        onModeChanged();
    }
}


void FormSimple::on_radioSControlSemi_toggled(bool checked)
{
    checkAuto(checked);
}

void FormSimple::on_radioSControlAuto_toggled(bool checked)
{
    checkAuto(checked);
}

void FormSimple::on_btnSimpleReadyIn_clicked()
{
    if( !mLine->addPackage(0) )
        gMainWindow->msgError("Грешка при зареждане на продукция! Свободна ли е ваната за зареждане?", true);
}

void FormSimple::on_btnSimpleLoad_clicked()
{
    if( !mLine->cranePick(gMainWindow->selectedCrane(), 0))
        gMainWindow->msgError("Моля първо заредете продукция!");
}

void FormSimple::operationNotAllowed()
{
    gMainWindow->msgError("Операцията не може да бъде изпълнена!");
}

void FormSimple::on_btnSimpleSink_clicked()
{
    if( !mLine->craneDrop(gMainWindow->selectedCrane(), gMainWindow->selectedPool()))
        operationNotAllowed();
}

void FormSimple::on_btnSimplePick_clicked()
{
    if( !mLine->cranePick(gMainWindow->selectedCrane(), gMainWindow->selectedPool()))
        operationNotAllowed();
}

void FormSimple::on_btnSimpleDip_clicked()
{
    if( !mLine->craneDropick(gMainWindow->selectedCrane(), gMainWindow->selectedPool(), 5, 6) )
        operationNotAllowed();
}

void FormSimple::on_btnSimpleReturn_clicked()
{
    if( !mLine->craneDropret(gMainWindow->selectedCrane(), 0))
        return;
}

void FormSimple::on_btnSimpleReadyOut_clicked()
{
    if( !mLine->removePackage(0))
        gMainWindow->msgError("Ваната за зареждане е празна!");
}

void FormSimple::on_btnCraneGotoInitial_clicked()
{
    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;

    if( c->checkAreaStart() )
    {
        gMainWindow->msgInfo("Mанипулатора e в инициална позиция.");
        return;
    }

    if( !gMainWindow->msgQuestion("Сигурни ли сте, че искате манипулатора да отиде в инициална позиция сам?"))
        return;

    c->pathGotoV(0);
    c->pathGotoH(c->params().mAreaStart.center().x());
}

void FormSimple::on_btnCraneGotoInitialCancel_clicked()
{
    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;
    c->taskCancelCurrent(false);
}

void FormSimple::on_checkCraneM_toggled(bool checked)
{
    mLine->showInMM(checked);
}

void FormSimple::on_btnRecipe_clicked()
{
    DialogSimpleRecipe dlg(gMainWindow);
    dlg.exec();
}


void FormSimple::on_btnSimpleManualFast_pressed()
{
    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;
    c->goFast(true);
}

void FormSimple::on_btnSimpleManualFast_released()
{
    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;

    c->goFast(false);
}

void FormSimple::on_checkManualFast_toggled(bool checked)
{
    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;

    c->setFast(checked);
}
