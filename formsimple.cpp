#include <QLineEdit>
#include <QScrollBar>
#include "ui_formsimple.h"

#include "os.h"
#include "logger.h"
#include "guitools.h"
#include "formsimple.h"
#include "line.h"
#include "clock.h"
#include "package.h"
#include "recipe.h"
#include "crane.h"
#include "ethernet.h"
#include "mainwindow.h"
#include "dialogrecipe.h"
#include "dialoghelp.h"
#include "dialoglock.h"
#include "dialogmagnifier.h"
#include "manager.h"


#define SIMULATOR_NAME "vmGalvaController"
#define SIMULATOR_PATH "./" SIMULATOR_NAME
#define SIMULATOR_CALL SIMULATOR_PATH " 127.0.0.1"
#define BTN_PRESS_TIMEOUT 2000
#define LOCK_INTERVAL 10000

#define SIMPLE_UPDATE_TIMER_INFO_INTERVAL 800

#define RECIPE_STEP_PROPERTY "s"

void CraneSelectRadio::nextCheckState()
{
    if( nullptr == mFS ) {
        return;
    }

    if( !isChecked() ) {
        mFS->onCraneSelectUI(mCraneIndex);
    }
}

void FormSimple::onCraneSelectUI(uint8_t craneIndex)
{
    if( gMainWindow->selectedCrane() == craneIndex ) {
        return;
    }
    gMainWindow->selectCrane(craneIndex);
}

void FormSimple::addCrane(int index)
{
    QSize btnSize = QSize(40, 40);

    CraneSelectRadio* btn = new CraneSelectRadio(ui->groupCranes, this, index);
    mBtnsSelectCrane.append(btn);
    GuiTools::setRadioIcons(btn, "crane_move.svg", "crane_inactive.svg");
    btn->setMinimumSize(btnSize);
    ui->groupCranes->layout()->addWidget(btn);
    btn->setText( QString("%1").arg(index + 1) );
    QFont f = btn->font();
    f.setPixelSize(40);
    btn->setFont(f);

}

void FormSimple::removeCrane(int index)
{
    QRadioButton* btn = mBtnsSelectCrane[index];
    btn->deleteLater();
    mBtnsSelectCrane.removeAt(index);
}

CraneSelectRadio::CraneSelectRadio( QWidget* group, FormSimple* fs, uint8_t craneIndex)
{
    mCraneIndex = craneIndex;
    mFS = fs;

}

FormSimple::FormSimple(Line* line, QWidget *parent) :
    QWidget(parent),
    mLine(line),
	ui(new Ui::FormSimple)
{
	ui->setupUi(this);

    mDlgLock = new DialogLock(gMainWindow);

    mColorBack = GuiTools::backColor(this);

    GuiTools::setRadioIcons(ui->radioSControlManual, "simple_control_manual_on.svg", "simple_control_manual_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlSemi, "simple_control_semi_on.svg", "simple_control_semi_off.svg");
    GuiTools::setRadioIcons(ui->radioSControlAuto, "simple_control_auto_on.svg", "simple_control_auto_off.svg");
    GuiTools::setCheckIcons(ui->checkSControlGame, "simple_control_game_on.svg", "simple_control_game_off.svg");

    GuiTools::setWidgetImage(ui->widgetStop, "emergency.png");

    GuiTools::setPushIcons(ui->btnStop, "start.png", "stop.png", 144, 142);
    GuiTools::setCheckIcons(ui->checkCraneEnsureVisible, "ensure_visible_on.png", "ensure_visible_off.png", 50, 50);
    GuiTools::setCheckIcons(ui->checkCraneM, "mm.png", "m.png", 50, 50);
    GuiTools::setPushIcons(ui->btnCraneGotoInitial, "crane_in_area.png", "crane_in_area.png", 50, 50);
    GuiTools::setCheckIcons(ui->checkMagnifier, "btn_magnifier_check.png", "btn_magnifier.png", 50, 50);

    GuiTools::setPushIcons(ui->btnHelp, "question.png", "question.png", 50, 50);
    GuiTools::setPushIcons(ui->btnRecipe, "sequence.png", "sequence.png", 50, 50);

    GuiTools::setCheckIcons(ui->checkAddRemovePackages, "addremove_drum_checked.png", "addremove_drum.png", 50, 50);
    GuiTools::setPushIcons(ui->btnBlock, "btn_block.png",  "btn_block.png", 50, 50);

    GuiTools::setCheckIcons(ui->checkManualFast, "fast.png", "fast_unchecked.png", 100, 100);
    GuiTools::setCheckIcons(ui->checkMovePackage, "btn_move_checked.svg.png", "btn_move.svg.png", 100, 100);

    GuiTools::setCheckIcons(ui->checkSimpleWait, "wait_on.svg", "wait_off.svg", 50, 30);

    GuiTools::setPushIcons(ui->btnRemoveTask, "remove_selected_task.png", "remove_selected_task.png", 50, 50);
    GuiTools::setPushIcons(ui->btnRemoveCurrentTask, "remove_current_task.png", "remove_current_task.png", 50, 50);

    GuiTools::setPushIcons( ui->btnSimpleManualUp, "simpe_arrow_up_on.svg",  "simpe_arrow_up_off.svg", 80, 80);
    GuiTools::setPushIcons( ui->btnSimpleManualDown, "simpe_arrow_down_on.svg",  "simpe_arrow_down_off.svg", 80, 80);
    GuiTools::setPushIcons( ui->btnSimpleManualLeft, "simpe_arrow_left_on.svg",  "simpe_arrow_left_off.svg", 80, 80);
    GuiTools::setPushIcons( ui->btnSimpleManualRight, "simpe_arrow_right_on.svg",  "simpe_arrow_right_off.svg", 80, 80);


    GuiTools::setRadioIcons(ui->radioSimSpeed1, "one_s.svg", "one.svg", 30, 30);
    GuiTools::setRadioIcons(ui->radioSimSpeed2, "two_s.svg", "two.svg", 30, 30);
    GuiTools::setRadioIcons(ui->radioSimSpeed3, "three_s.svg", "three.svg", 30, 30);
    GuiTools::setRadioIcons(ui->radioSimSpeed4, "four_s.svg", "four.svg", 30, 30);
    GuiTools::setRadioIcons(ui->radioSimSpeed5, "five_s.svg", "five.svg", 30, 30);
    ui->radioSimSpeed1->setChecked(true);
    ui->groupSimSpeed->setVisible(false);

    bool isBtnManualFast = gMainWindow->isTouchscreen() && gMainWindow->isMultitouchScreen();
    ui->checkManualFast->setVisible(!isBtnManualFast);
    ui->btnSimpleManualFast->setVisible(isBtnManualFast);

    for( int i = 0; i < 3; i ++)
        ui->tabWidget->removeTab(0);

    ui->radioSControlManual->setChecked(true);

    mHelp = new DialogHelp(this);
/*
    mHelp->addVideo(ui->btnSimpleReadyIn, "1.mp4");
    mHelp->addVideo(ui->btnSimpleLoad, "2.mp4");
    mHelp->addVideo(ui->btnSimpleSink, "3.mp4");
    mHelp->addVideo(ui->btnSimplePick, "4.mp4");
    mHelp->addVideo(ui->btnSimpleDip, "5.mp4");
    mHelp->addVideo(ui->checkMovePackage, "6.mp4");
    mHelp->addVideo(ui->btnSimpleReturn, "8.mp4");
    mHelp->addVideo(ui->checkCraneEnsureVisible, "9.mp4");
    mHelp->addVideo(ui->checkCraneM, "10.mp4");
*/

    mHelp->addImage(ui->btnSimpleReadyIn, "1.png");
//    mHelp->addImage(ui->btnSimpleLoad, "2.mp4");
//    mHelp->addImage(ui->btnSimpleSink, "3.mp4");
//    mHelp->addImage(ui->btnSimplePick, "4.mp4");
//    mHelp->addImage(ui->btnSimpleDip, "5.mp4");
//    mHelp->addImage(ui->checkMovePackage, "6.mp4");
//    mHelp->addImage(ui->btnSimpleReturn, "8.mp4");
//    mHelp->addImage(ui->checkCraneEnsureVisible, "9.mp4");
//    mHelp->addImage(ui->checkCraneM, "10.mp4");


#ifdef Q_RELEASE
    QFile simulatorExec(SIMULATOR_PATH);

    if( !simulatorExec.exists() ) {
        qDebug() << "Simulator doesn't exists: " << SIMULATOR_PATH;
    }else
    if( !(simulatorExec.permissions() & QFile::ExeUser) ) {
        qDebug() << "Simulator not executable permission: " << SIMULATOR_PATH;
    }else {
        mSimulator = gOS.runProcess(SIMULATOR_CALL);

        if( !mSimulator ){
            qDebug() << "Error loading simulator: " << SIMULATOR_PATH;
        }else {
            qDebug() << "   " << "😀 " << "Simulator is running:" << SIMULATOR_PATH << "😀 ";
        }
    }
#endif

    connect( &mTimerInfo, SIGNAL(timeout()), this, SLOT(updatePackageInfoAuto()) );
    mTimerInfo.start(SIMPLE_UPDATE_TIMER_INFO_INTERVAL);

    QFont f = font();
    f.setPointSize(14);
    ui->comboDipSeconds->setFont(f);
    ui->spinDrySeconds->setFont(f);
    ui->btnHookRecipe->setFont(f);

    refreshRecipes();

    mDlgMagnifier = new DialogMagnifier( gMainWindow );

    SaveSettings(ss);
    ui->comboRecipe->setCurrentText( ss.value("fsimple/recipe").toString() );
    ui->spinDrySeconds->setValue( ss.value("fsimple/dry_sec").toUInt() );
    ui->spinDrySeconds->setStyleSheet(OS::fileReadAllString(":/res/spinbox.css"));

    // deal with the table

    f.setPointSize(14);
    ui->labelRecipe->setFont(f);
    ui->tableRecipe->setFont(f);
    ui->tableRecipe->verticalHeader()->setFont(f);
    ui->tableRecipe->verticalHeader()->setDefaultAlignment(Qt::AlignRight | Qt::AlignVCenter);

    f.setPointSize(20);
    ui->labelEmergency->setFont(f);

    QFontMetrics fm(f);
    int border = fm.size(Qt::TextSingleLine, "_").width();

    int c2w = 0;
    for( Pool::Operation op = Pool::Operation::None; op < Pool::Operation::Last; op ++ ) {
        int w = fm.size(Qt::TextSingleLine, Pool::opDesc(op).name()).width();
        if( w > c2w) {
            c2w = w;
        }
    }
    int c34w = fm.size(Qt::TextSingleLine, "0:00:00").width();

    ui->tableRecipe->setColumnCount(5);
    ui->tableRecipe->setColumnWidth(0, 60 + border);
    ui->tableRecipe->setColumnWidth(1, 60  + border);
    ui->tableRecipe->setColumnWidth(2, c2w + border);
    ui->tableRecipe->setColumnWidth(3, c34w + border);
    ui->tableRecipe->setColumnWidth(4, c34w  + border);

    /*
    int tableWidth = 5*border + 120 + c2w + 2*c34w +
            ui->tableRecipe->verticalHeader()->width() +
            ui->tableRecipe->verticalScrollBar()->width();
    // ui->tableRecipe->setMinimumWidth(tableWidth);
    */

    mIsInitialized = true;

    QPalette palette;
    palette.setBrush(QPalette::WindowText, QColor(200, 100, 100));
    ui->lcdRemains->setPalette(palette);

    ui->btnHookRecipe->setVisible(false);
    ui->labelRecipe->setVisible(false);

    // GuiTools::tableSetGridColor(ui->tableRecipe, QColor(219, 166, 52));

    mPixOk = QPixmap(":/res/ok.png");
    mPixOkMove = QPixmap(":/res/okmove.png");
    mPixOkWork = QPixmap(":/res/okwork.png");
    mPixImpossible = QPixmap(":/res/cancel.png");

    ui->groupCranes->setMinimumHeight(60);

    for( auto i = 0; i < mLine->cranesCount(); i ++) {
        addCrane(i);
    }
}


FormSimple::~FormSimple()
{
    closeSimulator();

	delete ui;
}

void FormSimple::showPause(bool is)
{
    mIsPaused = is;

    if( mIsPaused )
    {
        GuiTools::setPushIcons(ui->btnStop, "start.png","", 144, 142);
        ui->labelEmergency->setText( tr("Paused") );
        blink(Qt::red);
    }
    else
    {
        GuiTools::setPushIcons(ui->btnStop, "stop.png", "", 144, 142);
        ui->labelEmergency->setText( tr("Running") );
        blinkStop();
    }
}

void FormSimple::on_btnStop_clicked()
{
    mLine->eth()->sendPause(!mIsPaused);
}

void FormSimple::on_btnSimpleManualUp_pressed()
{
    mDlgLock->reset();
    on_btnSimpleManual_pressed ( 0, -1);
}

void FormSimple::on_btnSimpleManualUp_released()
{
    mDlgLock->reset();
    on_btnSimpleManual_released( 0, -1);
}

void FormSimple::on_btnSimpleManualDown_pressed()
{
    mDlgLock->reset();
    on_btnSimpleManual_pressed ( 0,  1);
}

void FormSimple::on_btnSimpleManualDown_released()
{
    mDlgLock->reset();
    on_btnSimpleManual_released( 0,  1);
}

void FormSimple::on_btnSimpleManualLeft_pressed()
{
    mDlgLock->reset();
    on_btnSimpleManual_pressed (-1,  0);
}

void FormSimple::on_btnSimpleManualLeft_released()
{
    mDlgLock->reset();
    on_btnSimpleManual_released(-1,  0);
}

void FormSimple::on_btnSimpleManualRight_pressed()
{
    mDlgLock->reset();
    on_btnSimpleManual_pressed ( 1,  0);
}

void FormSimple::on_btnSimpleManualRight_released()
{
    mDlgLock->reset();
    on_btnSimpleManual_released( 1,  0);
}

void FormSimple::on_btnSimpleManual_pressed(int dirh, int dirv)
{
    mDlgLock->reset();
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
        ui->tabWidget->addTab(ui->tabManual, tr("Manual") );
        mLine->setMode(Line::Mode::Manual);
        gMainWindow->manager()->off();
    }else
    if( ui->radioSControlSemi->isChecked() )
    {
        ui->tabWidget->addTab(ui->tabSemi, tr("Semi") );
        mLine->setMode(Line::Mode::Semi);
        gMainWindow->manager()->off();
    }else
    if( ui->radioSControlAuto->isChecked() )
    {
        ui->tabWidget->addTab(ui->tabAuto, tr("Auto") );
        mLine->setMode(Line::Mode::Auto);
        gMainWindow->manager()->on();
    }


    mPickFromPool = -1;
    ui->checkMovePackage->setChecked(false);
    ui->checkSimpleWait->setChecked(false);
    ui->listTasks->clear();

    ui->checkAddRemovePackages->setEnabled(mLine->mode() == Line::Mode::Manual);
    ui->btnCraneGotoInitial->setEnabled(mLine->mode() != Line::Mode::Auto);
}

bool FormSimple::isEnsureVisibleCrane()
{
    return ui->checkCraneEnsureVisible->isChecked();
}

void FormSimple::removeEnsureVisible()
{
    if( ui->checkCraneEnsureVisible->isChecked() ) {
        ui->checkCraneEnsureVisible->setChecked(false);
    }
}


void FormSimple::on_radioSControlManual_toggled(bool checked)
{
    mDlgLock->reset();

    if( checked )
    {
        onModeChanged();
    }
}

bool FormSimple::checkAuto(bool checked)
{
    mDlgLock->reset();

    if( locked() )
    {
        return false;
    }

    if( checked  )
    {
        if( !mLine->isReadyForAuto() )
        {
            ui->radioSControlManual->setChecked(true);
            gMainWindow->msgInfo( tr("Please move cranes in their initial zones!") );
            mLine->crane(gMainWindow->selectedCrane())->blinkAreaStart(3000);
            return false;
        }
        onModeChanged();
    }

    return true;
}


void FormSimple::on_radioSControlSemi_toggled(bool checked)
{
    if( locked() )
    {
        return;
    }

    checkAuto(checked);
}

void FormSimple::on_radioSControlAuto_toggled(bool checked)
{
    mDlgLock->reset();

    if( mIsAutoModeBlock ) {
        return;
    }


    bool isCancelMode = false;
    if(!checked && mLine->isAuto()) {

        if( !gMainWindow->msgQuestion( tr("Exit of auto mode?")) ) {
            isCancelMode = true;
        }

        Crane* c = mLine->firstFullCrane();
        if( ui->radioSControlSemi->isChecked() && mLine->firstFullCrane() ) {
            gLog.error(QString( tr("Crane busy:") + "%1").arg(c->index()), true );
            isCancelMode = true;
        }

        if( isCancelMode ) {
            mIsAutoModeBlock = true;
            ui->radioSControlAuto->setChecked(true);
            mIsAutoModeBlock = false;
            return;
        }

    }else if(checked && !mLine->isAuto()) {

        if( !gMainWindow->msgQuestion( tr("Switch on Auto mode?")) ) {
                    isCancelMode = true;
        }

        Crane* c = mLine->firstFullCrane();
        if( c ) {
            gLog.error(QString( tr("Crane busy:") + "%1" ).arg(c->index()), true );
            isCancelMode = true;
        }

        if( isCancelMode ) {
            mIsAutoModeBlock = true;
            if( mLine->mode() == Line::Mode::Semi ) {
                ui->radioSControlSemi->setChecked(true);
            }else {
                ui->radioSControlManual->setChecked(true);
            }
            mIsAutoModeBlock = false;
            return;
        }
    }

    for( int i = 0; i < mLine->poolsCount(); i ++ ) {
        mLine->pool(i)->clock()->showRequired(checked);
    }

    if( !checked) {
        gMainWindow->setImpossiblePacksCount(0);
        return;
    }

    updateBtnAutoFeed();
    updateBtnAutoMove();

    if( !checkAuto(checked) ) {
        return;
    }

    updateComboRecipe();
}

void FormSimple::on_btnSimpleReadyIn_clicked()
{
    mDlgLock->reset();

    if( !mLine->addPackagePool(0) )
        gMainWindow->msgError( tr("Error loading with a drum! Is it Loading pool empty?"), true);

    ui->checkSimpleWait->setChecked(false);
}

void FormSimple::on_btnSimpleLoad_clicked()
{
    mDlgLock->reset();
    ui->checkSimpleWait->setChecked(false);

    if( !mLine->cranePick(gMainWindow->selectedCrane(), 0, ui->spinDrySeconds->value())) {
        if( mLine->crane(gMainWindow->selectedCrane())->isFull() ) {
            gMainWindow->msgError( tr("Crane is busy!") );
        } else  if( mLine->pool(0)->isEmpty() ) {
            gMainWindow->msgError( tr("Insert a drum first!") );
        } else {
            gMainWindow->msgError( tr("Errro picking from Loading pool") );
        }
    }


}

void FormSimple::operationNotAllowed()
{
    gLog.error( tr("Operation not allowed!"), false );
}


void FormSimple::on_btnSimpleSink_clicked()
{
    mDlgLock->reset();

    // if loading pool selected
    if( mLine->pool(gMainWindow->selectedPool())->operation() == Pool::Operation::Loading )
    {
        ui->checkSimpleWait->setChecked(false);
        on_btnSimpleReturn_clicked();
        return;
    }

    if( !mLine->craneDrop(gMainWindow->selectedCrane(), gMainWindow->selectedPool(), ui->checkSimpleWait->isChecked()))
        operationNotAllowed();

    ui->checkSimpleWait->setChecked(false);
}

void FormSimple::on_btnSimplePick_clicked()
{
    mDlgLock->reset();

    if( !mLine->cranePick(gMainWindow->selectedCrane(), gMainWindow->selectedPool(), ui->spinDrySeconds->value(), ui->checkSimpleWait->isChecked()))
        operationNotAllowed();

    ui->checkSimpleWait->setChecked(false);
}

void FormSimple::on_btnSimpleDip_clicked()
{
    mDlgLock->reset();


    int secondsDown = ui->comboDipSeconds->currentIndex() * 5 + 10;
    if( !mLine->craneDropick(gMainWindow->selectedCrane(), gMainWindow->selectedPool(), secondsDown, ui->spinDrySeconds->value(), ui->checkSimpleWait->isChecked()) )
        operationNotAllowed();

    ui->checkSimpleWait->setChecked(false);
}

void FormSimple::on_btnSimpleReturn_clicked()
{
    mDlgLock->reset();

    if( !mLine->craneDropret(gMainWindow->selectedCrane(), 0, ui->checkSimpleWait->isChecked()))
        operationNotAllowed();

    ui->checkSimpleWait->setChecked(false);
}

void FormSimple::on_btnSimpleReadyOut_clicked()
{
    mDlgLock->reset();

    if( !mLine->removePackagePool(0))
        gMainWindow->msgError( tr("Loading pool is empty!") );
}

void FormSimple::on_btnCraneGotoInitial_clicked()
{
    mDlgLock->reset();


    if( mLine->areCranesInitial() )
    {
        gMainWindow->msgInfo( tr("Cranes are in an initial position") );
        return;
    }

    if( !gMainWindow->msgQuestion( tr("Auto move cranes in initial position?")) )
        return;

    mLine->cranesGotoInitial();
}

void FormSimple::on_btnCraneGotoInitialCancel_clicked()
{
    mDlgLock->reset();

    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;
    c->taskCancelCurrent(false);
}

void FormSimple::on_checkCraneM_toggled(bool checked)
{
    mDlgLock->reset();

    mLine->showInMM(checked);
}

void FormSimple::on_btnRecipe_clicked()
{
    mDlgLock->reset();
    if( DialogRecipe::editRecipe(mLine, gMainWindow) ) {
        refreshRecipes();
    }
}


void FormSimple::on_btnSimpleManualFast_pressed()
{
    mDlgLock->reset();

    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;
    c->goFast(true);
}

void FormSimple::on_btnSimpleManualFast_released()
{
    mDlgLock->reset();

    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;

    c->goFast(false);
}

void FormSimple::on_checkManualFast_toggled(bool checked)
{
    mDlgLock->reset();

    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    if( !c)
        return;

    c->setFast(checked);
}


void FormSimple::onNewTask(uint8_t ci, Task *t)
{
    QString name;

    switch(t->type())
    {
    case Task::Type::Pick: name = "btn_pick.svg"; break; // pick production from pool
    case Task::Type::Drop: name = "btn_sink.svg"; break; // drop production to pool
    case Task::Type::Dropick: name = "btn_dip.svg"; break; // drop and pick
    case Task::Type::Dropret: name = "btn_return.svg";break; // return to loading pool
    case Task::Type::Goto: name = "craner_move.svg";break; // return to loading pool
    default:
        name = "";
        break;

    }

    name = ":/res/" + name;

    QIcon icon(name);
    QListWidgetItem* item = new QListWidgetItem( icon, t->makeInfo());
    ui->listTasks->addItem(item);
    ui->listTasks->setCurrentRow(0);

    updatePackageInfoAuto();
}

void FormSimple::onCurrentTask(uint8_t ci, Task *current)
{
    if( ci != gMainWindow->selectedCrane() )
        return;

    if( ui->listTasks->item(0) )
        delete ui->listTasks->item(0);

    updatePackageInfoAuto();
}

void FormSimple::onEndTask(uint8_t ci, Task *current)
{
}

void FormSimple::onCraneSelect()
{
    uint8_t selectedCrane = gMainWindow->selectedCrane();
    mBtnsSelectCrane[selectedCrane]->setChecked(true);

    Crane* c = mLine->crane(selectedCrane);
    ui->listTasks->clear();

    // fill tasks
    QVector<Task> tasks = c->tasksAll();
    for( int i = 0; i < tasks.length(); i ++)
        onNewTask(selectedCrane, &tasks[i]);
}

void FormSimple::onCraneClick()
{
    mDlgLock->reset();

    Crane* c = mLine->crane(gMainWindow->selectedCrane());
    updatePackageInfo(c->package(), tr("Crane") );

    if( ui->checkAddRemovePackages->isChecked() ) {
        if( c->isEmpty() ) {
            mLine->addPackageCrane(c->index());
        }else {
            mLine->removePackageCrane(c->index());
        }
    }
}

void FormSimple:: updatePackageInfo(Package* package, const QString& info)
{
    if( !package || !package->recipe() || !package->recipe()->isValid()) {

        ui->labelRecipe->clear();

        ui->tableRecipe->setRowCount(0);

        if( mCurrentPackage ) {
            mCurrentPackage->setSelected(false);
            mCurrentPackage = nullptr;
        }

        mCurrentRecipe = nullptr;

        ui->labelRecipe->hide();
        ui->btnHookRecipe->setVisible(package);

        return;
    }

    ui->labelRecipe->setVisible(true);
    ui->btnHookRecipe->setVisible(true);

    // show/hide label and hook btn
    Recipe* r = package->recipe();
    QString labelString = QString("%1 %2").arg(r->name()).arg(info.isEmpty() ? "" : info);
    ui->labelRecipe->setText(labelString);

    // should refill the whole table
    bool isRefillAll = false;

    // if the package is different from
    // previously selected one
    if( mCurrentPackage != package ) {
        if( mCurrentPackage ) {
            mCurrentPackage->setSelected(false);
        }

        mCurrentPackage = package;

        if( mCurrentPackage ) {
            mCurrentPackage->setSelected(true);
        }

        isRefillAll = true;
    }

    // if the recipe is changed (a new one hooked for example)
    if( mCurrentRecipe != r ) {
        mCurrentRecipe = r;
        isRefillAll = true;
    }

    // if rows added/removed
    if( ui->tableRecipe->rowCount() != int(r->count() )) {
        isRefillAll = true;
    }

    // create recipe table again
    if( isRefillAll ) {

        ui->tableRecipe->setRowCount(0);
        ui->labelRecipe->clear();
        QFont f = ui->tableRecipe->font();

        QLabel* label = nullptr;
        for( uint i = 0; i < r->count(); i ++) {
            const Recipe::Step& s = r->at(i);

            int row = ui->tableRecipe->rowCount();
            ui->tableRecipe->setRowCount(row + 1);

            ui->tableRecipe->setRowHeight(row, 55);

            // status
            label = new QLabel(ui->tableRecipe);
            ui->tableRecipe->setCellWidget(row, 0, label );
            label->setProperty(RECIPE_STEP_PROPERTY, 0);

            // icon
            label = new QLabel(ui->tableRecipe);
            QPixmap pm = QIcon( Pool::svgName(
                                    s.isExact() ? mLine->pool(s.poolIndex())->operation()
                                                : s.operation(mLine))).pixmap(QSize(50, 50));
            label->setPixmap( pm );
            ui->tableRecipe->setCellWidget(row, 1, label );

            // operation
            label = new QLabel(ui->tableRecipe);

            QString poolIndex = s.isExact() ? QString("%1").arg(s.poolIndex()) :
                                              s.isPrev() ? "-" : "+" ;

            QString opString = s.isExact() ?
                        Pool::opName( mLine->pool(s.poolIndex())->operation() ) :
                        Pool::opName( s.operation(mLine) );

            opString = QString(" %1 %2%3")
                    .arg(poolIndex)
                    .arg(opString)
                    .arg(s.isDip() ? " * " : " ");
            label->setText( opString );

            ui->tableRecipe->setCellWidget(row, 2, label );
            label->setFont(f);

            // time
            label = new QLabel(ui->tableRecipe);
            QString timeString = QString(" %1 ").arg(Clock::stringFromSec(s.seconds()));
            label->setText( timeString );
            ui->tableRecipe->setCellWidget(row, 3, label );
            label->setFont(f);

            // actual time
            label = new QLabel(ui->tableRecipe);
            ui->tableRecipe->setCellWidget(row, 4, label );
            if( r->current() && r->current()->index() >= int(i) ) {
                timeString = QString(" %1 ").arg(Clock::stringFromSec(s.elapsed()));
                label->setText( timeString );
            }
            label->setFont(f);
        }

        updateSizes();
    }


    // update icons
    const int curentStepIndex = r->current() ? r->current()->index() : -1;
    for( int i = 0; i < int(r->count()); i ++) {
        const Recipe::Step& s = r->at(i);

        QWidget * w = ui->tableRecipe->cellWidget( i, 0 );
        QLabel* label = reinterpret_cast<QLabel*>(w);
        const int status = w->property(RECIPE_STEP_PROPERTY).toInt();

        if( !s.possible() ) {
            label->setPixmap(mPixImpossible);
            continue;
        }

        if( curentStepIndex > i ) {
            if( status != 3 ) {
                label->setPixmap(mPixOk);
                w->setProperty(RECIPE_STEP_PROPERTY, 3);
            }

            continue;
        } else if( curentStepIndex < i ) {
            label->setPixmap(QPixmap());
            continue;
        }

        // Current step
        if( curentStepIndex >= int(r->count()-1) &&
                mCurrentPackage->pool() == s.poolIndex() ) {
            // finished!
            label->setPixmap(mPixOk);
            w->setProperty(RECIPE_STEP_PROPERTY, 3);
        }else if( status == 0 ) {
            label->setPixmap(mPixOkMove);
            w->setProperty(RECIPE_STEP_PROPERTY, 1);
            ui->tableRecipe->selectRow(i);
        }else if( status == 1 && mCurrentPackage->pool() == s.poolIndex() ) {
            label->setPixmap(mPixOkWork);
            w->setProperty(RECIPE_STEP_PROPERTY, 2);
            ui->tableRecipe->selectRow(i);
        }

        if( mCurrentPackage->pool() == s.poolIndex() ) {
            Clock* clock = mLine->pool(s.poolIndex())->clock();
            QLabel* label = reinterpret_cast<QLabel*>( ui->tableRecipe->cellWidget( i, 4 ) );

            QPalette palette = label->palette();
            int overtimeSec = clock->secondsOvertime();

            if( overtimeSec ) {
                 palette.setColor(label->foregroundRole(), Qt::red);
                 label->setText( QString("+%1").arg(Clock::stringFromSec(overtimeSec)) );
            }else {
                palette.setColor(label->foregroundRole(), Qt::black);
                label->setText( clock->toString() );
            }

            label->setPalette(palette);

        }
    }
}


void FormSimple::updatePackageInfoAuto()
{
    if( mLine->isAuto() ) {

        QString strRem = Clock::stringFromSec(gMainWindow->manager()->secondsRemaining());
        Pool* pload = mLine->pool(0);

        if( pload->isFull() &&
                pload->package()->recipe() &&
                pload->package()->recipe()->isValid() &&
                pload->package()->recipe()->isFinished() ) {

             mIsBlinkAutoTime = !mIsBlinkAutoTime;
             if( mIsBlinkAutoTime ) {
                 ui->lcdRemains->display(Clock::stringFromSec(-1));
             }else {
                 ui->lcdRemains->display(strRem);
             }
        }else {
            ui->lcdRemains->display(strRem);
        }

        int impossibleCount = 0;
        for( int i = 0; i < mLine->packagesCount(); i ++ ) {
            Package* p = mLine->package(i);
            if( p->hasRecipe()&& p->recipe()->impossibleStep().isValid() ) {
                impossibleCount++;
            }
        }
        gMainWindow->setImpossiblePacksCount(impossibleCount);

        if( nullptr != mCurrentPackage ) {
            updatePackageInfo( mCurrentPackage );
        }
    }
}


void FormSimple::onPoolClick()
{
    mDlgLock->reset();

    Pool* p = mLine->pool(gMainWindow->selectedPool());

    updatePackageInfo(p->package(), tr("Pool"));

    if( ui->checkAddRemovePackages->isChecked() ) {
        if( p->isEmpty() ) {
            mLine->addPackagePool(p->index());
        } else {
            mLine->removePackagePool(p->index());
        }
    }

    updateBtnAutoFeed();
    updateBtnAutoMove();
}

void FormSimple::onPoolDoubleClick()
{
    mDlgLock->reset();

    if ( mLine->mode() == Line::Mode::Semi )
    {
        if( !ui->checkMovePackage->isChecked()) {
            ui->checkMovePackage->setChecked(true);
        } else {
            ui->checkMovePackage->setChecked(false);
        }
    }
}

void FormSimple::showHelpArrow()
{
    mDlgLock->reset();

    gGuiTools->arrow(ui->btnHelp, 2000);
}


void FormSimple::on_checkMovePackage_toggled(bool checked)
{
    mDlgLock->reset();

    ui->btnSimpleLoad->setEnabled(!checked);
    ui->btnSimplePick->setEnabled(!checked);
    ui->btnSimpleDip->setEnabled(!checked);
    ui->btnSimpleSink->setEnabled(!checked);
    ui->btnSimpleReturn->setEnabled(!checked);

    if( checked )
    {
        if( mLine->pool(gMainWindow->selectedPool())->isEmpty() )
        {
            mPickFromPool = -1;
            gMainWindow->msgError( tr("Source pool is empty!") );
            ui->checkMovePackage->setChecked(false);
            ui->checkSimpleWait->setChecked(false);
            return;
        }
        mPickFromPool = gMainWindow->selectedPool();
        gMainWindow->msgInfo( tr("Now select destination pool...") );
    }
    else
    {
        if( mPickFromPool < 0 ) {
            ui->checkSimpleWait->setChecked(false);
            return;
        }

        if( int(gMainWindow->selectedPool()) == mPickFromPool)
            gMainWindow->msgInfo( tr("Transportation canceled.") );
        else
        if( !mLine->pool(gMainWindow->selectedPool())->isEmpty() )
            gMainWindow->msgError( tr("Destiantion pool is not empty!") );
        else
        {
            if( mLine->mode() == Line::Mode::Auto) {
                if( mLine->pool(mPickFromPool) && mLine->pool(mPickFromPool)->hasRecipe() ) {
                    gMainWindow->msgError( tr("Drum has a recipe and cannot be removed that way.") );
                    ui->checkSimpleWait->setChecked(false);
                    return;
                }
            }

            // TODO: find the best crane for this operation


            if( !mLine->cranePick(gMainWindow->selectedCrane(), mPickFromPool, ui->spinDrySeconds->value()) )
                operationNotAllowed();

            // if loading pool selected
            if( mLine->pool(gMainWindow->selectedPool())->operation() == Pool::Operation::Loading )
            {
                on_btnSimpleReturn_clicked();
                ui->checkSimpleWait->setChecked(false);
                return;
            }

            if( !mLine->craneDrop(gMainWindow->selectedCrane(), gMainWindow->selectedPool()))
                operationNotAllowed();

            ui->checkSimpleWait->setChecked(false);
        }

        mPickFromPool = -1;
    }
}

void FormSimple::on_listTasks_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous)
{
    ui->btnRemoveTask->setEnabled( nullptr != current );
}


void FormSimple::on_btnHelp_clicked()
{
    mDlgLock->reset();

    grabMouse();
    setMouseTracking(true);
    setCursor(QCursor( QPixmap(":/res/cursor_question.png") ));
    gMainWindow->msgInfo( tr("Now click on some button to receive information abot it!"), true, -1);
}

void FormSimple::mousePressEvent(QMouseEvent *event)
{
    mDlgLock->reset();

    if( hasMouseTracking() ) {
        releaseMouse();
        setCursor(Qt::CrossCursor);
        setMouseTracking(false);
        QWidget* widget = childAt(event->pos());
        mHelp->play(widget);
    }
}


void FormSimple::lock(bool is)
{
    mIsLocked = is;
    ui->tabWidget->setEnabled(!is);
    ui->btnStop->setEnabled(!is);
    ui->btnCraneGotoInitial->setEnabled(!is);
}

void FormSimple::closeSimulator()
{
    if( mSimulator ) {
        mSimulator->close();
        mSimulator->waitForFinished(3000);
        delete mSimulator;
        mSimulator = nullptr;
    }
}

void FormSimple::blink(const QColor &col)
{
    if( mIsBlinking ) {
        blinkStop();
    }

    QColor color = GuiTools::colorize(mColorBack, col, 0.6);
    gGuiTools->animBackColor(this, color, 2000 );
    mIsBlinking = true;
}

void FormSimple::blinkStop()
{
    gGuiTools->animBackColorStop(this);
    GuiTools::setBackColor(this, mColorBack);
    mIsBlinking = false;
}

void FormSimple::refreshRecipes()
{
    QFont f = font();
    f.setPointSize(18);
    ui->comboDipSeconds->setFont(f);

    // fill comboRecipe
    ui->comboRecipe->clear();
    ui->comboRecipe->setFont(f);
    QStringList recipies = Recipe::files();
    foreach( QString recipe, recipies) {
        ui->comboRecipe->addItem(recipe);
    }
}

void FormSimple::updateBtnAutoFeed()
{
    Pool* p = mLine->pool(0);

    if( p->operation() != Pool::Operation::Loading ) {
        return;
    }

    if( p->package() ) {

        if( p->package()->recipe() && p->package()->recipe()->isValid() ) {
            if( p->package()->recipe()->isFinished() ) {
                ui->btnAutoFeed->setToolTip( tr("Drum finished!") );
                GuiTools::setPushIcons(ui->btnAutoFeed, "pool_loading_drum_ready.svg.png", "pool_loading_drum_ready.svg.png", 100, 100);
            }else {
                ui->btnAutoFeed->setToolTip( tr("Recipe attached!"));
                GuiTools::setPushIcons(ui->btnAutoFeed, "pool_loading_drum_recipe.svg.png", "pool_loading_drum_recipe.svg.png", 100, 100);
            }
        } else {
            ui->btnAutoFeed->setToolTip( tr("Attach a recipe"));
            GuiTools::setPushIcons(ui->btnAutoFeed, "pool_loading_drum.svg.png", "pool_loading_drum.svg.png", 100, 100);
        }
    } else {
        ui->btnAutoFeed->setToolTip( tr("Waiting for a drum") );
        GuiTools::setPushIcons(ui->btnAutoFeed, "pool_loading.svg.png", "pool_loading.svg.png", 100, 100);
    }

    ui->btnAutoFeed->setEnabled( p->package() );
}

void FormSimple::updateBtnAutoMove()
{
    uint poolIndex = gMainWindow->selectedPool();
    Pool* p = mLine->pool(poolIndex);
    Pool* pload = mLine->pool(0);

    if( p->operation() != Pool::Operation::Loading ) {
        if( p->isFull() ) {
            if( pload->isFull() ) {
                ui->btnAutoMove->setEnabled( false );
            } else {
                ui->btnAutoMove->setEnabled( true );
                GuiTools::setPushIcons(ui->btnAutoMove, "pool_loading_drum_from.svg.png", "pool_loading_drum_from.svg.png", 100, 100);
            }
        } else {
            if( pload->isFull() ) {
                ui->btnAutoMove->setEnabled( true );
                GuiTools::setPushIcons(ui->btnAutoMove, "pool_loading_drum_to.svg.png", "pool_loading_drum_to.svg.png", 100, 100);
            } else {
                ui->btnAutoMove->setEnabled( false );
            }
        }
    } else  {
        ui->btnAutoMove->setEnabled( false );
    }
}

void FormSimple::onAddToPool(uint poolIndex)
{
    Pool* p = mLine->pool(poolIndex);

    if( p->operation() == Pool::Operation::Loading ) {
        ui->btnAutoMove->setEnabled(true);
        ui->btnSimpleReadyIn->setEnabled(false);
        ui->btnSimpleReadyOut->setEnabled(false);
    }

    // Check if recipes can pass
    if( mLine->isAuto()) {
        updateComboRecipe();
    }

    updateBtnAutoFeed();
    updateBtnAutoMove();
}

void FormSimple::onRemoveFromPool(uint poolIndex)
{
    Pool* p = mLine->pool(poolIndex);

    if( p->operation() == Pool::Operation::Loading ) {
        ui->btnAutoMove->setEnabled(false);

        ui->btnSimpleReadyIn->setEnabled(true);
        ui->btnSimpleReadyOut->setEnabled(false);
    }

    // Check if selected in comboRecipe recipe can pass
    if( mLine->isAuto()) {
        updateComboRecipe();
    }

    updateBtnAutoFeed();
    updateBtnAutoMove();
}

void FormSimple::onLockPool(uint poolIndex, bool isLock)
{
    Pool* pool = mLine->pool(poolIndex);

    if( pool->operation() != Pool::Operation::Loading ) {
        return;
    }

    if( isLock ) {
        ui->btnAutoMove->setEnabled(false);

        ui->btnSimpleReadyIn->setEnabled(false);
        ui->btnSimpleReadyOut->setEnabled(false);
    } else {
        ui->btnAutoMove->setEnabled(pool->isFull());

        ui->btnSimpleReadyIn->setEnabled(!pool->isFull());
        ui->btnSimpleReadyOut->setEnabled(pool->isFull());
    }
}

void FormSimple::onRemovePackage(Package *pack)
{
    if( mCurrentPackage == pack) {
        mCurrentPackage = nullptr;
        mCurrentRecipe = nullptr;
    }

    updatePackageInfoAuto();

    if( !mCurrentRecipe ) {
        ui->tableRecipe->clear();
        ui->tableRecipe->setRowCount(0);
        ui->labelRecipe->clear();
    }
}

void FormSimple::on_checkSControlGame_toggled(bool checked)
{
    mDlgLock->reset();
    ui->groupSimSpeed->setVisible(checked);

    if( mIsGameModeToggle ) {
        return;
    }

    QString question = QString("%1" + tr(" the Game mode?") ).arg(checked ? tr("Switch ON") : tr("Switch OFF") );

    if( !gMainWindow->msgQuestion(question) ) {
        mIsGameModeToggle = true;
        ui->checkSControlGame->setChecked(!checked);
        mIsGameModeToggle = false;
        return;
    }

    gMainWindow->enableGameMode(checked);
}



///////////////////////////////////////////////////////////////
/// Add remove package
///

void FormSimple::on_checkAddRemovePackages_pressed()
{
    mDlgLock->reset();

    QTimer::singleShot(BTN_PRESS_TIMEOUT, this, SLOT(onAddRemovePackages()));
    mIsAddRemoveHold = true;
}

void FormSimple::onAddRemovePackages()
{
    if( !ui->checkAddRemovePackages->isDown() || !mIsAddRemoveHold ) {
        return;
    }

    if( !ui->checkAddRemovePackages->isChecked() ) {

        if( !gMainWindow->msgQuestion( tr("Fill the whole line with drums?"))) {
            return;
        }

        for( int i = 0; i < mLine->poolsCount(); i ++) {
            Pool* pool = mLine->pool(i);
            if( pool->isEmpty() ) {
                mLine->addPackagePool(pool->index());
            }
        }
    }else {

        if( !gMainWindow->msgQuestion( tr("Remove ALL the drums from the line?")) ) {
            return;
        }

        for( int i = 0; i < mLine->poolsCount(); i ++) {
            Pool* pool = mLine->pool(i);
            if( !pool->isEmpty() ) {
                mLine->removePackagePool(pool->index());
            }
        }
    }
}

bool FormSimple::event(QEvent *e)
{
    if (e->type() == QEvent::Show) {
        mDlgLock->setPermitted(true);
    } else
    if (e->type() == QEvent::Hide) {
        mDlgLock->setPermitted(false);
    }

    return QWidget::event(e);
}

void FormSimple::on_checkAddRemovePackages_toggled(bool checked)
{
    mDlgLock->reset();

    mIsAddRemoveHold = false;

    ui->btnHelp->setEnabled(!checked);
    ui->radioSControlAuto->setEnabled(!checked);
    ui->radioSControlSemi->setEnabled(!checked);

    if( checked ) {
        gMainWindow->msgInfo( tr("Now click on the Pool/Crane to Remove/Add a drum..."), true, -1);

    } else {
        gGuiTools->animBackColorStop(gMainWindow);
        gMainWindow->msgInfo( tr("Drums editing finished!") );
    }
}

void FormSimple::on_btnAutoFeed_clicked()
{
    Pool* p = mLine->pool(0);

    if( p->isEmpty() || !p->package()->hasRecipe() ) {

        Recipe* r = DialogRecipe::getRecipe(mLine, this, ui->comboRecipe->currentText() );

        if( nullptr != r ) {
            if( p->isEmpty() ) {
                gMainWindow->manager()->addPackage(r);
            } else {
                p->setRecipe(r);
            }
        }
    }else {

        if( p->package()->recipe() &&
            !p->package()->recipe()->isFinished() ) {

            if( !gMainWindow->msgQuestion(QString( tr("The drum with a recipe ") + "%1" + tr(" is not finished. Remove it?") )
                                            .arg(p->package()->recipe()->name())) )  {
                return;
            }
        }
        // first update package info
        updatePackageInfo(nullptr);

        // then remove it, or it will crash
        p->package()->setRecipe(nullptr);
    }

    updateBtnAutoFeed();
}


void FormSimple::on_btnSimpleDip_pressed()
{
    QTimer::singleShot(1000, this, SLOT(onIncrementDipTime()) );
}

void FormSimple::onIncrementDipTime()
{
    if( !ui->btnSimpleDip->isDown() ) {
        return;
    }

    int index = ui->comboDipSeconds->currentIndex() + 1;

    if( index >= ui->comboDipSeconds->count()) {
        index = 0;
    }

    ui->comboDipSeconds->setCurrentIndex(index);

    QTimer::singleShot(1000, this, SLOT(onIncrementDipTime()) );
}

void FormSimple::updateSizes()
{
    GuiTools::tableAutoWidth(ui->tableRecipe);
}
void FormSimple::resizeEvent(QResizeEvent *)
{
    updateSizes();
}

void FormSimple::updateComboRecipe()
{
    QIcon iconYes = QIcon(":/res/ok.png");
    QIcon iconNo = QIcon(":/res/cancel.png");

    for( int i = 0; i < ui->comboRecipe->count(); i ++ ) {

        bool isOk = true;
        Recipe r;
        QString name = ui->comboRecipe->itemText(i);

        Pool* pload = mLine->pool(0);
        if( pload->hasRecipe() ) {
            isOk = false;
        }

        if( isOk ) {
            if( !r.load(name) ) {
                gLog.error(QString( tr("Error loading recipe:") + "%1").arg(name) );
                isOk = false;
            }
        }

        if( isOk ) {
            ui->comboRecipe->setItemIcon(i, iconYes);
        } else {
            ui->comboRecipe->setItemIcon(i, iconNo);
        }
    }
}

void FormSimple::on_checkMagnifier_toggled(bool checked)
{
    mDlgMagnifier->setVisible(checked);
}

void FormSimple::on_comboRecipe_currentIndexChanged(const QString &recipeName)
{
    if( mIsInitialized ) {
        SaveSettings(ss);
        ss.setValue("fsimple/recipe", recipeName );
    }
}

void FormSimple::on_spinDrySeconds_valueChanged(int drySecs)
{
    if( mIsInitialized ) {
        SaveSettings(ss);
        ss.setValue("fsimple/dry_sec", drySecs );
    }
}

void FormSimple::on_btnBlock_clicked()
{
    Pool* p = gMainWindow->selectedPoolPtr();

    QString poolInfo = QString("%1 (%2)").arg(p->index()).arg(p->operationName());

    if( !p->isBlocked() ) {
        if( gMainWindow->msgQuestion( QString( tr("Block pool:") + "%1?").arg(poolInfo)) ) {
            p->block(true);
        }
    }else {
        if( gMainWindow->msgQuestion( QString( tr("Unblock pool:") + "%1?").arg(poolInfo)) ) {
            p->block(false);
        }
    }
}

void FormSimple::on_btnHookRecipe_clicked()
{
    Pool* pool = gMainWindow->selectedPoolPtr();
    if( nullptr == pool) {
        return;
    }

    if( pool->hasRecipe() ) {
        if( !gMainWindow->msgQuestion(QString( tr("Change the recipe?: ") + " %1 %2 - %3" )
                                      .arg(pool->index()).arg(pool->operationName()).arg(pool->package()->recipe()->name())) ) {
            return;
        }
    }

   Recipe* r = DialogRecipe::hookRecipe(mLine, pool, this, ui->comboRecipe->currentText());

   if( r ) {
       pool->continueRecipe(r);
       updatePackageInfoAuto();
   }
}

void FormSimple::on_btnAutoMove_clicked()
{
    Pool* pool = gMainWindow->selectedPoolPtr();

    if( pool->operation() == Pool::Operation::Loading ) {
        return;
    }

    if( pool->isFull()) {

        Package* pack = pool->package();
        if( pack->recipe() && pack->recipe()->isValid() ) {
            if( !gMainWindow->msgQuestion(QString( tr("Remove the drum?:") + "%1 %2 - %3" )
                                          .arg(pool->index()).arg(pool->operationName()).arg(pack->recipe()->name())) ) {
                return;
            }
        }else {
            if( !gMainWindow->msgQuestion(QString( tr("Return the drum into Loading pool?:") + "%1 %2")
                                          .arg(pool->index()).arg(pool->operationName())) ) {
                return;
            }
        }

        gMainWindow->manager()->movePackageToLoading(pool);
    } else {

        Pool* pload = mLine->pool(0);
        Package* pack = pload->package();

        if( pack->recipe() && pack->recipe()->isValid() ) {
            if( !gMainWindow->msgQuestion(QString(tr("Move drum from the pool") + " %1 " + tr("with a recipe") + " %2" + tr("into pool") + " %3 %4 ?")
                                          .arg(pload->operationName()).arg(pack->recipe()->name())
                                          .arg(pool->index()).arg(pool->operationName())) ) {
                return;
            }
        }

        if( !gMainWindow->msgQuestion(QString( tr("Move drum into the pool ") + " %1 %2?")
                                      .arg(pool->index()).arg(pool->operationName())) ) {
            return;
        }

        gMainWindow->manager()->removePackageFromLoading(pool);
    }


}

void FormSimple::on_radioSimSpeed1_toggled(bool checked)
{
    if( checked ) {
        mLine->simSetSpeed(1.0f);
    }
}

void FormSimple::on_radioSimSpeed2_toggled(bool checked)
{
    if( checked ) {
        mLine->simSetSpeed(2.0f);
    }
}

void FormSimple::on_radioSimSpeed3_toggled(bool checked)
{
    if( checked ) {
        mLine->simSetSpeed(3.0f);
    }
}

void FormSimple::on_radioSimSpeed4_toggled(bool checked)
{
    if( checked ) {
        mLine->simSetSpeed(4.0f);
    }
}

void FormSimple::on_radioSimSpeed5_toggled(bool checked)
{
    if( checked ) {
        mLine->simSetSpeed(5.0f);
    }
}

void FormSimple::on_btnPoolCalib_clicked()
{
    Pool* p = gMainWindow->selectedPoolPtr();
    Crane * c= gMainWindow->selectedCranePtr();
    int newDist = static_cast<int>( c->pos().x() );
    int oldDist = static_cast<int>( static_cast<int>(p->distance()) );

    QString poolInfo = QString("%1 (%2)").arg(p->index()).arg(p->operationName());


    if( p != mLine->nearbyPool(c->craneIndex()) ) {
        gMainWindow->msgError( QString( tr("Selected pool is not nearby the crane!") + "(%1)")
                                      .arg(poolInfo) );
        return;
    }

    if( !gMainWindow->msgQuestion( QString( tr("Change pool") + " %1 " + tr("position from") + " %2 mm " + tr("to")  + " %3 mm? (%4)")
                                   .arg(poolInfo)
                                   .arg(oldDist)
                                   .arg(newDist)
                                   .arg(newDist - oldDist)) ) {
        return;
    }

    p->setDistance(newDist);

    LineSettings(s);
    // save all pools
    s.setValue( "line/pools", mLine->poolsCount());

    QString path = QString("pool%1/").arg(p->index());
    s.setValue( path + "dist", newDist );

    gMainWindow->msgInfo(QString( tr("Pool") + " %1 " + tr("distance of") + " %2 mm " + tr("saved!") )
                         .arg(poolInfo).arg(newDist), true );
}

void FormSimple::retranslate()
{
    ui->retranslateUi(this);
}
