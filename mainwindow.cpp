#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "productionline.h"
#include "sceneelement.h"

MainWindow* gMainWindow = nullptr;

MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	ui->mView->setScene(&mScene);
	gMainWindow = this;

	gAnimator.init();

	setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
	showFullScreen();


	mLine = new ProductionLine(&mScene);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
	QMainWindow::resizeEvent(event);
	mScene.setSceneRect( ui->mView->viewport()->rect() );
}

void MainWindow::updateScene()
{
	mScene.update();
}

MainWindow::~MainWindow()
{
	delete ui;
}
