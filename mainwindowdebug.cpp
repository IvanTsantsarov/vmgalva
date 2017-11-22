#include "mainwindow.h"
#include "line.h"
#include "serial.h"
#include "Controller/Arduino/commands.h"

void MainWindow::on_btnDebugControllerFreeMem_clicked()
{
	mLine->serial()->sendCmd(Cmd::MemFree);
}


void MainWindow::on_btnDebugControllerReconect_clicked()
{
	mLine->serial()->disconnect();
	mLine->serial()->findCorrect();
	if( !mLine->serial()->isOK())
		msgInfo("Controler connected");
	else
		msgError("Controller connection");
}
