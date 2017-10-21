#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "productionline.h"


MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	ui->mView->setScene(&mScene);

	setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
	showFullScreen();


	mLine = new ProductionLine(&mScene);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
	QMainWindow::resizeEvent(event);
	mScene.setSceneRect( ui->mView->viewport()->rect() );
}

MainWindow::~MainWindow()
{
	delete ui;
}
