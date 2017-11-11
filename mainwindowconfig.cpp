
#include <QSettings>
#include <QDir>
#include "line.h"
#include "pool.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"


#include "task.h"
void MainWindow::setupConfigTab()
{
	ui->groupBoxLine->setVisible(false);
	ui->groupBoxManif->setVisible(false);
	ui->groupBoxSecurity->setVisible(false);

	// load settings
	QSettings s(SETTINGS_LINE_PATH);

	// loading line params
	ui->spinLineLength->setValue( s.value("line/length").toInt() );
	ui->spinLineHeight->setValue( s.value("line/height").toInt() );
	ui->spinLineMinDistPool->setValue( s.value("line/mindistpool").toInt() );

	// load crane
	ui->spinLineCraneHorizMin->setValue( s.value( "crane/hmin").toFloat() );
	ui->spinLineCraneHorizMax->setValue( s.value( "crane/hmax").toFloat() );
	ui->spinLineCraneVertMax->setValue( s.value( "crane/vmax").toFloat() );
	ui->spinLineCraneVertMin->setValue( s.value( "crane/vmin").toFloat() );

	ui->spinLineCraneVertLoad->setValue( s.value( "crane/vload").toFloat() );
	ui->spinLineCraneVertEmpty->setValue( s.value( "crane/vempty").toFloat() );
	ui->spinLineCraneVertDrop->setValue( s.value( "crane/vdrop").toFloat() );
	ui->spinLineCraneHorizApproach->setValue( s.value( "crane/happr").toFloat() );

	// fill pool types
	for( int i = (int)Pool::Operation::None; i < (int)Pool::Operation::Last; i ++ )
	{
		QString str = Pool::mOperationNames[i];
		ui->comboLinePoolOp->addItem(str);
	}


	mLine->initCranesStartRect();


	QRegExp re("[0-9][0-9][0-9][0-9]");
	QRegExpValidator *validator = new QRegExpValidator(re, this);
	ui->editPinUnlockCurrent->setValidator(validator);
	ui->editPinUnlockNew->setValidator(validator);
	ui->editPinConfigCurrrent->setValidator(validator);
	ui->editPinConfigNew->setValidator(validator);

	ui->editPinUnlockCurrent->setEchoMode(QLineEdit::Password);
	ui->editPinUnlockNew->setEchoMode(QLineEdit::Password);
	ui->editPinConfigCurrrent->setEchoMode(QLineEdit::Password);
	ui->editPinConfigNew->setEchoMode(QLineEdit::Password);
}


#include "dialogpin.h"
void MainWindow::on_btnConfigUnlock_clicked()
{
	DialogPin dpin("Въведи конфигураторски пин", mPinConfig, this);
	if( mPinConfig.isEmpty() || dpin.check() )
	{
		ui->btnConfigUnlock->setEnabled(false);
		ui->widgetConfigMode->setEnabled(true);
	}else
		msgError("Невалиден пин!");
}


void MainWindow::on_tabWidget_currentChanged(int )
{
	ui->btnConfigUnlock->setEnabled(true);
	ui->widgetConfigMode->setEnabled(false);

	ui->radioConfigModeLine->setChecked(false);
	ui->radioConfigModeManif->setChecked(false);
	ui->radioConfigModeSecurity->setChecked(false);

	ui->groupBoxLine->setVisible(false);
	ui->groupBoxManif->setVisible(false);
	ui->groupBoxSecurity->setVisible(false);
}


////////////////////////////// MODE

void MainWindow::on_radioConfigModeManif_toggled(bool checked)
{
	if( checked )
	{
		ui->groupBoxManif->setVisible(true);
		ui->groupBoxLine->setVisible(false);
		ui->groupBoxSecurity->setVisible(false);
	}
}

void MainWindow::on_radioConfigModeLine_toggled(bool checked)
{
	if( checked )
	{
		ui->groupBoxManif->setVisible(false);
		ui->groupBoxLine->setVisible(true);
		ui->groupBoxSecurity->setVisible(false);
	}
}

void MainWindow::on_radioConfigModeSecurity_toggled(bool checked)
{
	if( checked )
	{
		ui->groupBoxManif->setVisible(false);
		ui->groupBoxLine->setVisible(false);
		ui->groupBoxSecurity->setVisible(true);
	}
}


////////////////////////////// LINE

void MainWindow::on_btnLineSave_clicked()
{
	QSettings s(SETTINGS_LINE_PATH);

	// save line params
	s.setValue("line/length", ui->spinLineLength->value());
	s.setValue("line/height", ui->spinLineHeight->value());
	s.setValue("line/mindistpool", ui->spinLineMinDistPool->value());

	// save crane
	s.setValue( "crane/hmin", ui->spinLineCraneHorizMin->value());
	s.setValue( "crane/hmax", ui->spinLineCraneHorizMax->value());
	s.setValue( "crane/vmax", ui->spinLineCraneVertMax->value());
	s.setValue( "crane/vmin", ui->spinLineCraneVertMin->value());

	s.setValue( "crane/happr", ui->spinLineCraneHorizApproach->value());
	s.setValue( "crane/vload", ui->spinLineCraneVertLoad->value());
	s.setValue( "crane/vempty", ui->spinLineCraneVertEmpty->value());
	s.setValue( "crane/vdrop", ui->spinLineCraneVertDrop->value());

	// save all pools
	s.setValue( "crane/pools", mLine->poolsCount());

	for( int i = 0; i < mLine->poolsCount(); i ++ )
	{
		QString path = QString("pool%1/").arg(i);
		s.setValue( path + "dist", mLine->pool(i)->distance());
		s.setValue( path + "operation", (int)mLine->pool(i)->operation());
	}

	if( s.isWritable() )
	{
		s.sync();
		gMainWindow->msgInfo("Линията е запазена успешно!");
	}
	else
		gMainWindow->msgError("Линията не може да бъде запазена!");
}

void MainWindow::on_btnLinePoolAdd_clicked()
{
	mLine->selectPool(mLine->addPool(ui->comboLinePoolOp->currentIndex(), ui->spinLinePoolDist->value()));
}

void MainWindow::on_btnLinePoolRemove_clicked()
{
	if( !mLine->poolsCount() )
	{
		gMainWindow->msgError("В поточната линия няма дообавени вани.");
		return;
	}

	int index = mLine->selectedPool();
	if( index < 0 )
	{
		gMainWindow->msgError("Няма селектирана вана.");
		return;
	}

	mLine->removePool(index);
	gMainWindow->msgInfo("Ваната премахната успешно.");

}

void MainWindow::on_btnLinePoolDistCurrent_clicked()
{
	ui->spinLinePoolDist->setValue( (int) mLine->cranePos().x() );
}

void MainWindow::on_btnLinePoolStore_clicked()
{
	if( mSelectedPool )
	{
		mSelectedPool->setOperation( (Pool::Operation) ui->comboLinePoolOp->currentIndex() );
		mSelectedPool->setDistance( ui->spinLinePoolDist->value() );
	}
}

////////////////////////////// MANIF

void MainWindow::on_comboManifName_activated(const QString &arg1)
{

}

void MainWindow::on_btnManifSave_clicked()
{

}

void MainWindow::on_btnManifPoolSave_clicked()
{

}


////////////////////////////////// SECURITY

void MainWindow::on_btnPinUnlockSave_clicked()
{
	if( ui->editPinUnlockCurrent->text() != mPinControl )
	{
		msgError("Текущият контролен пин не съвпада!");
		return;
	}

	QString pin = ui->editPinUnlockNew->text();
	QSettings s(SETTINGS_LINE_PATH);
	s.setValue("pin/control", pin);
	mPinControl = pin;
	msgInfo("Контролният пин е сменен успешно!");
}

void MainWindow::on_btnPinConfigSave_clicked()
{
	if( ui->editPinConfigCurrrent->text() != mPinControl )
	{
		msgError("Текущият конфигураторски пин не съвпада!");
		return;
	}

	QString pin = ui->editPinConfigNew->text();
	QSettings s(SETTINGS_LINE_PATH);
	s.setValue("pin/config", pin);
	mPinConfig = pin;
	msgInfo("Конфигураторският пин е сменен успешно!");
}
