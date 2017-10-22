#include <QThread>
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "line.h"
#include "elementscene.h"

MainWindow* gMainWindow = nullptr;

#define UPDATE_INTERVAL 100
#define ROOM_WIDTH 2214
#define ROOM_HEIGHT 800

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

	ui->viewScene->setMaximumWidth(ROOM_WIDTH);
	ui->viewScene->setMaximumHeight(ROOM_HEIGHT);
	mBackground = mScene.addRect(300, 100, ROOM_WIDTH, ROOM_HEIGHT);
	ui->viewScene->fitInView((QGraphicsItem*)mBackground);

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

//int prev = 0;
void MainWindow::on_sliderZoom_sliderMoved(int position)
{
//	float zoom = (float)(ui->sliderZoom->maximum()- position) / (float)(ui->sliderZoom->maximum() - ui->sliderZoom->minimum());
//	ui->viewScene->setTransform( QTransform::fromScale(zoom, zoom), false);
//	ui->viewScene->scale(zoom, zoom);

	//ui->viewScene->scroll(position-prev < 0 ? 10 : -10 , 0);
	// ui->viewScene->ensureVisible((QGraphicsItem*)mBackground, ROOM_WIDTH - 100, ROOM_WIDTH - 100);
//	prev = position;
}
