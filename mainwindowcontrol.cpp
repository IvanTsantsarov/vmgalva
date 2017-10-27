#include "line.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

void MainWindow::on_btnManualCraneUp_pressed()
{
	mLine->craneMoveV(-1);
}

void MainWindow::on_btnManualCraneUp_released()
{
	mLine->craneMoveV(0);
}

void MainWindow::on_btnManualCraneLeft_pressed()
{
	mLine->craneMoveH(-1);
}

void MainWindow::on_btnManualCraneLeft_released()
{
	mLine->craneMoveH(0);
}

void MainWindow::on_btnManualCraneRight_pressed()
{
	mLine->craneMoveH(1);
}

void MainWindow::on_btnManualCraneRight_released()
{
	mLine->craneMoveH(0);
}

void MainWindow::on_btnManualCraneDown_pressed()
{
	mLine->craneMoveV(1);
}

void MainWindow::on_btnManualCraneDown_released()
{
	mLine->craneMoveH(0);
}
