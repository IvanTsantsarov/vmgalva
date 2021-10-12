#include <QDir>
#include <QTableWidgetItem>
#include "ui_mainwindow.h"

#include "settings.h"
#include "formmeasure.h"
#include "line.h"
#include "pool.h"
#include "crane.h"
#include "mainwindow.h"
#include "guitools.h"
#include "ethernet.h"
#include "logger.h"
#include "dialogpreview.h"
#include "formsimple.h"
#include "recipe.h"
#include "task.h"

#include "Controller/Arduino/version.h"


void MainWindow::setupConfigTab()
{
	mManif = new Recipe;
    ui->widgetCraneMeasureH->setParams(&mScene, mLine->eth(), mLine, true);
    ui->widgetCraneMeasureV->setParams(&mScene, mLine->eth(), mLine, false);


	// load settings
    LineSettings(s);

	// loading line params
	ui->spinLineLength->setValue( s.value("line/length").toInt() );
	ui->spinLineHeight->setValue( s.value("line/height").toInt() );
	ui->spinLineMinDistPool->setValue( s.value("line/mindistpool").toInt() );
    ui->spinLineMinDistCrane->setValue( s.value("line/mindistcrane").toInt() );
    ui->spinLineMinDistCraneOk->setValue( s.value("line/mindistcraneok").toInt() );
    mLine->setParams(ui->spinLineMinDistCrane->value(), ui->spinLineMinDistCraneOk->value());


    for( uchar i = 0; i < mLine->cranesCount(); i ++ )	{
        mLine->crane((uint8_t)i)->loadSettings(s);
	}

	// fill pool types
    for( int i = 0; i < static_cast<int>(Pool::Operation::Last); i ++ ) {
        QString str = Pool::opName( static_cast<Pool::Operation>(i) );
        ui->comboLinePoolOp->addItem(str, ui->comboLinePoolOp->count());
    }


    // load Pool::Operaion privileges
    int opCount = s.value( "priv/count" ).toInt();

    // load from settings into array
    for( int i = 0; i < opCount; i ++ ) {
        int priv = s.value(QString("priv/op%1").arg(i)).toInt();
        Pool::setOperationPriv(static_cast<Pool::Operation>(i), priv);
    }

    // load from array into table
    opCount = static_cast<int>( Pool::Operation::Last );
    ui->tablePoolsPriv->setRowCount(opCount);
    for( int i = 0; i < opCount; i ++ ) {
        Pool::Operation op = static_cast<Pool::Operation>( i );
        QTableWidgetItem* tableWidget = new QTableWidgetItem(QIcon(Pool::svgName(op)), Pool::opName(op) );
        ui->tablePoolsPriv->setItem(i, 0, tableWidget);

        QSpinBox* spin = new QSpinBox;
        spin->setValue(Pool::opPriv(op));
        ui->tablePoolsPriv->setCellWidget(i, 1, spin );
    }

    QRegularExpression re("[0-9][0-9][0-9][0-9]");
    QRegularExpressionValidator *validator = new QRegularExpressionValidator(re, this);
	ui->editPinUnlockCurrent->setValidator(validator);
	ui->editPinUnlockNew->setValidator(validator);
	ui->editPinConfigCurrrent->setValidator(validator);
	ui->editPinConfigNew->setValidator(validator);

	ui->editPinUnlockCurrent->setEchoMode(QLineEdit::Password);
	ui->editPinUnlockNew->setEchoMode(QLineEdit::Password);
	ui->editPinConfigCurrrent->setEchoMode(QLineEdit::Password);
	ui->editPinConfigNew->setEchoMode(QLineEdit::Password);

    ui->btnConfigUnlock->setVisible(true);
    ui->tabWidgetConfig->setVisible(false);

    Settings::updateList(ui->comboLineRestore);
}


#include "dialogpin.h"
void MainWindow::on_btnConfigUnlock_clicked()
{
    DialogPin dpin( tr("Enter config PIN"), mPinConfig, this);
	if( mPinConfig.isEmpty() || dpin.check() )
	{
        ui->btnConfigUnlock->setVisible(false);
        ui->tabWidgetConfig->setVisible(true);
        ui->tablePoolsPriv->setMaximumWidth( GuiTools::tableAutoWidth(ui->tablePoolsPriv) );
    }else
        msgError( tr("Invalid PIN"));
}


////////////////////////////// LINE
///


void MainWindow::on_btnLineCraneSave_clicked()
{
	Crane::Params p;
	p.mArea.setLeft(ui->spinLineCraneHorizMin->value());
	p.mArea.setRight(ui->spinLineCraneHorizMax->value());
	p.mArea.setBottom(ui->spinLineCraneVertMax->value());
	p.mArea.setTop(ui->spinLineCraneVertMin->value());

	p.mApprH = ui->spinLineCraneHorizApproach->value();
    p.mWidth = ui->spinCraneWidth->value();

    p.mLoadV = ui->spinLineCraneVertLoad->value();
    p.mSqueezV = ui->spinLineCraneVertSqueez->value();
	p.mEmptyV = ui->spinLineCraneVertEmpty->value();
	p.mDropV = ui->spinLineCraneVertDrop->value();

	p.mPoolMin = ui->spinLineCranePoolMin->value() - 1;
	p.mPoolMax = ui->spinLineCranePoolMax->value() - 1;

    // Measurment


    // horizontal
    ui->widgetCraneMeasureH->storeIn(p.mHoriz);
    ui->widgetCraneMeasureV->storeIn(p.mVert);
    // vertical


    // Inverter Control
    p.mPinDriverMinusH = ui->spinPinDriverMinusH->value();
    p.mPinDriverPlusH = ui->spinPinDriverPlusH->value();
    p.mPinDriverMinusV = ui->spinPinDriverMinusV->value();
    p.mPinDriverPlusV = ui->spinPinDriverPlusV->value();
    p.mPinDriverSlow = ui->spinPinDriverSlow->value();


    // set to current crane
    mLine->crane(mSelectedCrane)->setParams(p);

    // send it to controller
    mLine->crane(mSelectedCrane)->sendParams();

    gLog.info("Crane is configured, but the line still not saved!", true);
}

bool MainWindow::saveLine() {
    if( !LineSettingsCopy) {
        gLog.error("Copy of line settings error!");
    }

    LineSettings(s);
    s.setValue("version", VERSION_SETTINGS);

    // save line params
    s.setValue("line/length", ui->spinLineLength->value());
    s.setValue("line/height", ui->spinLineHeight->value());
    s.setValue("line/mindistpool", ui->spinLineMinDistPool->value());
    s.setValue("line/mindistcrane", ui->spinLineMinDistCrane->value());
    s.setValue("line/mindistcraneok", ui->spinLineMinDistCraneOk->value());
    mLine->setParams(ui->spinLineMinDistCrane->value(), ui->spinLineMinDistCraneOk->value());
    s.setValue("line/cranes", mLine->cranesCount() );

    // save crane
    for( uchar index = 0; index < mLine->cranesCount(); index ++)
    {
        Crane* c = mLine->crane((uint8_t)index);
        c->saveSettings(s);
    }

    // save all pools
    s.setValue( "line/pools", mLine->poolsCount());

    for( int i = 0; i < mLine->poolsCount(); i ++ )
    {
        QString path = QString("pool%1/").arg(i);
        s.setValue( path + "dist", (int)mLine->pool(i)->distance());
        s.setValue( path + "operation", (int)mLine->pool(i)->operation());
        s.setValue( path + "offs_v", (int)mLine->pool(i)->offsetV());
    }

    // save operations privileges
    for( int i = 0; i < ui->tablePoolsPriv->rowCount(); i ++ ) {
        Pool::Operation op = static_cast<Pool::Operation>( i );
        QSpinBox* spin = reinterpret_cast<QSpinBox*>( ui->tablePoolsPriv->cellWidget(i, 1) );
        int priv = spin->value();
        Pool::setOperationPriv(op, priv);
        s.setValue( QString("priv/op%1").arg(i), priv );
    }

    s.setValue( "priv/count", ui->tablePoolsPriv->rowCount() );

    if( s.isWritable() )
    {
        s.sync();

        // restart controller if nessecary
        if( mLine->eth()->isConnected()) {
            gLog.info("Line saved! Restarting controller...", true);
            mLine->eth()->sendCmd(Cmd::Restart, 0);
        }else {
            gLog.info( "Line saved!", true );
        }

        Settings::updateList(ui->comboLineRestore);
    }
    else {
        gMainWindow->msgError( QString("Line CANNOT be saved! Is %1 file readonly?").arg(LineSettingsPath) );
        return false;
    }

    return true;
}

void MainWindow::on_btnLineSave_clicked()
{
    saveLine();
}


void MainWindow::on_btnLineRestore_clicked()
{
    QString newFileName = ui->comboLineRestore->currentText();

    if( !msgQuestion(QString(tr("Restore line config from %1?").arg(newFileName)))) {
        return;
    }

    QString src = QString("%1%2").arg(Settings::fullDir()).arg(newFileName);
    QString dst = LineSettingsPath;

    if( !QFile::remove(dst) ) {
        msgError(tr("Line config error remove!"), true);
        return;
    }
    if( !QFile::copy(src, dst) ) {
        msgError(tr("Line config error copy!"), true);
        return;
    }

    msgInfo(tr("Line config restored!"));
}


void MainWindow::on_btnLinePreview_clicked()
{
    QString newFileName = ui->comboLineRestore->currentText();
    QString src = QString("%1%2").arg(Settings::fullDir()).arg(newFileName);

    DialogPreview dlg(src, this);
    dlg.exec();
}


void MainWindow::on_btnLinePoolAdd_clicked()
{
    mLine->selectPool(mLine->addPool(ui->comboLinePoolOp->currentIndex(), ui->spinLinePoolDist->value(), ui->spinLinePoolOffsetV->value()) );
}

void MainWindow::on_btnLinePoolRemove_clicked()
{
	if( !mLine->poolsCount() )
	{
        gMainWindow->msgError("No pools in the line");
		return;
	}

	int index = mLine->selectedPool();
	if( index < 0 )
	{
        gMainWindow->msgError("No selected pool");
		return;
	}

	mLine->removePool(index);
    gMainWindow->msgInfo("Pool removed");

}

void MainWindow::on_btnLinePoolDistCurrent_clicked()
{
    Crane* c = mLine->crane(mSelectedCrane);
    ui->spinLinePoolDist->setValue( (int) c->pos().x() );
    ui->spinLinePoolOffsetV->setValue(  (int) c->pos().y() - (int) c->params().mDropV );
}

void MainWindow::on_btnLinePoolStore_clicked()
{
	Pool* p = mLine->pool(mSelectedPool);
	p->setOperation( (Pool::Operation) ui->comboLinePoolOp->currentIndex() );
	p->setDistance( ui->spinLinePoolDist->value() );
    p->setOffsetV( ui->spinLinePoolOffsetV->value() );
}

////////////////////////////////// SECURITY

void MainWindow::on_btnPinUnlockSave_clicked()
{
	if( ui->editPinUnlockCurrent->text() != mPinControl )
	{
        msgError("Control PIN mismatch!");
		return;
	}

	QString pin = ui->editPinUnlockNew->text();
    LineSettings(s);
	s.setValue("pin/control", pin);
	mPinControl = pin;
    msgInfo("Control PIN changed!");
}

void MainWindow::on_btnPinConfigSave_clicked()
{
	if( ui->editPinConfigCurrrent->text() != mPinConfig )
	{
        msgError("Config PIN mismatch!");
		return;
	}

	QString pin = ui->editPinConfigNew->text();
    LineSettings(s);
	s.setValue("pin/config", pin);
	mPinConfig = pin;
    msgInfo("Config PIN mismatch!");
}



void MainWindow::on_btnLinePoolCraneUp_clicked()
{
    mLine->crane(mSelectedCrane)->pathGotoV(TASK_ID_CONFIG, 0);
}

void MainWindow::on_btnLinePoolCraneHMinus_pressed()
{
    mLine->craneMoveH(mSelectedCrane, -1);
}

void MainWindow::on_btnLinePoolCraneHMinus_released()
{
    mLine->craneMoveH(mSelectedCrane, 0);
}

void MainWindow::on_btnLinePoolCraneHPlus_pressed()
{
    mLine->craneMoveH(mSelectedCrane, +1);
}

void MainWindow::on_btnLinePoolCraneHPlus_released()
{
    mLine->craneMoveH(mSelectedCrane, 0);
}

void MainWindow::on_checHelpArrow_stateChanged(int arg1)
{
    saveSettings();
}



void MainWindow::on_btnCraneAdd_clicked()
{
    if( !msgQuestion( QString("Add %1th crane?").arg(mLine->cranesCount() + 1)) ) {
        return;
    }

    mLine->addCrane();
    mSelectedCrane = mLine->cranesCount()-1;
    mLine->crane(mSelectedCrane)->markSelected();
    mFormSimple->addCrane(mSelectedCrane);
    onCraneSelection();
}

void MainWindow::on_btnCraneRemove_clicked()
{
    if( mLine->cranesCount() < 2) {
        msgError(tr("You cann`t delete the last crane!"));
        return;
    }

    if( !msgQuestion( QString("Remove Crane %1 ?").arg(mSelectedCrane)) ) {
        return;
    }

    uint8_t newSelection = mSelectedCrane;

    mFormSimple->removeCrane(mSelectedCrane);

    if( 0 == newSelection )
        newSelection ++;
    else
        newSelection --;

    if( mLine->cranesCount() > newSelection) {
        mLine->crane(newSelection)->markSelected();
    }

    if( mLine->cranesCount() > mSelectedCrane ) {
        mLine->removeCrane(mSelectedCrane);
        mSelectedCrane = newSelection;
        onCraneSelection();
        msgInfo(tr("Crane removed! Save line to complete..."), true);
    }
}

void MainWindow::on_btnCranePrev_clicked()
{
    if( !mLine->cranesCount()) {
        msgError("No cranes!");
        return;
    }

    int selectedCrane = mSelectedCrane;

    if( selectedCrane == 0 ) {
        selectedCrane = mLine->cranesCount() - 1;
    }else {
        selectedCrane --;
    }

    selectCrane(selectedCrane);
}


void MainWindow::on_btnCraneNext_clicked()
{
    if( !mLine->cranesCount()) {
        msgError("No cranes!");
        return;
    }

    int selectedCrane = mSelectedCrane;

    if( selectedCrane == (mLine->cranesCount() - 1) ) {
        selectedCrane = 0;
    }else {
        selectedCrane ++;
    }

    selectCrane(selectedCrane);
}

void MainWindow::on_btnLineCraneSaveAll_clicked()
{
    saveLine();
}

void MainWindow::on_btnLineCraneReset_clicked()
{
    if( !msgQuestion( QString("Reset selected crane %1?").arg(mSelectedCrane)) ) {
        return;
    }

    Crane* c = mLine->crane(mSelectedCrane);
    if( nullptr == c) {
        return;
    }

    LineSettings(s);
    c->loadSettings(s);
    onCraneSelection();
}

void MainWindow::on_btnLineDiff_clicked()
{
    DialogPreview dlg(this);
    QString txt; // TODO: call diff here
    dlg.setText(txt);
    dlg.exec();
}
