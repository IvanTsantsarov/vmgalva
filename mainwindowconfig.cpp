#include <QDir>

#include "settings.h"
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

	ui->groupBoxLine->setVisible(false);
	ui->groupBoxManif->setVisible(false);
	ui->groupBoxSecurity->setVisible(false);

	// load settings
    LineSettings(s);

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

		p.mAreaStart.setLeft( s.value( QString("crane%1/hmins").arg(i)).toFloat() );
		p.mAreaStart.setRight( s.value( QString("crane%1/hmaxs").arg(i)).toFloat() );
		p.mAreaStart.setBottom( s.value( QString("crane%1/vmaxs").arg(i)).toFloat() );
		p.mAreaStart.setTop( s.value( QString("crane%1/vmins").arg(i)).toFloat() );

		p.mLoadV =  s.value(QString( "crane%1/vload").arg(i)).toFloat();
		p.mEmptyV = s.value(QString( "crane%1/vempty").arg(i)).toFloat();
		p.mDropV = s.value(QString( "crane%1/vdrop").arg(i)).toFloat();
		p.mApprH = s.value( QString( "crane%1/happr").arg(i)).toFloat();

		p.mPoolMin = s.value( QString( "crane%1/pmin").arg(i)).toFloat();
		p.mPoolMax = s.value( QString( "crane%1/pmax").arg(i)).toFloat();

        p.mHoriz.load( &s, QString( "crane%1/horiz").arg(i) );
        p.mVert.load( &s, QString( "crane%1/vert").arg(i) );

		mLine->crane((CraneIndex)i)->setParams(p, mLine->eth());
	}

	// fill pool types
	for( int i = (int)Pool::Operation::None; i < (int)Pool::Operation::Last; i ++ )
	{
		QString str = Pool::mOperationNames[i];
		ui->comboLinePoolOp->addItem(str, i);
		ui->comboManifPoolOperation->addItem(str, i);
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

	ui->comboManifPoolOperation->setVisible(false);
	ui->groupBoxManifStep->setEnabled(false);
	ui->groupBoxManifSteps->setEnabled(false);

	ui->tableConfigManifSteps->setColumnCount(2);
	ui->tableConfigManifSteps->setHorizontalHeaderItem(0, new QTableWidgetItem("Операция"));
	ui->tableConfigManifSteps->setHorizontalHeaderItem(1, new QTableWidgetItem("Престой"));
	ui->tableConfigManifSteps->horizontalHeader()->setStretchLastSection(true);

    for( int i = (int)Device::Type::None + 1; i < (int)Device::Type::Unknown; i ++)
    {
        ui->comboBoxCraneMeasureDeviceH->addItem(QString(Device::name((Device::Type)i)), i);
        ui->comboBoxCraneMeasureDeviceV->addItem(QString(Device::name((Device::Type)i)), i);
    }

    ui->radioCraneSmoothMeasureH->setChecked(true);
    ui->radioCraneDiscretMeasureV->setChecked(true);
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


////////////////////////////// MODE

void MainWindow::on_radioConfigModeManif_toggled(bool checked)
{
	if( checked )
	{
		ui->spinManifPoolIndex->setMaximum(mLine->poolsCount());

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

	p.mAreaStart.setLeft(ui->spinLineCraneStartHorizMin->value());
	p.mAreaStart.setRight(ui->spinLineCraneStartHorizMax->value());
	p.mAreaStart.setBottom(ui->spinLineCraneStartVertMax->value());
	p.mAreaStart.setTop(ui->spinLineCraneStartVertMin->value());

	p.mApprH = ui->spinLineCraneHorizApproach->value();
	p.mLoadV = ui->spinLineCraneVertLoad->value();
	p.mEmptyV = ui->spinLineCraneVertEmpty->value();
	p.mDropV = ui->spinLineCraneVertDrop->value();

	p.mPoolMin = ui->spinLineCranePoolMin->value() - 1;
	p.mPoolMax = ui->spinLineCranePoolMax->value() - 1;

    // Measurment

    // horizontal
    p.mHoriz.mIsSmoothMeasure = ui->radioCraneSmoothMeasureH->isChecked();
    p.mHoriz.mDevice = (Device::Type) ui->comboBoxCraneMeasureDeviceH->currentData().toInt();
    int swCount = ui->listCraneSwitchesH->count();
    p.mHoriz.clearSwitches();
    for( int row = 0; row < swCount; row ++)
    {
        Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(ui->listCraneSwitchesH, row);
        p.mHoriz.mSwitches.append(swp);
    }

    // vertical
    p.mVert.mIsSmoothMeasure = ui->radioCraneSmoothMeasureV->isChecked();
    p.mVert.mDevice = (Device::Type) ui->comboBoxCraneMeasureDeviceV->currentData().toInt();
    swCount = ui->listCraneSwitchesV->count();
    p.mVert.clearSwitches();
    for( int row = 0; row < swCount; row ++)
    {
        Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(ui->listCraneSwitchesV, row);
        p.mVert.mSwitches.append(swp);
    }


    // Inverter Control
    p.mPinDriverMinusH = ui->spinPinDriverMinusH->value();
    p.mPinDriverPlusH = ui->spinPinDriverPlusH->value();
    p.mPinDriverMinusV = ui->spinPinDriverMinusV->value();
    p.mPinDriverPlusV = ui->spinPinDriverPlusV->value();
    p.mPinDriverSlow = ui->spinPinDriverSlow->value();

	mLine->crane(mSelectedCrane)->setParams(p, mLine->eth());
}


void MainWindow::on_btnLineSave_clicked()
{
    LineSettings(s);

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

		s.setValue( QString("crane%1/hmins").arg(index), p.mAreaStart.left());
		s.setValue( QString("crane%1/hmaxs").arg(index), p.mAreaStart.right());
		s.setValue( QString("crane%1/vmaxs").arg(index), p.mAreaStart.bottom());
		s.setValue( QString("crane%1/vmins").arg(index), p.mAreaStart.top());

        s.setValue( QString("crane%1/happr").arg(index), (int)p.mApprH);
        s.setValue( QString("crane%1/vload").arg(index), (int)p.mLoadV);
        s.setValue( QString("crane%1/vempty").arg(index),(int)p.mEmptyV);
        s.setValue( QString("crane%1/vdrop").arg(index), (int)p.mDropV);

		s.setValue( QString("crane%1/pmin").arg(index), p.mPoolMin);
		s.setValue( QString("crane%1/pmax").arg(index), p.mPoolMax);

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

////////////////////////////////////////////////////////////// MANIFACTURE

void MainWindow::on_btnManifSelect_clicked()
{
	DialogManifacture d;
	if( !d.select() )
		return;

	while( d.isNew() && d.name().isEmpty() )
	{
		msgError( "Липсва име на производството");
		if( !d.select() )
			return;
	};


	ui->tableConfigManifSteps->clear();
	ui->tableConfigManifSteps->setRowCount(0);

	if( d.isNew() )
	{
		ui->tableConfigManifSteps->clear();
		mManif->create(d.name());
		msgInfo( QString("Производството '%1' създадено").arg(mManif->name()) );
	}else
	{
		if( !mManif->load(d.name()) )
			msgError("Грешка при зареждането на производството!");
		else
		{
			msgInfo( QString("Производството '%1' заредено (%2 стъпки)").arg(d.name()).arg(mManif->count()) );

			ui->tableConfigManifSteps->setRowCount(mManif->count());
			for( uint i = 0; i < mManif->count(); i ++)
			{
				Manifacture::Step s = mManif->at(i);
				ui->tableConfigManifSteps->setItem( i, 0, new QTableWidgetItem(Pool::operationString(s.operation())) );
				ui->tableConfigManifSteps->setItem( i, 1, new QTableWidgetItem(s.toTime().toString("mm:ss")) );
			}
		}
	}

	ui->groupBoxManif->setTitle(mManif->name());
	ui->groupBoxManifStep->setEnabled(true);
	ui->groupBoxManifSteps->setEnabled(true);
}

void MainWindow::on_radioConfigMainExactPool_toggled(bool checked)
{
	if( !checked)
		return;
	ui->comboManifPoolOperation->hide();
	ui->spinManifPoolIndex->show();
	ui->labelManifStepName->setText("Вана:");
}

void MainWindow::on_radioConfigMainNextFreePool_toggled(bool checked)
{
	if( !checked)
		return;
	ui->comboManifPoolOperation->show();
	ui->spinManifPoolIndex->hide();
	ui->labelManifStepName->setText("Опер.");
}

void MainWindow::on_radioConfigMainPrevFreePool_toggled(bool checked)
{
	if( !checked)
		return;
	ui->comboManifPoolOperation->show();
	ui->spinManifPoolIndex->hide();
	ui->labelManifStepName->setText("Опер.:");
}

void MainWindow::on_btnManifSave_clicked()
{
	if( mManif->name().isEmpty())
	{
		msgError("Няма избрано производство!");
		return;
	}

	if( mManif->count() < 1 )
	{
		msgError("Няма въведени стъпки в производството!");
		return;
	}

	if( Pool::Operation::Loading != mLine->pool( mManif->last().pool() )->operation() )
	{
		msgError("Последната стъпка трябва да бъде във вана за зареждане/освобождаване на продукция!");
		return;
	}

	if( !mManif->save() )
	{
		msgError(QString("Възникна грешка при запазване на производство '%1'!").arg(mManif->name()));
		return;
	}

	msgInfo(QString("Производство %1 запазено успешно!").arg(mManif->name()));
}


void MainWindow::on_btnConfigStepAdd_clicked()
{
	int row = mManif->count();
	ui->tableConfigManifSteps->insertRow(row);

	mManif->add( Manifacture::Step() );

	// create items
	ui->tableConfigManifSteps->setItem(row, 0, new QTableWidgetItem("<празно>") );
	ui->tableConfigManifSteps->setItem(row, 1, new QTableWidgetItem("<празно>") );
	ui->tableConfigManifSteps->selectRow(row);
}

void MainWindow::on_btnConfigStepInsert_clicked()
{
	QList<QTableWidgetItem *> list = ui->tableConfigManifSteps->selectedItems();
	int row = list.count() ? list.first()->row() : mManif->count();
	ui->tableConfigManifSteps->insertRow(row);
	mManif->add( Manifacture::Step(), row );

	// create items
	ui->tableConfigManifSteps->setItem(row, 0, new QTableWidgetItem("<празно>") );
	ui->tableConfigManifSteps->setItem(row, 1, new QTableWidgetItem("<празно>") );
	ui->tableConfigManifSteps->selectRow(row);
}


void MainWindow::on_btnManifStepSave_clicked()
{
	QTime tm = ui->timeManifPoolDuration->time();

	QList<QTableWidgetItem *> list = ui->tableConfigManifSteps->selectedItems();

	if( !list.count())
	{
		msgError("Не е селектирана стъпка!");
		return;
	}

	int poolIndex = ui->spinManifPoolIndex->value()-1;


	Manifacture::Step::Type type = Manifacture::Step::Type::None;
	if( ui->radioConfigMainExactPool->isChecked())
		type = Manifacture::Step::Type::Exact;
	else
	if( ui->radioConfigMainNextFreePool->isChecked())
		type = Manifacture::Step::Type::NextFree;
	else
	if( ui->radioConfigMainPrevFreePool->isChecked())
		type = Manifacture::Step::Type::PrevFree;


	if( Manifacture::Step::Type::Exact == type && Pool::Operation::Loading != mLine->pool(poolIndex)->operation())
	{
		if( !tm.second() && !tm.minute() )
			msgWarning("Не е зададено време за престой!");
	}

	Pool::Operation op = (Pool::Operation)ui->comboManifPoolOperation->currentIndex();

	int row = list.first()->row();
	mManif->at(row) = Manifacture::Step( type,
									op,
									poolIndex,
									tm.second() + tm.minute() * 60);

	// fill table
	ui->tableConfigManifSteps->item(row, 0)->setText(Pool::operationString(op));
	ui->tableConfigManifSteps->item(row, 1)->setText(tm.toString("mm:ss"));
}


void MainWindow::on_btnConfigStepRemove_clicked()
{
	if( mManif->count() < 1)
	{
		msgError("Няма въведени стъпки!");
		return;
	}

	QList<QTableWidgetItem *> list = ui->tableConfigManifSteps->selectedItems();
	if( !list.count())
	{
		msgError("Няма избрана стъпка!");
		return;
	}

	uint row = list.first()->row();

	ui->tableConfigManifSteps->removeRow(row);
	mManif->removeAt(row);
}


void MainWindow::on_tableConfigManifSteps_itemSelectionChanged()
{
	QList<QTableWidgetItem *> list = ui->tableConfigManifSteps->selectedItems();
	if( !list.count() )
		return;

	int row = ui->tableConfigManifSteps->selectedItems().first()->row();
	Manifacture::Step step = mManif->at(row);

	switch( step.type() )
	{
		case Manifacture::Step::Type::None:
		break;
		case Manifacture::Step::Type::Exact:
			ui->radioConfigMainExactPool->setChecked(true);
			ui->spinManifPoolIndex->setValue(step.pool() + 1);
		break;
		case Manifacture::Step::Type::NextFree:
			ui->radioConfigMainNextFreePool->setChecked(true);
			ui->comboManifPoolOperation->setCurrentIndex((uint)step.operation());
		break;
		case Manifacture::Step::Type::PrevFree:
			ui->radioConfigMainPrevFreePool->setChecked(true);
			ui->comboManifPoolOperation->setCurrentIndex((uint)step.operation());
		break;
	}


	ui->timeManifPoolDuration->setTime(step.toTime());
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


void MainWindow::on_radioCraneSmoothMeasureH_toggled(bool checked)
{
    ui->widgetMeasureDiscretteH->setEnabled(!checked);
    ui->labelCraneMeasureDeviceH->setEnabled(checked);
    ui->comboBoxCraneMeasureDeviceH->setEnabled(checked);
}

void MainWindow::on_radioCraneDiscretMeasureV_toggled(bool checked)
{
    ui->widgetMeasureDiscretteV->setEnabled(checked);
    ui->labelCraneMeasureDeviceV->setEnabled(!checked);
    ui->comboBoxCraneMeasureDeviceV->setEnabled(!checked);
}


void MainWindow::on_btnCraneSwAddH_clicked()
{
    Crane::Params::SwitchParams* swp = new Crane::Params::SwitchParams;
    swp->mIsNormalOn = ui->checkCraneSwNormOnH->isChecked();
    swp->mPos = ui->spinCraneSwPosH->value();
    swp->mPin = ui->spinCraneSwPinH->value();

    QListWidgetItem* item = new QListWidgetItem( QString("%1").arg(swp->mPos,2), ui->listCraneSwitchesH );

    GuiTools::setListItemDataPtr(item, swp);
    //ui->listCraneSwitchesH->addItem(item);
    ui->listCraneSwitchesH->setCurrentItem(item);
}

void MainWindow::on_btnCraneSwRemoveH_clicked()
{
    if( !ui->listCraneSwitchesH->currentItem() )
    {
        msgError("Няма селектиран краен изключвател");
        return;
    }

    QListWidgetItem* item = ui->listCraneSwitchesH->currentItem();
    uint row = ui->listCraneSwitchesH->currentRow();
    delete item;
}


void MainWindow::on_btnCraneSwChangeH_clicked()
{
    QListWidgetItem* item = ui->listCraneSwitchesH->currentItem();
    if( !item )
    {
        msgError("Няма селектиран краен изключвател");
        return;
    }

    Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(item);
    swp->mIsNormalOn = ui->checkCraneSwNormOnH->isChecked();
    swp->mPos = ui->spinCraneSwPosH->value();
    swp->mPin = ui->spinCraneSwPinH->value();
    item->setText(QString("%1").arg(swp->mPos,2));
}


void MainWindow::on_listCraneSwitchesH_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous)
{
    Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(current);
    ui->checkCraneSwNormOnH->setChecked(swp->mIsNormalOn);
    ui->spinCraneSwPosH->setValue(swp->mPos);
    ui->spinCraneSwPinH->setValue(swp->mPin);
}
