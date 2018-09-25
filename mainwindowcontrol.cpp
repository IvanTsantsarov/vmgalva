#include "line.h"
#include "crane.h"
#include "pool.h"
#include "task.h"
#include "label.h"
#include "logger.h"
#include "manager.h"
#include "mainwindow.h"
#include "dialogpooltime.h"
#include "dialogmanifacture.h"
#include "ui_mainwindow.h"


void MainWindow::setupControlTab()
{
	ui->groupBoxControlModeAuto->setVisible(false);
	ui->groupBoxControlSemiAuto->setVisible(false);
	ui->groupBoxControlManual->setVisible(true);

	ui->radioControlModeManual->setVisible(true);

	mDlgManifacture = new DialogManifacture(this);
}

bool MainWindow::checkAreaStart()
{
	if( mLine->isAuto() || mLine->isSemiAuto() )
	{
		if( mLine->isReadyForAuto() )
		{
			ui->groupBoxControlManual->setVisible(false);
			if( CRANES_COUNT > 1 )
				msgInfo(QString("Всички манипулатори са позиционирани успешно за %1 режим!").arg(mLine->isSemiAuto() ? "полуавтоматичен" : "автоматичен") );
			else
				msgInfo("Манипулатора е позициониран успешно за (полу)автоматичен режим!");
			return true;
		}
	}

	return false;
}


void MainWindow::on_btnManualCraneUp_pressed()
{
	mLine->craneMoveV(mSelectedCrane, -1);
}

void MainWindow::on_btnManualCraneUp_released()
{
	mLine->craneMoveV(mSelectedCrane, 0);
	checkAreaStart();
}

void MainWindow::on_btnManualCraneLeft_pressed()
{
	mLine->craneMoveH(mSelectedCrane, -1);
}

void MainWindow::on_btnManualCraneLeft_released()
{
	mLine->craneMoveH(mSelectedCrane, 0);
	checkAreaStart();
}

void MainWindow::on_btnManualCraneRight_pressed()
{
	mLine->craneMoveH(mSelectedCrane, 1);
}

void MainWindow::on_btnManualCraneRight_released()
{
	mLine->craneMoveH(mSelectedCrane, 0);
	checkAreaStart();
}

void MainWindow::on_btnManualCraneDown_pressed()
{
	mLine->craneMoveV(mSelectedCrane, 1);
}

void MainWindow::on_btnManualCraneDown_released()
{
	mLine->craneMoveV(mSelectedCrane, 0);
	checkAreaStart();
}

void MainWindow::on_btnInsertProduction_clicked()
{
	if( Line::Mode::Auto == mLine->mode() )
	{
		if( !mDlgManifacture->select(false))
			return;
		mManager->addPackage(mDlgManifacture->object());
		return;
	}

	if( !mLine->addPackage(0) )
		msgError("Грешка при зареждане на продукция! Свободна ли е ваната за зареждане?", true);
}

bool MainWindow::isReadyForAutoAndSemi(bool checkMode)
{
	if( checkMode )
	{
		if( mLine->mode() != Line::Mode::Auto && mLine->mode() != Line::Mode::Semi)
			return false;
	}

	for( uchar i = 0; i < CRANES_COUNT; i ++)
	{
		if( !mLine->isReadyForAuto() )
        {
            msgWarning( QString("Моля първо позиционирайте %1 кран в стартовата позиция!").arg((uchar)CraneIndex::Front == i ? "предният" : "задният" ) );
            return false;
        }
    }
	return true;
}

void MainWindow::on_btnManualCranePick_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	mLine->cranePick(mSelectedCrane, mSelectedPool);
}

void MainWindow::on_btnManualCranePick0_clicked()
{
	if( isReadyForAutoAndSemi() )
		if( !mLine->cranePick(mSelectedCrane, 0))
			msgError("Моля първо заредете продукция!");
}


void MainWindow::on_btnManualCraneDrop_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	mLine->craneDrop(mSelectedCrane, mSelectedPool);
}

void MainWindow::on_btnManualCraneDropick_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	mLine->craneDropick(mSelectedCrane,mSelectedPool, 5, 6);
}

void MainWindow::on_btnManualCraneDrop0_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	mLine->craneDropret(mSelectedCrane, 0);
}


void MainWindow::on_btnManualAddPackage_clicked()
{
	if( mLine->pool(mSelectedPool)->package() )
	{
		msgError("Ваната е пълна!");
		return;
	}


	DialogPoolTime d(mSelectedPool, this);
	d.exec();
	mLine->addPackage(mSelectedPool, "", d.sec()); /// TODO!! Manual production
}

void MainWindow::on_btnManualRemovePackage_clicked()
{
	if( !mLine->pool(mSelectedPool)->package() )
	{
		msgError("Ваната е празна!");
		return;
	}

	mLine->removePackage(mSelectedPool);
}


void MainWindow::on_btnManualLoadCrane_clicked()
{
	mLine->addPackage(mSelectedCrane, ""); /// TODO: set manual manifacture
}


void MainWindow::on_btnManualFreeCrane_clicked()
{
	mLine->removePackage(mSelectedCrane);
}


void MainWindow::addTask(CraneIndex ci, Task* t)
{
	if( ci != mSelectedCrane )
		return;

	ui->listTasks->addItem(t->makeInfo());
	ui->listTasks->setCurrentRow(0);
}

void MainWindow::onNextTask(CraneIndex ci, Task* current)
{
	if( ci != mSelectedCrane )
		return;

	if( !current || !current->isValid() )
		ui->labelTaskCurrent->setText("");
	else
		ui->labelTaskCurrent->setText(current->makeInfo());

	if( ui->listTasks->item(0) )
		delete ui->listTasks->item(0);
}

void MainWindow::on_btnTaskStopCurrent_clicked()
{
	mLine->craneCancelCurrentTask(mSelectedCrane);
}


void MainWindow::onShortcutF1()
{
	on_btnInsertProduction_clicked();
}

void MainWindow::onShortcutF2()
{
	on_btnManualCranePick0_clicked();
}

void MainWindow::onShortcutF3()
{
	on_btnManualCranePick_clicked();
}

void MainWindow::onShortcutF4()
{
	on_btnManualCraneDrop_clicked();
}

void MainWindow::onShortcutF5()
{
	on_btnManualCraneDropick_clicked();
}

void MainWindow::onShortcutF6()
{
	on_btnManualCraneDrop0_clicked();
}
void MainWindow::onShortcutF7(){}
void MainWindow::onShortcutF8(){}
void MainWindow::onShortcutF9(){}
void MainWindow::onShortcutF10(){}
void MainWindow::onShortcutF11(){}

void MainWindow::on_btnControlSemiRemove_clicked()
{
	if( !isReadyForAutoAndSemi())
		return;

	if( !mLine->removePackage(0))
		gLog.error("Ваната за зареждане е празна!", true);
}


void MainWindow::on_btnControlAutoRemove_clicked()
{
	on_btnControlSemiRemove_clicked();
}


void MainWindow::onShortcutF12()
{
	switch(mLine->mode())
	{
		case Line::Mode::Auto: on_btnControlAutoRemove_clicked(); break;
		case Line::Mode::Semi: on_btnControlSemiRemove_clicked(); break;
		case Line::Mode::Manual:
			if( !mLine->removePackage(0))
				gLog.error("Ваната за зареждане е празна!", true);
			break;
	}
}


void MainWindow::on_radioControlModeManual_toggled(bool checked)
{
	ui->groupBoxControlModeAuto->setVisible(!checked);
	ui->groupBoxControlSemiAuto->setVisible(!checked);
	ui->groupBoxControlManual->setVisible(checked);
	if( checked)
	{
		mLine->setMode(Line::Mode::Manual);
		// clear tasks
		ui->labelTaskCurrent->clear();
		ui->listTasks->clear();
	}

	ui->btnLockMode->setEnabled(true);
	ui->widgetControlMode->setEnabled(false);
}

void MainWindow::on_radioControlModeSemiAuto_toggled(bool checked)
{
	ui->groupBoxControlModeAuto->setVisible(!checked);
	ui->groupBoxControlSemiAuto->setVisible(checked);
	ui->groupBoxControlManual->setVisible(!checked);
	if( checked )
	{
		mLine->setMode(Line::Mode::Semi);
		if( !mLine->isReadyForAuto() )
			ui->groupBoxControlManual->setVisible(true);
	}

	ui->btnLockMode->setEnabled(true);
	ui->widgetControlMode->setEnabled(false);

	mLine->update();
	if( !checkAreaStart() )
		msgInfo("Моля, позиционирайте манипулаторите в съответните им стартови зони, докато зоните изчезнат.");
}
void MainWindow::on_radioControlModeAuto_toggled(bool checked)
{
	ui->groupBoxControlModeAuto->setVisible(checked);
	ui->groupBoxControlSemiAuto->setVisible(!checked);
	ui->groupBoxControlManual->setVisible(!checked);

	if( checked )
	{
		mLine->setMode(Line::Mode::Auto);
		if( !mLine->isReadyForAuto() )
			ui->groupBoxControlManual->setVisible(true);
	}

	ui->btnLockMode->setEnabled(true);
	ui->widgetControlMode->setEnabled(false);

	mLine->update();
	if( !checkAreaStart() )
		msgInfo("Моля, позиционирайте манипулаторите в съответните им стартови зони, докато зоните изчезнат.");

	mManager->on(checked);
}

#include "dialogpin.h"
void MainWindow::on_btnLockMode_clicked()
{
	DialogPin dpin("Въведи контролен пин", mPinControl, this);
	if( mPinControl.isEmpty() || dpin.check() )
	{
		ui->btnLockMode->setEnabled(false);
		ui->widgetControlMode->setEnabled(true);
	}else
		msgError("Невалиден пин!");
}
