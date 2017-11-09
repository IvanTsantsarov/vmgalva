#include <QThread>
#include <QMessageBox>
#include <QShortcut>
#include <QGraphicsSimpleTextItem>
#include <QFontDatabase>

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "scenemarker.h"
#include "controlelement.h"
#include "line.h"
#include "pool.h"
#include "svg.h"
#include "label.h"

MainWindow* gMainWindow = nullptr;

#define UPDATE_INTERVAL 10
#define UPDATE_INTERVAL_SERIAL_SETUP 2000
#define WINDOW_SIZE_X 1600
#define WINDOW_SIZE_Y 900

#define SCENE_SCALE_FIT_W 0.6f
#define SCENE_SCALE_FIT_H 1.6f

MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	int id = QFontDatabase::addApplicationFont(":/res/font.ttf");
	QString family = QFontDatabase::applicationFontFamilies(id).at(0);
	QFont font(family);
	font.setLetterSpacing(QFont::PercentageSpacing, 108.0f);
	font.setStretch(80);

	// ui->viewScene->setFont(font);

	QApplication::setFont(font);
	font.setPixelSize(12);

	ui->setupUi(this);
	gMainWindow = this;
	ui->viewScene->setFont(font);


	font.setPixelSize(30);
	mMessageLabel = new Label(&mScene, font);


	// set font

	setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
	// showFullScreen();
	setGeometry(0, 0, WINDOW_SIZE_X, WINDOW_SIZE_Y);

	QSettings s(SETTINGS_LINE_PATH);
	float w = s.value("line/length").toInt();
	float h = s.value("line/height").toInt();

	mPinConfig = s.value("pin/config").toString();
	mPinControl = s.value("pin/control").toString();

	// setup scene
	ui->viewScene->setScene(&mScene);
	ui->viewScene->scale(SCENE_SCALE_FIT_H, SCENE_SCALE_FIT_H);
	ui->viewScene->setAlignment(Qt::AlignLeft | Qt::AlignTop);
	mScene.setSceneRect(0, 0, w, h);
	mBackground = mScene.addRect(0, 0, w, h);
	mFloor = mScene.addRect( 0, h, w, 5, Qt::NoPen, QBrush(Qt::BDiagPattern));


	ui->viewScene->setOptimizationFlags(QGraphicsView::DontAdjustForAntialiasing);
	ui->viewScene->setRenderHint(QPainter::Antialiasing, true);
	ui->viewScene->setRenderHint(QPainter::TextAntialiasing, true);
	ui->viewScene->setRenderHint(QPainter::SmoothPixmapTransform, false);
	ui->viewScene->setRenderHint(QPainter::HighQualityAntialiasing, true);


	// create line
	mLine = new Line(&mScene, w, h, s.value("line/mindistpool").toFloat(),
		s.value( "crane/hmin").toFloat(),
		s.value( "crane/hmax").toFloat(),
		s.value( "crane/vmin").toFloat(),
		s.value( "crane/vmax").toFloat(),
		s.value( "crane/vload").toFloat(),
		s.value( "crane/vempty").toFloat(),
		s.value( "crane/vdrop").toFloat(),
		s.value( "crane/happr").toFloat() );


	// load all pools
	int count = s.value( "crane/pools").toInt();

	for( int i = 0; i < count; i ++ )
	{
		QString path = QString("pool%1/").arg(i);
		mLine->addPool( s.value(path + "operation").toInt(), s.value(path + "dist").toFloat() );
	}

	// setup timers
	connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdate()) );
	mTimer.start(UPDATE_INTERVAL);
	mTime.start();

	connect(&mTimerUpdateSerial, SIGNAL(timeout()), this, SLOT(onUpdateSerialSetup()) );
	mTimerUpdateSerial.start(UPDATE_INTERVAL_SERIAL_SETUP);

	mMarker = new SceneMarker;

	// setup tabs
	setupConfigTab();
	setupControlTab();


	// shoortcuts
	QShortcut *shortcutF1 = new QShortcut(QKeySequence("F1"), this);
	QShortcut *shortcutF2 = new QShortcut(QKeySequence("F2"), this);
	QShortcut *shortcutF3 = new QShortcut(QKeySequence("F3"), this);
	QShortcut *shortcutF4 = new QShortcut(QKeySequence("F4"), this);
	QShortcut *shortcutF5 = new QShortcut(QKeySequence("F5"), this);
	QShortcut *shortcutF6 = new QShortcut(QKeySequence("F6"), this);
	QShortcut *shortcutF7 = new QShortcut(QKeySequence("F7"), this);
	QShortcut *shortcutF8 = new QShortcut(QKeySequence("F8"), this);
	QShortcut *shortcutF9 = new QShortcut(QKeySequence("F9"), this);
	QObject::connect(shortcutF1, SIGNAL(activated()), this, SLOT(onShortcutF1()));
	QObject::connect(shortcutF2, SIGNAL(activated()), this, SLOT(onShortcutF2()));
	QObject::connect(shortcutF3, SIGNAL(activated()), this, SLOT(onShortcutF3()));
	QObject::connect(shortcutF4, SIGNAL(activated()), this, SLOT(onShortcutF4()));
	QObject::connect(shortcutF5, SIGNAL(activated()), this, SLOT(onShortcutF5()));
	QObject::connect(shortcutF6, SIGNAL(activated()), this, SLOT(onShortcutF6()));
	QObject::connect(shortcutF7, SIGNAL(activated()), this, SLOT(onShortcutF7()));
	QObject::connect(shortcutF8, SIGNAL(activated()), this, SLOT(onShortcutF8()));
	QObject::connect(shortcutF9, SIGNAL(activated()), this, SLOT(onShortcutF9()));

	// dissable window until is connected
	setEnabled(false);
	mLine->updateSerialSetup();

	//set company logo
	QLabel* logo = new QLabel();
	logo->setPixmap(QPixmap(":/res/logo_small.png"));
	statusBar()->addPermanentWidget(logo);
}

void MainWindow::onConnected()
{
	setEnabled(true);
	ui->checkBoxControlSim->setChecked(true);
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
	if( stayOnScreen )
	{
		SceneMarker* marker = new SceneMarker;
		marker->update(p, ui->viewScene);
		mMarkers.append(marker);
	}else
		mMarker->update(p, ui->viewScene);
}

void MainWindow::msgInfo(const QString& msg, const QString& title)
{
	QMessageBox::information(this, title.isEmpty() ? "Информация" : title, msg, "Разбрах");
}

void MainWindow::msgError(const QString& msg, const QString& title)
{
	QMessageBox::critical(this, title.isEmpty() ? "Грешка!" : title, msg, "Разбрах");
}

void MainWindow::msgWarning(const QString& msg, const QString& title)
{
	mMessageLabel->setText(msg);
	// QMessageBox::warning(this, title.isEmpty() ? "Внимание!" : title, msg, "Разбрах" );
}

bool MainWindow::msgQuestion(const QString& msg)
{
	return QMessageBox::Ok == QMessageBox::question(this, "Въпрос:", msg, "Потвърждавам", "Отказ" );
}

uint MainWindow::msec()
{
	return (uint) mTime.elapsed() * mLine->simSpeed();
}

void MainWindow::ensureVisible(QRectF r, bool isCrane)
{
	if( isCrane && !ui->checkControlCraneEnsureVisible->isChecked())
		return;
	ui->viewScene->ensureVisible(r);
}


void MainWindow::updateScene()
{
	mScene.update();
}

void MainWindow::onSceneMouseMove(QMouseEvent* mouseEvent)
{
	if( mouseEvent->button() == Qt::RightButton)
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
			if( e->isCrane())
			{
				mSelectedPool = nullptr;
				mLine->selectCrane((CraneIndex)e->index());
			}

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
			if( mMarker)
				delete mMarker;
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

void MainWindow::on_btnClearMarkers_clicked()
{
	foreach (SceneMarker* marker, mMarkers) {
		delete marker;
	}
	mMarkers.clear();
}


SceneView::SceneView(QWidget*& widget) :
	QGraphicsView(widget){ }

void SceneView::scrollContentsBy ( int dx, int dy )
{
	QGraphicsView::scrollContentsBy( dx, dy );
	// if( g_main_window) g_main_window->updateBackgroundPosition() ;
	gMainWindow->updateLabels();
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



void MainWindow::on_radioZoomH_toggled(bool checked)
{
	if( !checked)
		return;

	ui->sliderZoom->setEnabled(false);
	ui->viewScene->resetTransform();
	ui->viewScene->scale(SCENE_SCALE_FIT_H, SCENE_SCALE_FIT_H);
}

void MainWindow::on_readioZoomW_toggled(bool checked)
{
	if( !checked)
		return;

	ui->sliderZoom->setEnabled(false);
	ui->viewScene->resetTransform();
	ui->viewScene->scale(SCENE_SCALE_FIT_W, SCENE_SCALE_FIT_W);
}

void MainWindow::on_radioZoomBoth_toggled(bool checked)
{
	if( !checked)
		return;

	ui->sliderZoom->setEnabled(false);
	ui->viewScene->resetTransform();
	ui->viewScene->scale(SCENE_SCALE_FIT_W, SCENE_SCALE_FIT_H);
}

void MainWindow::on_radioZoomFree_toggled(bool checked)
{
	if( !checked)
		return;

	ui->sliderZoom->setEnabled(true);
	ui->viewScene->resetTransform();
	float s = SCENE_SCALE_FIT_W + (float)ui->sliderZoom->value() / ui->sliderZoom->maximum() * (SCENE_SCALE_FIT_H - SCENE_SCALE_FIT_W);
	ui->viewScene->scale(s, s);
}

void MainWindow::on_sliderZoom_sliderMoved(int position)
{
	ui->viewScene->resetTransform();
	float s = SCENE_SCALE_FIT_W + (float)position / ui->sliderZoom->maximum() * (SCENE_SCALE_FIT_H - SCENE_SCALE_FIT_W);
	ui->viewScene->scale(s, s);
}

void MainWindow::on_checkBoxControlSim_toggled(bool checked)
{
	mLine->simEnable(checked);
	if( checked)
		on_sliderControlSimSpeed_valueChanged(ui->sliderControlSimSpeed->value());
}

void MainWindow::on_sliderControlSimSpeed_valueChanged(int value)
{
	float k = (float)value / ((float)ui->sliderControlSimSpeed->maximum() * 0.2f);
	mLine->simSetSpeed(k);
	setStatus( QString("Simulation speed:%1").arg(k, 1, 'g', 2) );
}

void MainWindow::on_tabWidget_currentChanged(int )
{
	ui->btnConfigUnlock->setEnabled(true);
	ui->widgetConfigMode->setEnabled(false);

	ui->radioConfigModeLine->setChecked(false);
	ui->radioConfigModeManif->setChecked(false);
	ui->radioConfigModeSecurity->setChecked(false);

	ui->groupBoxLine->setEnabled(false);
	ui->groupBoxManif->setEnabled(false);
	ui->groupBoxSecurity->setEnabled(false);
}

