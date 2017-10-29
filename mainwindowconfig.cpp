
#include <QSettings>
#include <QDir>
#include "line.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

void MainWindow::setupConfigTab()
{
	ui->groupBoxLine->setEnabled(false);
	ui->groupBoxManif->setEnabled(false);
	ui->groupBoxSecurity->setEnabled(false);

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

	mLine->mCraneParams.mArea = QRectF( QPointF(ui->spinLineCraneHorizMin->value(),ui->spinLineCraneVertMin->value()),
										QPointF(ui->spinLineCraneHorizMax->value(),ui->spinLineCraneVertMax->value()) );

	mLine->mCraneParams.mDropV = ui->spinLineCraneVertDrop->value();
	mLine->mCraneParams.mEmptyV = ui->spinLineCraneVertEmpty->value();
	mLine->mCraneParams.mLoadV = ui->spinLineCraneVertLoad->value();
	mLine->mCraneParams.mApprH = ui->spinLineCraneHorizApproach->value();


	// load all pools
	int count = s.value( "crane/pools").toInt();

	for( int i = 0; i < count; i ++ )
	{
		QString path = QString("pool%1/").arg(i);
		mLine->addPool( (Pool::Operation) s.value(path + "operation").toInt(), s.value(path + "dist").toFloat() );
	}

	// fill pool types
	for( int i = Pool::Operation::None; i < Pool::Operation::Last; i ++ )
	{
		QString str = Pool::mOperationNames[i];
		ui->comboLinePoolOp->addItem(str);
	}
}


////////////////////////////// MODE

void MainWindow::on_radioConfigModeManif_toggled(bool checked)
{
	if( checked )
	{
		ui->groupBoxManif->setEnabled(true);
		ui->groupBoxLine->setEnabled(false);
		ui->groupBoxSecurity->setEnabled(false);
	}
}

void MainWindow::on_radioConfigModeLine_toggled(bool checked)
{
	if( checked )
	{
		ui->groupBoxManif->setEnabled(false);
		ui->groupBoxLine->setEnabled(true);
		ui->groupBoxSecurity->setEnabled(false);
	}
}

void MainWindow::on_radioConfigManifSecurity_toggled(bool checked)
{
	if( checked )
	{
		ui->groupBoxManif->setEnabled(false);
		ui->groupBoxLine->setEnabled(false);
		ui->groupBoxSecurity->setEnabled(true);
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
		s.setValue( path + "operation", mLine->pool(i)->operation());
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
	mLine->selectPool(mLine->addPool((Pool::Operation)ui->comboLinePoolOp->currentIndex(), ui->spinLinePoolDist->value()));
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


