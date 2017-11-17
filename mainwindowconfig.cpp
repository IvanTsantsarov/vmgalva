
#include <QSettings>
#include <QDir>
#include "line.h"
#include "pool.h"
#include "crane.h"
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


	for( uchar i = 0; i < CRANES_COUNT; i ++ )
	{
		// load crane
		Crane::Params p;

		p.mArea.setLeft( s.value( QString("crane%1/hmin").arg(i)).toFloat() );
		p.mArea.setRight( s.value( QString("crane%1/hmax").arg(i)).toFloat() );
		p.mArea.setBottom( s.value( QString("crane%1/vmax").arg(i)).toFloat() );
		p.mArea.setTop( s.value( QString("crane%1/vmin").arg(i)).toFloat() );

		p.mLoadV =  s.value(QString( "crane%1/vload").arg(i)).toFloat();
		p.mEmptyV = s.value(QString( "crane%1/vempty").arg(i)).toFloat();
		p.mDropV = s.value(QString( "crane%1/vdrop").arg(i)).toFloat();
		p.mApprH = s.value( QString( "crane%1/happr").arg(i)).toFloat();

		mLine->crane((CraneIndex)i)->setParams(p);
	}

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


void MainWindow::on_tabWidget_currentChanged(int tab)
{
	ui->btnConfigUnlock->setEnabled(true);
	ui->widgetConfigMode->setEnabled(false);

	ui->radioConfigModeLine->setChecked(false);
	ui->radioConfigModeManif->setChecked(false);
	ui->radioConfigModeSecurity->setChecked(false);

	ui->groupBoxLine->setVisible(false);
	ui->groupBoxManif->setVisible(false);
	ui->groupBoxSecurity->setVisible(false);

	if( !tab )
	{
		for( uchar i = 0; i < CRANES_COUNT; i++)
			mLine->crane((CraneIndex)i)->showArea(false);
	}else
	{
		mLine->craneSelected()->showArea(true);
	}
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
///


void MainWindow::on_btnLineCraneSave_clicked()
{
	Crane::Params p;
	p.mArea.setLeft(ui->spinLineCraneHorizMin->value());
	p.mArea.setRight(ui->spinLineCraneHorizMax->value());
	p.mArea.setBottom(ui->spinLineCraneVertMax->value());
	p.mArea.setTop(ui->spinLineCraneVertMin->value());

	p.mApprH = ui->spinLineCraneHorizApproach->value();
	p.mLoadV = ui->spinLineCraneVertLoad->value();
	p.mEmptyV = ui->spinLineCraneVertEmpty->value();
	p.mDropV = ui->spinLineCraneVertDrop->value();

	mLine->craneSelected()->setParams(p);
}


void MainWindow::on_btnLineSave_clicked()
{
	QSettings s(SETTINGS_LINE_PATH);

	// save line params
	s.setValue("line/length", ui->spinLineLength->value());
	s.setValue("line/height", ui->spinLineHeight->value());
	s.setValue("line/mindistpool", ui->spinLineMinDistPool->value());

	// save crane
	for( uchar index = 0; index < CRANES_COUNT; index ++)
	{
		Crane* c = mLine->crane((CraneIndex)index);
		Crane::Params p = c->params();

		s.setValue( QString("crane%1/hmin").arg(index), p.mArea.left());
		s.setValue( QString("crane%1/hmax").arg(index), p.mArea.right());
		s.setValue( QString("crane%1/vmax").arg(index), p.mArea.bottom());
		s.setValue( QString("crane%1/vmin").arg(index), p.mArea.top());

		s.setValue( QString("crane%1/happr").arg(index), p.mApprH);
		s.setValue( QString("crane%1/vload").arg(index), p.mLoadV);
		s.setValue( QString("crane%1/vempty").arg(index), p.mEmptyV);
		s.setValue( QString("crane%1/vdrop").arg(index), p.mDropV);
	}

	// save all pools
	s.setValue( "line/pools", mLine->poolsCount());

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
