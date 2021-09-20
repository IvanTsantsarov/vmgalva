#include <QMessageBox>
#include <QScrollBar>
#include <QShortcut>
#include <QGraphicsSimpleTextItem>
#include <QFontDatabase>
#include <QDesktopWidget>
#include <QDir>
#include <QToolTip>


#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "macros.h"
#include "scenemarker.h"
#include "controlelement.h"
#include "line.h"
#include "pool.h"
#include "svg.h"
#include "label.h"
#include "crane.h"
#include "ethernet.h"
#include "os.h"
#include "settings.h"
#include "manager.h"
#include "common.h"
#include "dialoglock.h"

#include "formsimple.h"
#include "guitools.h"
#include "formbattery.h"

#include "Controller/Arduino/version.h"
#include "dialogconnecting.h"

#include "dialogserialspy.h"



MainWindow* gMainWindow = nullptr;

#define UPDATE_INTERVAL 10
#define UPDATE_INTERVAL_SERIAL_SETUP 2000
#define UPDATE_INTERVAL_MANAGER 1000

#define APPLICATION_TAB_HEIGHT 320

#define UPDATE_BATTERIES_INTERVAL 2000

#define BATTERY_LEVEL_ALARM 0.1f

#define DOUBLE_CLICK_INTERVAL 400
#define VERSION_FILE "version"

ScreenRes gScreenRes[SCREEN_RES_MAX] =
{
    ScreenRes( 1024, 768, 0.0f, 0.0f ),
    ScreenRes( 1366, 768, 0.0f, 0.0f ),
    ScreenRes( 1280, 800, 0.0f, 0.0f ),
    ScreenRes( 1280, 1024, 0.0f, 0.0f ),
    ScreenRes( 1600, 900, 0.0f, 0.0f ),
    ScreenRes( 1920, 1080, 0.0f, 0.0f )
};

#define APPLICATION_FONT_SIZE 10
//1366x768
#define SCENE_FONT_SIZE 200

#define MESSAGE_TIMEOUT_PER_CHAR 80
#define MESSAGE_FADEOUT 400

#define COLOR_INFO QColor(37, 174, 136)
#define COLOR_ERROR QColor(215, 90, 74)
#define COLOR_WARNING QColor(239, 206, 74)

MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
    gMainWindow = this;    
    gGuiTools = new GuiTools;
    mDlgConnecting = new DialogConnecting(this);
    mDlgConnecting->show();
    gGuiTools->setup();

    QList<const QTouchDevice *> touchDevices =  QTouchDevice::devices();

    int touchDevicesCount = touchDevices.count();
    mIsTouchscreen = touchDevicesCount > 0;

    foreach(const QTouchDevice * touchDev, touchDevices) {
        if( QTouchDevice::TouchScreen == touchDev->type() ) {
            mIsMultitouchScreen = true;
            break;
        }
    }


	int id = QFontDatabase::addApplicationFont(":/res/font.ttf");
	QString family = QFontDatabase::applicationFontFamilies(id).at(0);
	QFont font(family);
    font.setLetterSpacing(QFont::PercentageSpacing, 108.0);
    font.setStretch(80);
    font.setPointSize(APPLICATION_FONT_SIZE);

	// ui->viewScene->setFont(font);


	QApplication::setFont(font);
    ui->setupUi(this);

    setupStatusBar(font);

    font.setPixelSize(SCENE_FONT_SIZE);
    ui->viewScene->setFont(font);
    mScene.setFont(font);

	// set font

    gOS.init();

    // show error message
    if( !QFile::exists(LineSettingsPath))
    {
        QString msg = QString( tr("Config file not exists") + "! (%1/%2)").arg(QDir::currentPath()).arg(SETTINGS_LINE_PATH);
        QMessageBox::critical(this, tr("Error"), msg);
    }



    LineSettings(s);

    int versionSettings = s.value("line/version").toInt();

    if( VERSION_SETTINGS != versionSettings) {
        msgWarning( QString(tr("Current settings version %1 differs from %2!"))
                    .arg(VERSION_SETTINGS)
                    .arg(versionSettings), false );
    }

    qreal w = s.value("line/length").toInt();
    qreal h = s.value("line/height").toInt();
	mPinConfig = s.value("pin/config").toString();
	mPinControl = s.value("pin/control").toString();

	// setup scene
	ui->viewScene->setScene(&mScene);

	ui->viewScene->setAlignment(Qt::AlignLeft | Qt::AlignTop);
	mScene.setSceneRect(0, 0, w, h);
	mBackground = mScene.addRect(0, 0, w, h);

    mFloor = mScene.addRect( 0, h, w, 200, Qt::NoPen, QBrush(QColor(230, 255, 230)));

	ui->viewScene->setOptimizationFlags(QGraphicsView::DontAdjustForAntialiasing);
	ui->viewScene->setRenderHint(QPainter::Antialiasing, true);
	ui->viewScene->setRenderHint(QPainter::TextAntialiasing, true);
	ui->viewScene->setRenderHint(QPainter::SmoothPixmapTransform, false);
	ui->viewScene->setRenderHint(QPainter::HighQualityAntialiasing, true);
    ui->viewScene->setSceneSize(w, h);

    uint8_t countCranes = s.value( "line/cranes").toInt();
    if( countCranes < 1 ) {
        QMessageBox::critical(this, tr("Config"), tr("No cranes defined!"));
    }

	// create line
    mLine = new Line(countCranes, &mScene, w, h, s.value("line/mindistpool").toFloat());

    // add all cranes
    for( uint8_t i = 0; i < countCranes; i ++)
    {
        mLine->addCrane();
    }
    msgInfo( QString(tr("Added %1 cranes")).arg(countCranes) );


	// load all pools
    int countPools = s.value( "line/pools").toInt();
    if( countPools < 1 ) {
        QMessageBox::critical(this, tr("Config"), tr("No pools defined!"));
    }


    for( int i = 0; i < countPools; i ++ )
	{
		QString path = QString("pool%1/").arg(i);
        mLine->addPool( s.value(path + "operation").toUInt(), s.value(path + "dist").toFloat(), s.value(path + "offs_v").toFloat() );
	}
    msgInfo( QString(tr("Added %1 pools")).arg(countPools) );

	// create line manager
	mManager = new Manager(mLine);

	// setup timers
	connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdate()) );
	mTimer.start(UPDATE_INTERVAL);
	mTime.start();

	connect(&mTimerUpdateSerial, SIGNAL(timeout()), this, SLOT(onUpdateSerialSetup()) );
	mTimerUpdateSerial.start(UPDATE_INTERVAL_SERIAL_SETUP);

	connect(&mTimerManager, SIGNAL(timeout()), this, SLOT(onUpdateManager()) );
	mTimerManager.start(UPDATE_INTERVAL_MANAGER);


	mMarker = new SceneMarker;

	// setup tabs
	setupConfigTab();
	setupDebugTab();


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
	QShortcut *shortcutF10 = new QShortcut(QKeySequence("F10"), this);
	QShortcut *shortcutF11 = new QShortcut(QKeySequence("F11"), this);
	QShortcut *shortcutF12 = new QShortcut(QKeySequence("F12"), this);
	QObject::connect(shortcutF1, SIGNAL(activated()), this, SLOT(onShortcutF1()));
	QObject::connect(shortcutF2, SIGNAL(activated()), this, SLOT(onShortcutF2()));
	QObject::connect(shortcutF3, SIGNAL(activated()), this, SLOT(onShortcutF3()));
	QObject::connect(shortcutF4, SIGNAL(activated()), this, SLOT(onShortcutF4()));
	QObject::connect(shortcutF5, SIGNAL(activated()), this, SLOT(onShortcutF5()));
	QObject::connect(shortcutF6, SIGNAL(activated()), this, SLOT(onShortcutF6()));
	QObject::connect(shortcutF7, SIGNAL(activated()), this, SLOT(onShortcutF7()));
	QObject::connect(shortcutF8, SIGNAL(activated()), this, SLOT(onShortcutF8()));
	QObject::connect(shortcutF9, SIGNAL(activated()), this, SLOT(onShortcutF9()));
	QObject::connect(shortcutF10, SIGNAL(activated()), this, SLOT(onShortcutF10()));
	QObject::connect(shortcutF11, SIGNAL(activated()), this, SLOT(onShortcutF11()));
	QObject::connect(shortcutF12, SIGNAL(activated()), this, SLOT(onShortcutF12()));


	// create simple controls form
    mFormSimple = new FormSimple(mLine, this);
	ui->horizontalLayoutControls->addWidget(mFormSimple);
    mFormSimple->lock(true);


    // Some bug in qt ui
    ui->widgetConfig->setMinimumHeight(APPLICATION_TAB_HEIGHT);
    ui->widgetConfig->setMaximumHeight(APPLICATION_TAB_HEIGHT);


    mLine->stateLoad();

    setWindowTitle( fullNameString() );

    if( !mTranslators[0].load(":/res/tran/en") ) {
        msgError( tr("Error loading EN translator!") );
    }

    if( !mTranslators[1].load(":/res/tran/bg") ) {
        msgError( tr("Error loading BG translator!") );
    }

    loadSettings();

    // check for update and write new version if any
    QFile fileVersion(VERSION_FILE);

    bool isSaveVersion = false;
    const QString strCurrVersion = MainWindow::versionString();

    if ( !fileVersion.exists() ) {
        isSaveVersion = true;
    } else {
        if( !fileVersion.open(QIODevice::ReadWrite)) {
            msgError( tr("Openning version file"));
        } else {
            const QString strPrevVersion = QString::fromUtf8( fileVersion.readAll() );
            if( strPrevVersion != strCurrVersion ) {
                isSaveVersion = true;
                fileVersion.close();
                msgInfo( QString( tr("Software update from version") +" %1 " + tr("to version") + " %2").arg(strPrevVersion).arg(strCurrVersion) );
            }
        }
    }


    // store current version
    if( isSaveVersion ) {
        if( !fileVersion.open(QIODevice::WriteOnly)) {
            msgError(tr("Error saving current version!"));
        } else {
            fileVersion.write(strCurrVersion.toUtf8());
            fileVersion.close();
            fileVersion.flush();
        }
    }

    onUpdateSerialSetup();

#ifdef Q_RELEASE
    QSize scrSize = QApplication::desktop()->screenGeometry().size();
    setMinimumSize(scrSize);
    setMaximumSize(scrSize);
    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
#endif

    msgInfo( QString(tr("Version:") + " %1 " + tr(" loaded...")).arg(strCurrVersion) );

    mIsLoaded = true;
}

void MainWindow::setLanguage(int index)
{
    if( mCurrentLanguage == index ) {
        return;
    }

    if( mCurrentLanguage > 0 ) {
        qApp->removeTranslator(&mTranslators[mCurrentLanguage]);
    };

    mCurrentLanguage = index;

    if( mCurrentLanguage > 0 ) {
        qApp->installTranslator(&mTranslators[mCurrentLanguage]);
    }

    mLine->retranslate();

    ui->retranslateUi(this);

    mFormSimple->retranslate();

    msgInfo(tr("Language changed to English.") );

    saveSettings();
}

void MainWindow::setupStatusBar(QFont font)
{
    statusBar()->setSizeGripEnabled(false);

    // init message label
    int oldFontSize = font.pointSize();
    font.setPixelSize(300);
    mMessageLabel = new Label(&mScene, font);
    mMessageLabel->enableShadow(true);
    mMessageLabel->setMaxWidth(10000);
    mLabels.append(mMessageLabel);

    font.setPixelSize(600);
    mImpossibleLabel = new Label(&mScene, font);
    mImpossibleLabel->enableShadow(false);
    mImpossibleLabel->setIcon(":/res/drum_stuck.svg");
    mImpossibleLabel->hide();
    mLabels.append(mImpossibleLabel);

    font.setPointSize(oldFontSize);

    /////////////////////// Add items to status bar
    // add check to settings
    mCheckSimple = new QCheckBox();
    statusBar()->addPermanentWidget(mCheckSimple);
    mCheckSimple->setChecked(true);
    GuiTools::setCheckIcons(mCheckSimple, "logo-unchecked.png", "logo-checked.png", 90, 20);
    QObject::connect(mCheckSimple, SIGNAL(toggled(bool)), this, SLOT(onSimple(bool)));

    mComboOutput = new QComboBox(this);
    statusBar()->addPermanentWidget(mComboOutput);

    mBtnClearOutput = new QPushButton(this);
    GuiTools::setPushIcons(mBtnClearOutput, "cancel.png", "cancel.png", mComboOutput->height(), mComboOutput->height());
    mBtnClearOutput->setToolTip( tr("Deleting history") );
    connect(mBtnClearOutput, SIGNAL(clicked(bool)), this, SLOT(on_btnClearOutput(bool)) );
    statusBar()->addPermanentWidget(mBtnClearOutput);
    mBtnClearOutput->setEnabled(false);

    // add time label to status bar
    mTimeLabel = new QLabel();
    statusBar()->addPermanentWidget(mTimeLabel);
    font.setPointSize(15);
    mTimeLabel->setFont(font);

    // setup bateries
    gOS.setupBateries();
    // Create visuals for bateries
    for( int i = 0; i < gOS.batteriesCount(); i ++ )
    {
        FormBattery* fb = new FormBattery(gOS.getBattery(i), this);
        statusBar()->addPermanentWidget(fb);
        mBatteries.append(fb);
        fb->setFont(font);
    }

    connect(&mTimerBattery, SIGNAL(timeout()), this, SLOT(onUpdateBatteries()) );
    mTimerBattery.start(UPDATE_BATTERIES_INTERVAL);


    // add lock button to status bar
    QPushButton* btnLock = new QPushButton();
    btnLock->setFlat(true);
    GuiTools::setPushIcons(btnLock, "lock_btn.png", "", 30, 30);
    btnLock->setToolTip( tr("Screen locking") );
    statusBar()->addPermanentWidget(btnLock);
    QObject::connect(btnLock, SIGNAL(clicked()), this, SLOT(onLock()));


    // add power button to status bar
    QPushButton* btnPower = new QPushButton();
    btnPower->setFlat(true);
    GuiTools::setPushIcons(btnPower, "power.png", "", 30, 30);
    btnPower->setToolTip(tr("Tablet power off"));
    statusBar()->addPermanentWidget(btnPower);
    QObject::connect(btnPower, SIGNAL(clicked()), this, SLOT(onPower()));

    QObject::connect(QApplication::instance(), SIGNAL(commitDataRequest(QSessionManager&)), this, SLOT(onShutdown(QSessionManager&)));
    //////////////////////////////////////////////////////
}

QString MainWindow::versionString()
{
    return QString("%1.%2").arg(VERSION_MAJOR).arg(VERSION_MINOR);
}

QString MainWindow::fullNameString()
{
    return QString("%1 %2").arg(APPLICATION_NAME).arg(versionString());
}


void MainWindow::setupWindowSize(int screenResIndex)
{
    QSize sz = QApplication::desktop()->screenGeometry().size();
    ScreenRes sr = gScreenRes[screenResIndex];
    // showFullScreen();
    setMinimumSize( sr.sz() );

#ifdef Q_DEBUG
    setMaximumSize( sz );
#else
    setMaximumSize( sr.sz() );
#endif

    QPoint p = pos();
    if( p.x() < 0 )
        p.setX(0);
    else
    if( p.x() > (sz.width() - 20) )
        p.setX(sz.width() - 20);

    if( p.y() < 0 )
        p.setY(0);
    else
    if( p.y() > (sz.height() - 20) )
        p.setX(sz.height() - 20);


    setGeometry(p.x(), p.y(), sr.x, sr.y);

    mResolutionIndex = screenResIndex;
}

void MainWindow::onConnected()
{
    mFormSimple->lock(false);

    if( ui->checkHelpArrow->isChecked() ) {
        mFormSimple->showHelpArrow();
    }

    selectControlElement(mLine->pool(0));
    selectControlElement(mLine->crane(0));

	// send line params
    mLine->onConnected();

    if( !mSerialSpy) {
        mSerialSpy = new DialogSerialSpy(mLine->eth());
    }
}

void MainWindow::onDisconnected()
{
    mFormSimple->lock(true);
    msgError( tr("Disconnected from the controller!"));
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

void MainWindow::msgInternal(const QString& msg, QColor textColor, const QString& icon, bool isScreenMsg, int duration )
{
    output(msg, QIcon(icon));

	if( !isScreenMsg)
		return;

    OS::play("://res/msg.wav");

	mMessageLabel->setIcon(icon);
    if( 0 == duration ) {
        mMessageTime = msec() + MESSAGE_TIMEOUT_PER_CHAR * msg.length();
    } else if ( duration > 0  ) {
        mMessageTime = msec() + duration;
    } else {
        mMessageTime = -1;
    }

	mMessageLabel->setBrushText(textColor);
	mMessageLabel->setPenBack(textColor);
	mMessageLabel->setText(msg);

	QRect ri = mMessageLabel->screenRect();
	QRect re = rect();
	re.setHeight(ui->viewScene->rect().height());
	mMessageLabel->setScreenPos( QPoint((re.width() - ri.width())*0.5f, ( re.height() - ri.height())*0.5f) );
	mMessageLabel->setOpacity();
	mMessageLabel->show();

}

void MainWindow::msgBoxInfo(const QString& msg)
{
    QMessageBox::information(this, tr("Info"), msg, tr("Got it"));
}

void MainWindow::msgBoxError(const QString& msg)
{
    QMessageBox::critical(this, tr("Error"), msg, tr("Got it"));
}

void MainWindow::msgBoxWarning(const QString& msg)
{
    QMessageBox::warning(this, tr("Warning"), msg, tr("Got it"));
}


void MainWindow::msgInfo(const QString& msg, bool isScreenMsg, int duration)
{
    msgInternal(msg, COLOR_INFO, ":/res/icon_info.svg", isScreenMsg, duration);
}

void MainWindow::msgError(const QString& msg, bool isScreenMsg, int duration)
{
    msgInternal(msg, COLOR_ERROR, ":/res/icon_error.svg", isScreenMsg, duration);
}

void MainWindow::msgWarning(const QString& msg, bool isScreenMsg, int duration)
{
    msgInternal(msg, COLOR_WARNING, ":/res/icon_warning.svg", isScreenMsg, duration);
}

bool MainWindow::msgQuestion(const QString& msg, const QString& msgInfo)
{
    QMessageBox msgBox(this);

    QFont f = font();
    f.setPointSize(20);
    msgBox.setFont(f);
    f.setPointSize(16);

    msgBox.setWindowTitle(tr("Question"));
    // msgBox.setIcon(QMessageBox::Question);
    QIcon icon(":/res/icon_question.svg");
    msgBox.setIconPixmap(QPixmap(icon.pixmap(QSize(80, 80))));
    msgBox.setText(msg);
    msgBox.setInformativeText(msgInfo);

    QPushButton btnNo(&msgBox);
    btnNo.setFont(f);
    GuiTools::setPushIcons(&btnNo, "icon_error.svg", "icon_error.svg", 50, 50);
    btnNo.setText(tr("NO"));
    msgBox.addButton(&btnNo, QMessageBox::NoRole);


    QPushButton btnYes(&msgBox);
    btnYes.setFont(f);
    GuiTools::setPushIcons(&btnYes, "icon_info.svg", "icon_info.svg", 50, 50);
    btnYes.setText( tr("YES"));
    msgBox.addButton(&btnYes, QMessageBox::YesRole);
    // "Confirm", "Cancel"
    return  msgBox.exec();
}

uint MainWindow::msec()
{
    if( nullptr == mLine )
        return 0;
    if( mLine->simIsEnabled() )
        return static_cast<uint>( qRound( mTime.elapsed() * mLine->simSpeed()) );

    return mTime.elapsed();
}

uint MainWindow::msecReal()
{
    // return static_cast<uint>( mTime.elapsed() );
    return QTime::currentTime().msecsSinceStartOfDay();
}

void MainWindow::output(const QString& str, QIcon icon)
{
    if( !mComboOutput)
        return;

    if( !icon.isNull() )
        mComboOutput->addItem(icon, str);
    else
        mComboOutput->addItem(str);

    mComboOutput->setCurrentIndex(mComboOutput->count() - 1);
    mBtnClearOutput->setEnabled(true);
}

void MainWindow::outputError(const QString& str)
{
    output(str, QIcon(":/res/icon_error.svg"));
}

void MainWindow::outputInfo(const QString& str)
{
    output(str, QIcon(":/res/icon_info.svg"));
}

void MainWindow::outputWarning(const QString& str)
{
    output(str, QIcon(":/res/icon_warning.svg"));
}

void MainWindow::ensureVisible(QRectF r)
{
	ui->viewScene->ensureVisible(r);
}

void MainWindow::ensureVisible(uint8_t ci)
{
    if( !mIsScrolling && mSelectedCrane == ci && mFormSimple->isEnsureVisibleCrane() )
        ui->viewScene->ensureVisible(mLine->crane(ci)->rect());
}


void MainWindow::updateScene()
{
	mScene.update();
}


void MainWindow::onPoolSelection()
{
    if( mFormSimple->isVisible() )
	{
		// control mode
	}else
	{
		// config mode
		Pool *p = mLine->pool(mSelectedPool);
        ui->spinLinePoolDist->setValue( qRound(p->distance()) );
        ui->spinLinePoolOffsetV->setValue( qRound(p->offsetV()) );
		ui->comboLinePoolOp->setCurrentIndex( (int)p->operation() );
        ui->groupBoxLinePool->setTitle( QString( tr("Pool") +" %1").arg(p->index() + 1) );
	}
}

void MainWindow::onCraneSelection()
{
	Crane* c = mLine->crane(mSelectedCrane);

    ui->widgetCraneMeasureH->setCrane(mSelectedCrane);
    ui->widgetCraneMeasureV->setCrane(mSelectedCrane);

    // config mode
    ui->groupBoxLineCrane->setTitle( QString("%1 (%2x%3)").arg(c->name()).arg(qRound(c->pos().x())).arg(qRound(c->pos().y())) );
    Crane::Params p = c->params();

    // load crane
    ui->spinLineCraneHorizMin->setValue( p.mArea.left() );
    ui->spinLineCraneHorizMax->setValue( p.mArea.right() );
    ui->spinLineCraneVertMax->setValue( p.mArea.bottom() );
    ui->spinLineCraneVertMin->setValue( p.mArea.top() );

    ui->spinLineCraneVertLoad->setValue( p.mLoadV );
    ui->spinLineCraneVertSqueez->setValue( p.mSqueezV );
    ui->spinLineCraneVertEmpty->setValue( p.mEmptyV );
    ui->spinLineCraneVertDrop->setValue( p.mDropV );

    ui->spinLineCraneHorizApproach->setValue( p.mApprH );
    ui->spinCraneWidth->setValue( p.mWidth );

    ui->spinLineCranePoolMin->setValue( p.mPoolMin + 1 );
    ui->spinLineCranePoolMax->setValue( p.mPoolMax + 1 );

    ui->widgetCraneMeasureH->fillFrom(p.mHoriz);
    ui->widgetCraneMeasureV->fillFrom(p.mVert);

    ui->spinPinDriverMinusH->setValue(p.mPinDriverMinusH);
    ui->spinPinDriverPlusH->setValue(p.mPinDriverPlusH);
    ui->spinPinDriverMinusV->setValue(p.mPinDriverMinusV);
    ui->spinPinDriverPlusV->setValue(p.mPinDriverPlusV);
    ui->spinPinDriverSlow->setValue(p.mPinDriverSlow);

    mFormSimple->onCraneSelect();
}

bool MainWindow::selectCrane(int index)
{
    if( !mLine->crane(index) ) {
        return false;
    }

    mSelectedCrane = index;
    mLine->crane(mSelectedCrane)->markSelected();
    onCraneSelection();
    return true;
}


void MainWindow::selectControlElement(ControlElement* e)
{
	if( !e )
		return;

	if( e->isPool() )
	{
		mSelectedPool = e->index();
		onPoolSelection();
	}else
	if( e->isCrane())
	{
        mSelectedCrane = static_cast<uint8_t>( e->index() );
		onCraneSelection();
	}

	 if( !e->isSelected())
		 e->markSelected(true);
}

void MainWindow::onSceneMousePress(QMouseEvent* mouseEvent)
{
	QPoint p = mouseEvent->pos();

#ifdef Q_DEBUG
	if( mouseEvent->button() == Qt::MiddleButton )
		setMarker(p, true);
#endif

	if( mouseEvent->button() == Qt::LeftButton )
	{
		ControlElement* e = ControlElement::onMousePress( pointToScene(mouseEvent->pos()) );
        selectControlElement(e);

        if (nullptr == e)
        {
            mIsScrolling  = true;
            mScrollStart = p;
            mScrollVaueStart = ui->viewScene->horizontalScrollBar()->value();
        }else
        {
            if( ControlElement::Type::Crane == e->type() ) {
                mFormSimple->onCraneClick();
            }else
            if( ControlElement::Type::Pool == e->type() ) {
                mFormSimple->onPoolClick();
            }
        }

        return;
	}
}

void MainWindow::onSceneMouseRelease(QMouseEvent* mouseEvent)
{
    if( mouseEvent->button() == Qt::LeftButton )
		mIsScrolling = false;
}

void MainWindow::onSceneMouseMove(QMouseEvent* mouseEvent)
{
    if( mIsScrolling ) {
		ui->viewScene->horizontalScrollBar()->setValue(mScrollVaueStart + mScrollStart.x() - mouseEvent->pos().x() ); // TODO
        mFormSimple->removeEnsureVisible();
    }

	ControlElement::onMouseMove( pointToScene(mouseEvent->pos()) );
}


void MainWindow::onSceneMouseDoubleClick(QMouseEvent* mouseEvent)
{
	ControlElement* e = ControlElement::onMousePress( pointToScene(mouseEvent->pos()) );
    if( e && e->isPool() )
        mFormSimple->onPoolDoubleClick();
}



QPointF MainWindow::pointToScene(const QPoint& fromWindow)
{
	return ui->viewScene->mapToScene(fromWindow);
}

QPoint MainWindow::pointToWindow(const QPointF& fromScene)
{
	return ui->viewScene->mapFromScene(fromScene);
}


void MainWindow::onUpdate()
{
    if( mLine )
    {
        mLine->update();

        // update paused button
        if( mLine->isPaused() != mFormSimple->isPaused() )
            mFormSimple->showPause(mLine->isPaused());
    }

	foreach (Svg* se, mElementScenes)
		se->update();

	updateScene();

    if( mMessageTime &&  mMessageTime > 0)
	{
		uint tm = msec();
		uint delta = mMessageTime - tm;
		if( mMessageTime < tm)
		{
			mMessageLabel->hide();
			mMessageTime = 0;
		}else
		if( delta < MESSAGE_FADEOUT )
			mMessageLabel->setOpacity( (float)delta / (float)MESSAGE_FADEOUT );
	}

	mTimeLabel->setText( QDateTime::currentDateTime().toString("HH:mm:ss dddd dd.MM.yy     ") );
}

void MainWindow::onUpdateSerialSetup()
{
    bool isConnected = mLine->eth()->isConnected();

    if( isConnected )
	{
		if( !mIsConnected )
		{
			onConnected();
			mIsConnected = true;
            QString str = QString(tr("Connected to controller") + " %1!").arg(mLine->eth()->isLocal() ? tr("local") : tr("remote"));
            setStatus(str);
            msgInfo(str);
            mDlgConnecting->hide();
        }else
            setStatus("");
	}else
    if( ui->checkStayDisconnected->isChecked() ) {
        setStatus( tr("Staying disconnected...") );
        return;
    } else
	{
		if( mIsConnected )
		{
			onDisconnected();
			mIsConnected = false;
            setStatus( tr("Disconnected!") );
            mDlgConnecting->show();
        }else
        {
            setStatus(QString( tr("Connecting with the controller:") +" %1(%2)").arg(mLine->eth()->addr()).arg(EthernetPort::networkName()));
            mLine->eth()->connectToController(ui->checkConnectLocal->isChecked());
        }

	}

}

void MainWindow::onUpdateManager()
{
    if( mLine && mLine->isAuto() ) {
        mManager->update();
    }

    mLine->stateSave();
}

void MainWindow::onUpdateBatteries()
{
    gOS.updateBatteries();

    // play alarm if there is batteries, average charge is below the limit and not charging
    if( gOS.avalableBatteries() && gOS.averageBatteryCharge() < BATTERY_LEVEL_ALARM && !gOS.chargingBatteries() )
    {
        // OS::play("://res/low_batery.wav");
        msgError( tr("Please, connect the power supply!"), true);
    }
}


void MainWindow::onLock()
{
    mFormSimple->dlgLock()->lock();
}


void MainWindow::onPower()
{
    if( mLine->mode() != Line::Mode::Manual )
    {
        msgError( tr("Tablet can be switched off only in Manual mode!") );
        return;
    }

    if( !msgQuestion( tr("Switch off the tablet?") ))
		return;

	if( gOS.shuthdown() )
        msgInfo( tr("Switching off..."));
}

void MainWindow::onSimple(bool is)
{
    mIsSimpleControlMode = is;

    mFormSimple->setMaximumHeight(ui->widgetConfig->height());

    ui->widgetConfig->setVisible(!is);
	ui->groupBoxScene->setVisible(!is);
	mFormSimple->setVisible(is);
}

void MainWindow::onShutdown(QSessionManager& manager)
{
	// cancel shutdown
    msgError( tr("Powering off is forbidden!") );
	manager.cancel();
}

MainWindow::~MainWindow()
{
    saveSettings();
	delete ui;
}

void SceneView::setSceneSize(qreal sizeX, qreal sizeY)
{
    // TODO: mFontHeight must be calculated
    mFontHeight = 50;//mapFromScene(QPoint(0, SCENE_FONT_SIZE)).y();
    mSceneSize = QSizeF(sizeX, sizeY);
    updateScale();
}

void SceneView::updateScale()
{
    resetTransform();
    qreal sceneWidth = width();
    qreal sceneHeight = height() - mFontHeight;
    qreal sx = sceneWidth / mSceneSize.width();
    qreal sy = sceneHeight / mSceneSize.height();

    switch(mMode)
    {
    case 0:
        scale(sy, sy);
        break;
    case 1:
        scale(sx, sx);
        break;
    case 2:
        scale(sx, sy);
        break;
    default:
        scale( mFreeScale, mFreeScale );
        break;
    }
}

SceneView::SceneView(QWidget*& widget) :
    QGraphicsView(widget){ }


void SceneView::scrollContentsBy ( int dx, int dy )
{
    QGraphicsView::scrollContentsBy( dx, dy );
    // if( g_main_window) g_main_window->updateBackgroundPosition() ;
    if( !gMainWindow->isClosing())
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

    long clickTime = gMainWindow->msecReal();
    // qDebug() << clickTime;

    if( !mLastClickTime)
    {
        mLastClickTime = clickTime;
        return;
    }

    long div = clickTime - mLastClickTime;
    // qDebug() << div;

    if( div < DOUBLE_CLICK_INTERVAL ) {
        gMainWindow->onSceneMouseDoubleClick(event);
        mLastClickTime = 0;
    } else {
        mLastClickTime = clickTime;
    }
}

void SceneView::mouseReleaseEvent(QMouseEvent* event)
{
	gMainWindow->onSceneMouseRelease(event);
}


void SceneView::mouseDoubleClickEvent(QMouseEvent* event)
{
	gMainWindow->onSceneMouseDoubleClick(event);
}

void SceneView::wheelEvent(QWheelEvent* event)
{

}

void SceneView::resizeEvent(QResizeEvent *event)
{
    updateScale();
}

void MainWindow::on_radioZoomW_toggled(bool checked)
{
    if( !checked)
        return;

    ui->sliderZoom->setEnabled(false);
    ui->viewScene->setScaleMode(1);
}

void MainWindow::on_radioZoomH_toggled(bool checked)
{
	if( !checked)
		return;

    ui->sliderZoom->setEnabled(false);
    ui->viewScene->setScaleMode(0);
}


void MainWindow::on_radioZoomBoth_toggled(bool checked)
{
	if( !checked)
		return;

	ui->sliderZoom->setEnabled(false);
    ui->viewScene->setScaleMode(2);
}


void MainWindow::updateFreeZoom()
{
    qreal s = QFCAST(ui->sliderZoom->value()) / QFCAST(ui->sliderZoom->maximum());
    ui->viewScene->setFreeScale(s);
}


void MainWindow::on_radioZoomFree_toggled(bool checked)
{
	if( !checked)
		return;

    updateFreeZoom();
	ui->sliderZoom->setEnabled(true);
    ui->viewScene->setScaleMode(3);
}

void MainWindow::on_sliderZoom_sliderMoved(int position)
{
    updateFreeZoom();
    QToolTip::showText(ui->sliderZoom->mapToGlobal(ui->sliderZoom->rect().topLeft()), QString("%1").arg(position));
}


void MainWindow::updateLabels()
{
	foreach (Label* label, mLabels)
	{
		label->updateScreenPos();
    }
}

Crane *MainWindow::selectedCranePtr()
{
    return mLine->crane(mSelectedCrane);
}

Pool *MainWindow::selectedPoolPtr()
{
    return mLine->pool(mSelectedPool);
}

bool MainWindow::isMultitouchScreen()
{
    if( ui->checkIgnoreMultitouch->isChecked()) {
        return false;
    }
    return mIsMultitouchScreen;
}

bool MainWindow::event(QEvent* e)
{
    switch( e->type() )
    {
    case QEvent::Close:
        case QEvent::Quit:
            if( mMarker)
            {
                delete mMarker;
                mMarker = nullptr;
            }
        break;
        default:
        break;
    }

    return QMainWindow::event(e);
}

void MainWindow::closeEvent(QCloseEvent * event)
{
#ifndef QT_DEBUG
    if( !mIsClosePermitted ) {
        msgWarning( tr("Please, use the power off button!"));
        event->ignore();
        return;
    }
#endif
    mIsClosing = true;
}

void MainWindow::moveEvent(QMoveEvent *event)
{
#ifndef QT_DEBUG
    if( mIsWindowMoving ) return;

    mIsWindowMoving = true;
    move(0, 0);
    mIsWindowMoving = false;
#endif
    mDlgConnecting->updatePosition();
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    onSimple(mIsSimpleControlMode);
    ui->viewScene->updateScale();
    mDlgConnecting->updatePosition();
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
//    qDebug() << "Key press:" << QString( "0x%1" ).arg(event->key(),0, 16); // trash

    if( event->key() == Qt::Key_PowerOff )
    {
        event->ignore();
        onPower();
    }
}




void MainWindow::onNextTask(uint8_t ci, Task* current)
{
    if( ci != mSelectedCrane )
        return;

    mFormSimple->onCurrentTask(ci, current);
}

void MainWindow::onEndTask(uint8_t ci, Task *current)
{
    mFormSimple->onEndTask(ci, current);
}

void MainWindow::addTask(uint8_t ci, Task* t)
{
    if( ci != mSelectedCrane )
        return;

    mFormSimple->onNewTask(ci, t);
}

void MainWindow::on_sliderSimSpeed_valueChanged(int value)
{
    float simSpeed = (float)ui->sliderSimSpeed->value();
    mLine->simSetSpeed(simSpeed);
}

void MainWindow::on_btnClearOutput(bool checked)
{
    if( msgQuestion( tr("Deleting the history?")))
    {
        mBtnClearOutput->setEnabled(false);
        mComboOutput->clear();
    }
}

void MainWindow::on_tabWidgetConfig_currentChanged(int index)
{
    if( 1 == index )
    {
        for( uchar i = 0; i < mLine->cranesCount(); i++)
        {
            mLine->crane((uint8_t)i)->showArea(true);
            mLine->crane((uint8_t)i)->showAreaStart(true);
        }
    }else
    {
        for( uchar i = 0; i < mLine->cranesCount(); i++)
        {
            mLine->crane((uint8_t)i)->showArea(false);
            mLine->crane((uint8_t)i)->showAreaStart(false);
        }
    }
}


bool MainWindow::saveSettings()
{
    if( !mIsLoaded )
        return false;

    SaveSettings(ss);
#ifdef Q_DEBUG
    ss.setValue("debug/res", ui->comboDebugResolution->currentIndex() );
    ss.setValue("local", ui->checkConnectLocal->isChecked() );
    ss.setValue("simulation", ui->checkSimulation->isChecked() );
#endif
    ss.setValue("lock/start", ui->checkLockScreen->isChecked() );
    ss.setValue("lock/time", ui->spinLockScreen->value() );
    ss.setValue("help_arrow", ui->checkHelpArrow->isChecked());
    ss.setValue("ignore_multi", ui->checkIgnoreMultitouch->isChecked());
    ss.setValue("lang", ui->comboLanguage->currentIndex());


    int scaleMode;

    if(ui->radioZoomH->isChecked()) {
        scaleMode = 0;
    } else
    if( ui->radioZoomW->isChecked() ) {
        scaleMode = 1;
    } else
    if( ui->radioZoomBoth->isChecked() ) {
        scaleMode = 2;
    } else {
        scaleMode = 3;
    }

    ss.setValue("scale_mode", scaleMode);

    qDebug() << "Settings saved.";
    return true;
}

void MainWindow::loadSettings()
{
    SaveSettings(ss);
#ifdef Q_DEBUG
    ui->comboDebugResolution->setCurrentIndex( ss.value("debug/res").toInt() );
    ui->checkConnectLocal->setChecked( ss.value("local").toBool() );
    ui->checkSimulation->setChecked( ss.value("simulation").toBool() );
#endif

    ui->checkLockScreen->setChecked( ss.value("lock/start").toBool() );
    ui->spinLockScreen->setValue( ss.value("lock/time" ).toInt() );
    ui->checkHelpArrow->setChecked( ss.value("help_arrow").toBool() );
    ui->checkIgnoreMultitouch->setChecked(ss.value("ignore_multi").toBool());
    int scaleMode = ss.value("scale_mode").toInt();

    switch( scaleMode )
    {
    case 0: ui->radioZoomH->setChecked(true); break;
    case 1: ui->radioZoomW->setChecked(true);break;
    case 2: ui->radioZoomBoth->setChecked(true);break;
    default :  ui->radioZoomFree->setChecked(true); break;
   }

    ui->comboLanguage->setCurrentIndex( ss.value("lang").toInt() );

    qDebug() << "Settings loaded.";
}



void MainWindow::enableGameMode(bool is)
{
    ui->checkConnectLocal->setChecked(is);
    ui->checkSimulation->setChecked(is);
}

void MainWindow::onAddToPool(uint poolIndex)
{
    mFormSimple->onAddToPool(poolIndex);
}

void MainWindow::onRemoveFromPool(uint poolIndex)
{
    mFormSimple->onRemoveFromPool(poolIndex);
}

void MainWindow::onLockPool(uint poolIndex, bool isLock)
{
    mFormSimple->onLockPool(poolIndex, isLock);
}

void MainWindow::onRemovePackage(Package *pack)
{
    mFormSimple->onRemovePackage(pack);
}

void MainWindow::onRefreshMeasure(Crane* c, bool isHorizontal)
{
    Crane::Params p = c->params();

    if( isHorizontal ) {
        ui->widgetCraneMeasureH->refreshFromParams(p);
    }else {
        ui->widgetCraneMeasureV->refreshFromParams(p);
    }
}

void MainWindow::showSerialSpy(uint8_t ci, bool isHorizontal)
{
    if( mSerialSpy ) {
        mSerialSpy->doIt(ci, isHorizontal);
    }
}

void MainWindow::onSerialSpy()
{
    mSerialSpy->onMessage();
}

void MainWindow::setImpossiblePacksCount(uint count)
{
    mImpossibleLabel->setText(QString("%1").arg(count));

    if( count > 0 && !mImpossibleLabel->isVisible() ) {
        mImpossibleLabel->show();
        mImpossibleLabel->setOpacity();
        mImpossibleLabel->setScreenPos( QPoint(20, 20) );
    } else if( mImpossibleLabel->isVisible() ){
        mImpossibleLabel->hide();
    }
}

void MainWindow::on_checkSimulation_toggled(bool checked)
{
    mLine->simEnable(checked);
    ui->sliderSimSpeed->setEnabled(checked);
}

void MainWindow::on_checkConnectLocal_toggled(bool checked)
{
    mLine->eth()->close();
}

void MainWindow::on_checkLockScreen_toggled(bool checked)
{
    if( saveSettings() ) {
        mFormSimple->dlgLock()->start(checked );
    }
}

void MainWindow::on_spinLockScreen_valueChanged(int arg1)
{
    if( saveSettings() ) {
        mFormSimple->dlgLock()->setInterval( arg1 );
    }
}

void MainWindow::on_checkIgnoreMultitouch_stateChanged(int arg1)
{
    saveSettings();
}

void MainWindow::on_btnDebugStore_clicked()
{

}

void MainWindow::on_btnDebugRestore_clicked()
{

}

void MainWindow::on_pushLinePoolLeft_clicked()
{
    uint pi = selectedPool();
    Pool* p = mLine->pool(pi - 1);
    if( p ) {
        selectControlElement(p);
    }
}

void MainWindow::on_pushLinePoolRight_clicked()
{
    uint pi = selectedPool();
    Pool* p = mLine->pool(pi + 1);
    if( p ) {
        selectControlElement(p);
    }
}

void MainWindow::on_comboLanguage_currentIndexChanged(int index)
{
    setLanguage(index);
}

void MainWindow::on_checkStayDisconnected_toggled(bool checked)
{
    if( mDlgConnecting ) {
        mDlgConnecting->setConnecting(!checked);
    }

    if( checked && mLine->eth()->isConnected() ) {
        mLine->eth()->close();
    }
}

void MainWindow::on_btnCraneAdd_clicked()
{
    if( !msgQuestion( QString("Add %1th crane?").arg(mLine->cranesCount() + 1)) ) {
        return;
    }

    mLine->addCrane();
    mSelectedCrane = mLine->cranesCount()-1;
    mLine->crane(mSelectedCrane)->markSelected();
    onCraneSelection();
}

void MainWindow::on_btnCraneRemove_clicked()
{
    if( mLine->cranesCount() < 2) {
        msgError(tr("You cann`t delete the last crane!"));
        return;
    }

    if( !msgQuestion( QString("Remove Crane %1 ?").arg(mSelectedCrane)) ) {
        return;
    }

    uint8_t newSelection = mSelectedCrane;
    if( 0 == newSelection )
        newSelection ++;
    else
        newSelection --;

    if( mLine->cranesCount() > newSelection) {
        mLine->crane(newSelection)->markSelected();
    }

    if( mLine->cranesCount() > mSelectedCrane ) {
        mLine->removeCrane(mSelectedCrane);
        mSelectedCrane = newSelection;
        onCraneSelection();
        msgInfo(tr("Crane removed! Save line to complete..."), true);
    }
}

void MainWindow::on_btnCranePrev_clicked()
{
    if( !mLine->cranesCount()) {
        msgError("No cranes!");
        return;
    }

    int selectedCrane = mSelectedCrane;

    if( selectedCrane == 0 ) {
        selectedCrane = mLine->cranesCount() - 1;
    }else {
        selectedCrane --;
    }

    selectCrane(selectedCrane);
}


void MainWindow::on_btnCraneNext_clicked()
{
    if( !mLine->cranesCount()) {
        msgError("No cranes!");
        return;
    }

    int selectedCrane = mSelectedCrane;

    if( selectedCrane == (mLine->cranesCount() - 1) ) {
        selectedCrane = 0;
    }else {
        selectedCrane ++;
    }

    selectCrane(selectedCrane);
}
