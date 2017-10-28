#include <QThread>
#include <QMessageBox>
#include <QGraphicsSimpleTextItem>

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "controlelement.h"
#include "line.h"
#include "svg.h"

MainWindow* gMainWindow = nullptr;

#define UPDATE_INTERVAL 100
#define UPDATE_INTERVAL_SERIAL_SETUP 4000

#define MARKER_SIZE 10
#define MARKER_SIZE_HALF (MARKER_SIZE/2)
#define SCENE_SCALE 1.5


MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	gMainWindow = this;

	setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
	// showFullScreen();

	QSettings s(SETTINGS_LINE_PATH);
	float w = s.value("line/length").toInt();
	float h = s.value("line/height").toInt();

	// setup scene
	ui->viewScene->setScene(&mScene);
	ui->viewScene->scale(SCENE_SCALE, SCENE_SCALE);
	ui->viewScene->setAlignment(Qt::AlignLeft | Qt::AlignTop);
	mScene.setSceneRect(0, 0, w, h);
	mScene.addRect(0, 0, w, h);

	// create line
	mLine = new Line(&mScene, w, h, s.value("line/mindistpool").toFloat());

	// setup timers
	connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdate()) );
	mTimer.start(UPDATE_INTERVAL);
	mTime.start();

	connect(&mTimerUpdateSerial, SIGNAL(timeout()), this, SLOT(onUpdateSerialSetup()) );
	mTimerUpdateSerial.start(UPDATE_INTERVAL_SERIAL_SETUP);

	// setup tabs
	setupConfigTab();
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
	QMainWindow::resizeEvent(event);
}

void MainWindow::output(QString str)
{
	ui->editSerial->append(str);
	ui->editSerial->append("\n");
}

void MainWindow::registerElementScene(Svg* se)
{
	mElementScenes.append(se);
}

void MainWindow::unregisterElementScene(Svg* se)
{
	mElementScenes.removeOne(se);
}

void MainWindow::setStatus(QString str, int msec)
{
	statusBar()->showMessage(str, msec);
}

void MainWindow::setMarker(QPoint p, bool stayOnScreen)
{
	QPointF ps = pointToScene(p);

	mMarker.del();

	QString text = QString("%1x%2").arg((int)ps.x()).arg((int)ps.y());
	mMarker.t = mScene.addSimpleText(text);
	mMarker.hl = mScene.addLine( ps.x() - MARKER_SIZE_HALF, ps.y(), ps.x() + MARKER_SIZE_HALF, ps.y() );
	mMarker.vl = mScene.addLine( ps.x(), ps.y() - MARKER_SIZE_HALF, ps.x(), ps.y()+ MARKER_SIZE_HALF );

	QFont f = mMarker.t->font();
	f.setPixelSize(12 * (1.0f / SCENE_SCALE));

	QFontMetrics fm(f);
	mMarker.t->setFont(f);
	int w = fm.width(text);
	int h = fm.height();

	QPoint c = ui->viewScene->rect().center();
	int ox = p.x() < c.x() ? h : -w;
	int oy = p.y() < c.y() ? 0 : -h;
	mMarker.t->setPos( ps + QPointF(ox, oy) );

	if( stayOnScreen )
	{
		mMarkers.append(mMarker);
		mMarker.null();
	}
}

void MainWindow::msgInfo(const QString& msg)
{
	QMessageBox::information(this, APPLICATION_NAME, msg);
}

void MainWindow::msgError(const QString& msg)
{
	QMessageBox::critical(this, APPLICATION_NAME, msg);
}

bool MainWindow::msgQuestion(const QString& msg)
{
	return QMessageBox::Ok == QMessageBox::question(this, APPLICATION_NAME, msg, QMessageBox::Ok | QMessageBox::Cancel);
}

uint MainWindow::msec()
{
	return (uint) mTime.elapsed();
}

void MainWindow::updateScene()
{
	mScene.update();
}

void MainWindow::onSceneMouseMove(QMouseEvent* mouseEvent)
{
	setMarker(mouseEvent->pos());
	ControlElement::onMouseMove( pointToScene(mouseEvent->pos()) );
}

void MainWindow::onSceneMousePress(QMouseEvent* mouseEvent)
{
	QPoint p = mouseEvent->pos();
	if( mouseEvent->button() == Qt::MiddleButton )
		setMarker(p, true);

	if( mouseEvent->button() == Qt::LeftButton )
	{
		ControlElement* e = ControlElement::onMousePress( pointToScene(mouseEvent->pos()) );
		if( e )
		{
			if( e->isPool() )
			{
				mSelectedPool = (Pool*)e;
				ui->spinLinePoolDist->setValue( mSelectedPool->distance() );
				ui->comboLinePoolOp->setCurrentIndex( (int)mSelectedPool->operation() );
				ui->groupBoxLinePool->setTitle( QString("Вана %1").arg(mSelectedPool->index() + 1) );
			}else
				mSelectedPool = nullptr;
		}
	}
}

QPointF MainWindow::pointToScene(const QPoint& fromWindow)
{
	return ui->viewScene->mapToScene(fromWindow);
}

QPoint MainWindow::pointToWindow(const QPointF& fromScene)
{
	return ui->viewScene->mapFromScene(fromScene);
}


bool MainWindow::event(QEvent* e)
{
	switch( e->type() )
	{
		case QEvent::Close:
		case QEvent::Quit:
			mMarker.del();
#ifdef QT_DEBUG
		//setStatus("Closing application is forbidden!");
		//return true;
#endif
		break;
		default:
		break;
	}

	return QMainWindow::event(e);
}

int MainWindow::elapsed()
{
	return mTime.elapsed();
}

void MainWindow::onUpdate()
{
	if( mLine )
		mLine->update();

	foreach (Svg* se, mElementScenes)
		se->update();

	updateScene();
}

void MainWindow::onUpdateSerialSetup()
{
	mLine->updateSerialSetup();
}

MainWindow::~MainWindow()
{
	delete ui;
}

void SceneMarker::del()
{
	if(t) delete t;
	if(hl) delete hl;
	if(vl) delete vl;
	null();
}


void MainWindow::on_btnClearMarkers_clicked()
{
	mMarkers.clear();
}


SceneView::SceneView(QWidget*& widget) :
	QGraphicsView(widget){ }

void SceneView::scrollContentsBy ( int dx, int dy )
{
	QGraphicsView::scrollContentsBy( dx, dy );
	// if( g_main_window) g_main_window->updateBackgroundPosition() ;
}

void SceneView::mouseMoveEvent ( QMouseEvent * event )
{
	gMainWindow->onSceneMouseMove(event);
	QGraphicsView::mouseMoveEvent(event);
}

void SceneView::mousePressEvent(QMouseEvent* event)
{
	gMainWindow->onSceneMousePress(event);
}

void MainWindow::on_btnManualCranePick_clicked()
{
	if( !mSelectedPool)
		return;

	mLine->cranePick(mSelectedPool->index());
}
