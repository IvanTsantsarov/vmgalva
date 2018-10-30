#include <QDir>

#include "settings.h"
#include "formmeasure.h"
#include "line.h"
#include "pool.h"
#include "crane.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "guitools.h"

#include "manifacture.h"
#include "dialogmanifacture.h"
#include "task.h"

void MainWindow::setupConfigTab()
{
	mManif = new Manifacture;
    ui->widgetCraneMeasureH->setScene(&mScene);
    ui->widgetCraneMeasureV->setScene(&mScene);


	// load settings
    LineSettings(s);

	// loading line params
	ui->spinLineLength->setValue( s.value("line/length").toInt() );
	ui->spinLineHeight->setValue( s.value("line/height").toInt() );
	ui->spinLineMinDistPool->setValue( s.value("line/mindistpool").toInt() );


    for( uchar i = 0; i < mLine->cranesCount(); i ++ )
	{
		// load crane
		Crane::Params p;

		p.mArea.setLeft( s.value( QString("crane%1/hmin").arg(i)).toFloat() );
		p.mArea.setRight( s.value( QString("crane%1/hmax").arg(i)).toFloat() );
		p.mArea.setBottom( s.value( QString("crane%1/vmax").arg(i)).toFloat() );
		p.mArea.setTop( s.value( QString("crane%1/vmin").arg(i)).toFloat() );

		p.mAreaStart.setLeft( s.value( QString("crane%1/hmins").arg(i)).toFloat() );
		p.mAreaStart.setRight( s.value( QString("crane%1/hmaxs").arg(i)).toFloat() );
		p.mAreaStart.setBottom( s.value( QString("crane%1/vmaxs").arg(i)).toFloat() );
		p.mAreaStart.setTop( s.value( QString("crane%1/vmins").arg(i)).toFloat() );

		p.mLoadV =  s.value(QString( "crane%1/vload").arg(i)).toFloat();
        p.mSqueezV =  s.value(QString( "crane%1/vsqueez").arg(i)).toFloat();
		p.mEmptyV = s.value(QString( "crane%1/vempty").arg(i)).toFloat();
		p.mDropV = s.value(QString( "crane%1/vdrop").arg(i)).toFloat();
		p.mApprH = s.value( QString( "crane%1/happr").arg(i)).toFloat();

		p.mPoolMin = s.value( QString( "crane%1/pmin").arg(i)).toFloat();
		p.mPoolMax = s.value( QString( "crane%1/pmax").arg(i)).toFloat();

        p.mHoriz.load( &s, QString( "crane%1/horiz").arg(i), &mScene );
        p.mVert.load( &s, QString( "crane%1/vert").arg(i), &mScene );

        p.mPinDriverMinusH =   (uint8_t)s.value( QString("crane%1/pinminh").arg( i)).toInt();
        p.mPinDriverPlusH =    (uint8_t)s.value( QString("crane%1/pinplush").arg(i)).toInt();
        p.mPinDriverMinusV =   (uint8_t)s.value( QString("crane%1/pinminv").arg( i)).toInt();
        p.mPinDriverPlusV =    (uint8_t)s.value( QString("crane%1/pinplusv").arg(i)).toInt();
        p.mPinDriverSlow =     (uint8_t)s.value( QString("crane%1/pinslow").arg( i)).toInt();

        mLine->crane((CraneIndex)i)->setParams(p);
	}

	// fill pool types
	for( int i = (int)Pool::Operation::None; i < (int)Pool::Operation::Last; i ++ )
	{
		QString str = Pool::mOperationNames[i];
		ui->comboLinePoolOp->addItem(str, i);
	}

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

    ui->btnConfigUnlock->setVisible(true);
    ui->tabWidgetConfig->setVisible(false);

}


#include "dialogpin.h"
void MainWindow::on_btnConfigUnlock_clicked()
{
	DialogPin dpin("Въведи конфигураторски пин", mPinConfig, this);
	if( mPinConfig.isEmpty() || dpin.check() )
	{
        ui->btnConfigUnlock->setVisible(false);
        ui->tabWidgetConfig->setVisible(true);
    }else
		msgError("Невалиден пин!");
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

	p.mAreaStart.setLeft(ui->spinLineCraneStartHorizMin->value());
	p.mAreaStart.setRight(ui->spinLineCraneStartHorizMax->value());
	p.mAreaStart.setBottom(ui->spinLineCraneStartVertMax->value());
	p.mAreaStart.setTop(ui->spinLineCraneStartVertMin->value());

	p.mApprH = ui->spinLineCraneHorizApproach->value();

    p.mLoadV = ui->spinLineCraneVertLoad->value();
    p.mSqueezV = ui->spinLineCraneVertSqueez->value();
	p.mEmptyV = ui->spinLineCraneVertEmpty->value();
	p.mDropV = ui->spinLineCraneVertDrop->value();

	p.mPoolMin = ui->spinLineCranePoolMin->value() - 1;
	p.mPoolMax = ui->spinLineCranePoolMax->value() - 1;

    // Measurment


    // horizontal
    ui->widgetCraneMeasureH->save(p.mHoriz);
    ui->widgetCraneMeasureV->save(p.mVert);
    // vertical


    // Inverter Control
    p.mPinDriverMinusH = ui->spinPinDriverMinusH->value();
    p.mPinDriverPlusH = ui->spinPinDriverPlusH->value();
    p.mPinDriverMinusV = ui->spinPinDriverMinusV->value();
    p.mPinDriverPlusV = ui->spinPinDriverPlusV->value();
    p.mPinDriverSlow = ui->spinPinDriverSlow->value();

    mLine->crane(mSelectedCrane)->setParams(p);

    setStatus("Manipulator is configured, but the line still not saved!");
}


void MainWindow::on_btnLineSave_clicked()
{
    LineSettings(s);

	// save line params
	s.setValue("line/length", ui->spinLineLength->value());
	s.setValue("line/height", ui->spinLineHeight->value());
	s.setValue("line/mindistpool", ui->spinLineMinDistPool->value());

	// save crane
    for( uchar index = 0; index < mLine->cranesCount(); index ++)
	{
		Crane* c = mLine->crane((CraneIndex)index);
		Crane::Params p = c->params();

		s.setValue( QString("crane%1/hmin").arg(index), p.mArea.left());
		s.setValue( QString("crane%1/hmax").arg(index), p.mArea.right());
		s.setValue( QString("crane%1/vmax").arg(index), p.mArea.bottom());
		s.setValue( QString("crane%1/vmin").arg(index), p.mArea.top());

		s.setValue( QString("crane%1/hmins").arg(index), p.mAreaStart.left());
		s.setValue( QString("crane%1/hmaxs").arg(index), p.mAreaStart.right());
		s.setValue( QString("crane%1/vmaxs").arg(index), p.mAreaStart.bottom());
		s.setValue( QString("crane%1/vmins").arg(index), p.mAreaStart.top());

        s.setValue( QString("crane%1/happr").arg(index), (int)p.mApprH);
        s.setValue( QString("crane%1/vload").arg(index), (int)p.mLoadV);
        s.setValue( QString("crane%1/vsqueez").arg(index), (int)p.mSqueezV);
        s.setValue( QString("crane%1/vempty").arg(index),(int)p.mEmptyV);
        s.setValue( QString("crane%1/vdrop").arg(index), (int)p.mDropV);

		s.setValue( QString("crane%1/pmin").arg(index), p.mPoolMin);
		s.setValue( QString("crane%1/pmax").arg(index), p.mPoolMax);

        s.setValue( QString("crane%1/pinminh").arg(index), p.mPinDriverMinusH);
        s.setValue( QString("crane%1/pinplush").arg(index), p.mPinDriverPlusH);
        s.setValue( QString("crane%1/pinminv").arg(index), p.mPinDriverMinusV);
        s.setValue( QString("crane%1/pinplusv").arg(index), p.mPinDriverPlusV);
        s.setValue( QString("crane%1/pinslow").arg(index), p.mPinDriverSlow);

        p.mHoriz.save( &s, QString("crane%1/horiz").arg(index));
        p.mVert.save( &s, QString("crane%1/vert").arg(index));
	}

	// save all pools
	s.setValue( "line/pools", mLine->poolsCount());

	for( uint i = 0; i < mLine->poolsCount(); i ++ )
	{
		QString path = QString("pool%1/").arg(i);
        s.setValue( path + "dist", (int)mLine->pool(i)->distance());
		s.setValue( path + "operation", (int)mLine->pool(i)->operation());
	}

	if( s.isWritable() )
	{
		s.sync();
		gMainWindow->msgInfo("Линията е запазена успешно!");
	}
	else
		gMainWindow->msgError("Линията не може да бъде запазена!");

    setStatus("Line saved!");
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
	ui->spinLinePoolDist->setValue( (int) mLine->cranePos(mSelectedCrane).x() );
}

void MainWindow::on_btnLinePoolStore_clicked()
{
	Pool* p = mLine->pool(mSelectedPool);
	p->setOperation( (Pool::Operation) ui->comboLinePoolOp->currentIndex() );
	p->setDistance( ui->spinLinePoolDist->value() );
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
    LineSettings(s);
	s.setValue("pin/control", pin);
	mPinControl = pin;
	msgInfo("Контролният пин е сменен успешно!");
}

void MainWindow::on_btnPinConfigSave_clicked()
{
	if( ui->editPinConfigCurrrent->text() != mPinConfig )
	{
		msgError("Текущият конфигураторски пин не съвпада!");
		return;
	}

	QString pin = ui->editPinConfigNew->text();
    LineSettings(s);
	s.setValue("pin/config", pin);
	mPinConfig = pin;
	msgInfo("Конфигураторският пин е сменен успешно!");
}



void MainWindow::on_btnLinePoolCraneUp_clicked()
{
    mLine->crane(mSelectedCrane)->pathGotoV(0);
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
