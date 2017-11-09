#include "line.h"
#include "crane.h"
#include "pool.h"
#include "task.h"
#include "label.h"
#include "mainwindow.h"
#include "dialogpooltime.h"
#include "ui_mainwindow.h"


void MainWindow::setupControlTab()
{
	ui->groupBoxControlModeAuto->setEnabled(false);
	ui->groupBoxControlSemiAuto->setEnabled(false);
	ui->groupBoxControlManual->setEnabled(false);

	ui->radioControlModeManual->setChecked(true);
}

void MainWindow::checkStartRect()
{
	if( mLine->isAuto() || mLine->isSemiAuto() )
	{
		if( mLine->isReadyForAuto() )
		{
			ui->groupBoxControlManual->setEnabled(false);
			if( CRANES_COUNT > 1 )
				msgInfo("Всички кранове са позиционирани успешно за (полу)автоматичен режим!");
			else
				msgInfo("Крана е позициониран успешно за (полу)автоматичен режим!");
		}
	}
}


void MainWindow::on_btnManualCraneUp_pressed()
{
	mLine->craneMoveV(-1);
}

void MainWindow::on_btnManualCraneUp_released()
{
	mLine->craneMoveV(0);
	checkStartRect();
}

void MainWindow::on_btnManualCraneLeft_pressed()
{
	mLine->craneMoveH(-1);
}

void MainWindow::on_btnManualCraneLeft_released()
{
	mLine->craneMoveH(0);
	checkStartRect();
}

void MainWindow::on_btnManualCraneRight_pressed()
{
	mLine->craneMoveH(1);
}

void MainWindow::on_btnManualCraneRight_released()
{
	mLine->craneMoveH(0);
	checkStartRect();
}

void MainWindow::on_btnManualCraneDown_pressed()
{
	mLine->craneMoveV(1);
}

void MainWindow::on_btnManualCraneDown_released()
{
	mLine->craneMoveV(0);
	checkStartRect();
}

void MainWindow::on_btnInsertProduction_clicked()
{
	if( mLine->addPackage(0) < 0 )
		msgError("Грешка при зареждане на продукция! Свободна ли е ваната за зареждане?");
}

bool MainWindow::isReadyForAutoAndSemi(bool checkMode)
{
	if( checkMode )
	{
		if( mLine->mode() != Line::Mode::Auto && mLine->mode() != Line::Mode::SemiAuto)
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

void MainWindow::updateLabels()
{
	foreach (Label* label, mLabels) {
		label->updateScreenPos();
	}
}


void MainWindow::on_btnManualCranePick_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	if( !mSelectedPool)
	{
		msgError("Няма селектирана вана!");
		return;
	}

	if( !mSelectedPool->package() )
	{
		msgError("Ваната е празна!");
		return;
	}

	if( !mLine->selectedCrane() )
	{
		msgError("Няма селектиран кран!");
		return;
	}

	mLine->cranePick(mSelectedPool->index());
}

void MainWindow::on_btnManualCranePick0_clicked()
{
	if( isReadyForAutoAndSemi() )
		if( !mLine->cranePick(0))
			msgError("Моля първо заредете продукция!");
}


void MainWindow::on_btnManualCraneDrop_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	if( !mSelectedPool)
	{
		msgError("Няма селектирана вана!");
		return;
	}

	if( mSelectedPool->package() )
	{
		msgError("Ваната е пълна!");
		return;
	}

	if( !mLine->selectedCrane() )
	{
		msgError("Няма селектиран кран!");
		return;
	}


	mLine->craneDrop(mSelectedPool->index());
}

void MainWindow::on_btnManualCraneDropick_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	if( !mSelectedPool)
	{
		msgError("Няма селектирана вана!");
		return;
	}

	if( !mLine->selectedCrane() )
	{
		msgError("Няма селектиран кран!");
		return;
	}

	if( mSelectedPool->package() )
	{
		msgError("Ваната е пълна!");
		return;
	}

	if( !mLine->selectedCrane()->package() )
	{
		msgError("Селектираният кран е празен!");
		return;
	}

	mLine->craneDropick(mSelectedPool->index(), 5, 6);
}

void MainWindow::on_btnManualCraneDrop0_clicked()
{
	if( !isReadyForAutoAndSemi() )
		return;

	if( !mLine->selectedCrane() )
	{
		msgError("Няма селектиран кран!");
		return;
	}

	mLine->craneDropret(0);
}


void MainWindow::on_btnManualAddPackage_clicked()
{
	if( !mSelectedPool)
	{
		msgError("Няма селектирана вана!");
		return;
	}

	if( mSelectedPool->package() )
	{
		msgError("Ваната е пълна!");
		return;
	}


	DialogPoolTime d(mSelectedPool->index(), this);
	d.exec();
	mLine->addPackage(mSelectedPool->index(), d.sec());
}

void MainWindow::on_btnManualRemovePackage_clicked()
{
	if( !mSelectedPool)
	{
		msgError("Няма селектирана вана!");
		return;
	}

	if( !mSelectedPool->package() )
	{
		msgError("Ваната е празна!");
		return;
	}

	mLine->removePackage(mSelectedPool->index());
}


void MainWindow::on_btnManualLoadCrane_clicked()
{
	mLine->addPackage(-1);
}


void MainWindow::on_btnManualFreeCrane_clicked()
{
	mLine->removePackage();
}


void MainWindow::addTask(Task* t)
{
	ui->listTasks->addItem(t->makeInfo());
	ui->listTasks->setCurrentRow(0);
}

void MainWindow::onNextTask(Task* current)
{
	if( !current)
		ui->labelTaskCurrent->setText("");
	else
		ui->labelTaskCurrent->setText(current->makeInfo());

	delete ui->listTasks->item(0);
}

void MainWindow::on_btnTaskStopCurrent_clicked()
{
	mLine->craneCancelCurrentTask();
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


void MainWindow::on_radioControlModeManual_toggled(bool checked)
{
	ui->groupBoxControlModeAuto->setEnabled(!checked);
	ui->groupBoxControlSemiAuto->setEnabled(!checked);
	ui->groupBoxControlManual->setEnabled(checked);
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
	ui->groupBoxControlModeAuto->setEnabled(!checked);
	ui->groupBoxControlSemiAuto->setEnabled(checked);
	ui->groupBoxControlManual->setEnabled(!checked);
	if( checked )
	{
		mLine->setMode(Line::Mode::SemiAuto);
		if( !mLine->isReadyForAuto() )
			ui->groupBoxControlManual->setEnabled(true);
	}

	ui->btnLockMode->setEnabled(true);
	ui->widgetControlMode->setEnabled(false);
}

void MainWindow::on_radioControlModeAuto_toggled(bool checked)
{
	ui->groupBoxControlModeAuto->setEnabled(checked);
	ui->groupBoxControlSemiAuto->setEnabled(!checked);
	ui->groupBoxControlManual->setEnabled(!checked);

	if( checked )
	{
		mLine->setMode(Line::Mode::Auto);
		if( !mLine->isReadyForAuto() )
			ui->groupBoxControlManual->setEnabled(true);
	}

	ui->btnLockMode->setEnabled(true);
	ui->widgetControlMode->setEnabled(false);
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
