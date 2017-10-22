#include <QThread>
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "line.h"
#include "elementscene.h"

MainWindow* gMainWindow = nullptr;

#define UPDATE_INTERVAL 100

MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{

	ui->setupUi(this);
	ui->viewScene->setScene(&mScene);
	gMainWindow = this;


	setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
	showFullScreen();


	mLine = new Line(&mScene, 500);

	connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdate()) );

	mTimer.start(UPDATE_INTERVAL);
	mTime.start();


	QThread::msleep(1000);


}

void MainWindow::resizeEvent(QResizeEvent* event)
{
	QMainWindow::resizeEvent(event);
	mScene.setSceneRect( ui->viewScene->viewport()->rect() );
}

void MainWindow::registerElementScene(ElementScene* se)
{
	mElementScenes.append(se);
}

void MainWindow::updateScene()
{
	mScene.update();
}

int MainWindow::elapsed()
{
	return mTime.elapsed();
}

void MainWindow::onUpdate()
{
	foreach (ElementScene* se, mElementScenes)
		se->update();

	updateScene();
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::on_btnPoolAdd_clicked()
{
	mLine->selectPool(mLine->addPool());
}

void MainWindow::on_sliderZoom_sliderMoved(int position)
{
	float zoom = (float)(ui->sliderZoom->maximum()- position) / (float)(ui->sliderZoom->maximum() - ui->sliderZoom->minimum());
	ui->viewScene->setTransform( QTransform::fromScale(zoom, zoom), false);
	ui->viewScene->scale(zoom, zoom);
}
