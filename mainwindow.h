#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QSessionManager>
#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QResizeEvent>
#include <QTimer>
#include <QElapsedTimer>
#include <QVector>
#include <QSplashScreen>
#include <QTranslator>

#include "Controller/Arduino/defines.h"


namespace Ui {
class MainWindow;
}

class Package;
class DialogSerialSpy;
class QListWidgetItem;
class FormBattery;
class DialogConnecting;
class QLabel;
class QCheckBox;
class QPushButton;
class QTableWidgetItem;
class Crane;
class Line;
class Svg;
class Pool;
class Task;
class SceneMarker;
class Label;
class ControlElement;
class Recipe;
class Manager;
class FormSimple;
class QComboBox;
class OS;
class NetManager;

class SceneView : public QGraphicsView
{
    QSizeF mSceneSize;
    int mMode = 0;
    qreal mFontHeight = 0.0;
    qreal mFreeScale = 1.0f;

public:
	SceneView(QWidget*& widget);
    long mLastClickTime = 0;

    void updateScale();
    void setSceneSize(qreal sizeX, qreal sizeY);
    void setScaleMode(int mode){ mMode = mode; updateScale(); }
    void setFreeScale( qreal freeScale) { mFreeScale = freeScale; updateScale(); }

protected:

	void scrollContentsBy ( int dx, int dy );
	void mouseMoveEvent ( QMouseEvent * event );
	void mousePressEvent( QMouseEvent* event );
	void mouseReleaseEvent( QMouseEvent* event );
    void mouseDoubleClickEvent(QMouseEvent *event);
	void wheelEvent(QWheelEvent *event);
    void resizeEvent(QResizeEvent* event);
};

struct ScreenRes
{
    int x, y; // Resolution
    float sx, sy; // Scene scale
    ScreenRes( int cx, int cy, float ssx, float ssy){ x = cx; y = cy; sx = ssx; sy = ssy; }
    QSize sz(){ return QSize(x, y); }
    void scale(SceneView* view, int mode = 2);
};

#define SCREEN_RES_MAX 6
extern ScreenRes gScreenRes[SCREEN_RES_MAX];

class MainWindow : public QMainWindow
{
	Q_OBJECT

	friend class SceneView;

	QTimer mTimer;
    QElapsedTimer mTime;
	QTimer mTimerUpdateSerial;
	QTimer mTimerManager;
    QTimer mTimerBattery;

	QList<Svg*> mElementScenes;
	void updateScene();
	void onSceneMouseMove( QMouseEvent * mouseEvent);
	void onSceneMousePress( QMouseEvent * mouseEvent);
	void onSceneMouseRelease( QMouseEvent * mouseEvent);
	void onSceneMouseDoubleClick( QMouseEvent * mouseEvent);
	QGraphicsRectItem* mBackground = nullptr;
	QGraphicsRectItem *mFloor = nullptr;

	SceneMarker* mMarker = nullptr;
	QList<SceneMarker*> mMarkers;
	QList<Label*> mLabels;
	Label* mMessageLabel = nullptr;
    Label* mImpossibleLabel = nullptr;
	uint mMessageTime = 0;

	FormSimple* mFormSimple = nullptr;

	QPointF pointToScene(const QPoint& fromWindow);
	QPoint pointToWindow(const QPointF& fromScene);

	void setupConfigTab();
	void setupDebugTab();


	uint mSelectedPool = 0;
    int mSelectedCrane = 0;

	QString mPinConfig;
	QString mPinControl;

	QLabel* mTimeLabel = nullptr;

    QList<FormBattery*> mBatteries;


	void selectControlElement(ControlElement* e);

	void onPoolSelection();
	void onCraneSelection();


	Recipe* mManif = nullptr;

    bool mIsClosing = false;
	bool mIsScrolling = false;
	QPoint mScrollStart;
	int mScrollVaueStart;
	bool mIsConnected = false;
    bool mIsLoaded = false;

	Manager* mManager = nullptr;
	QCheckBox* mCheckSimple = nullptr;

    QComboBox* mComboOutput = nullptr;
    QPushButton* mBtnClearOutput = nullptr;

    OS* mOs = nullptr;

    bool mIsSimpleControlMode = true;
    bool mIsTouchscreen = false;
    bool mIsMultitouchScreen = false;
    int mResolutionIndex = 0;

    bool mIsWindowMoving = false;

    void setupStatusBar(QFont font);

    bool mIsClosePermitted = false;

    DialogConnecting* mDlgConnecting;
    DialogSerialSpy* mSerialSpy = nullptr;

    QTranslator mTranslators[2];
    int mCurrentLanguage = -1;
public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();

    static QString versionString();
    static QString fullNameString();


	QGraphicsScene mScene;
	Line* mLine = nullptr;

	bool isClosing(){ return mIsClosing; }

	void registerElementScene(Svg* se);
	void unregisterElementScene(Svg* se);
	// void registerControlElement

	void setStatus(QString str, int msec = 3000);
	void setMarker(QPoint p, bool stayOnScreen = false);

    void msgBoxInfo(const QString &msg);
    void msgBoxError(const QString &msg);
    void msgBoxWarning(const QString &msg);

    void msgInternal(const QString& msg, QColor textColor, const QString& icon, bool isScreenMsg = true, int duration = 0);
    void msgInfo(const QString& msg, bool isScreenMsg = true, int duration = 0);
    void msgError(const QString& msg, bool isScreenMsg = true, int duration = 0);
    void msgWarning(const QString& msg, bool isScreenMsg = true, int duration = 0);
    bool msgQuestion(const QString& msg, const QString &msgInfo = QString());
    uint msec(); // miliseconds since start of the software (connected to simulation speed)
    uint msecReal(); // miliseconds since start of the software (NOT connected to simulation speed)

    void output(const QString& str, QIcon icon);
	void outputError(const QString& str);
	void outputInfo(const QString& str);
	void outputWarning(const QString& str);

	void ensureVisible(QRectF r);
    void ensureVisible(uint8_t ci);

    void addTask(uint8_t ci, Task* t);
    void onNextTask(uint8_t ci, Task* current = nullptr);
    void onEndTask(uint8_t ci, Task* current = nullptr);

	void onConnected();
	void onDisconnected();


	void updateLabels();

    bool isLoaded(){ return mIsLoaded; }

    bool selectCrane(int index);
    uint8_t selectedCrane(){ return mSelectedCrane; }
    Crane* selectedCranePtr();
    uint selectedPool(){ return mSelectedPool; }
    Pool* selectedPoolPtr();
    Line* line(){ return mLine; }

    DialogSerialSpy* dlgSpy(){ return mSerialSpy; }

    bool isTouchscreen(){ return mIsTouchscreen; }
    bool isMultitouchScreen();

    void setupWindowSize(int screenResIndex = 0);

    bool saveSettings();
    void loadSettings();

    void updateFreeZoom();

    void enableGameMode(bool is);

    Manager* manager(){ return mManager; }

    void onAddToPool(uint poolIndex);
    void onRemoveFromPool(uint poolIndex);
    void onLockPool(uint poolIndex, bool isLock);
    void onRemovePackage(Package* pack);
    void onRefreshMeasure(Crane* c, bool isHorizontal);
    void showSerialSpy(uint8_t ci, bool isHorizontal);
    void onSerialSpy();

    void setImpossiblePacksCount(uint count);

    void setLanguage(int index);

    void refillWifiList();
    void refreshOnlineStatus();
private slots:
	void onUpdate();
	void onUpdateSerialSetup();
	void onUpdateManager();
    void onUpdateBatteries();

    void onLock();
	void onPower();
    void onSimple(bool is = true);
	void onShutdown(QSessionManager&manager);

	// CONFIG
	//////////////////////////////////////////////////// Configuration
    bool saveLine();
	void on_btnLineSave_clicked();

	void on_btnLinePoolAdd_clicked();

	void on_btnLinePoolRemove_clicked();

	void on_btnLinePoolDistCurrent_clicked();

	void on_btnLinePoolStore_clicked();

	//////////////////////////////////////////////////////// Manifacturing


	void onShortcutF1();
	void onShortcutF2();
	void onShortcutF3();
	void onShortcutF4();
	void onShortcutF5();
	void onShortcutF6();
	void onShortcutF7();
	void onShortcutF8();
	void onShortcutF9();
	void onShortcutF10();
	void onShortcutF11();
	void onShortcutF12();


    void on_radioZoomW_toggled(bool checked);
	void on_radioZoomH_toggled(bool checked);
    void on_radioZoomBoth_toggled(bool checked);
	void on_radioZoomFree_toggled(bool checked);

	void on_sliderZoom_sliderMoved(int position);

	void on_btnConfigUnlock_clicked();

	void on_btnPinUnlockSave_clicked();

	void on_btnPinConfigSave_clicked();

	void on_btnLineCraneSave_clicked();

    void on_btnDebugControllerFreeMem_clicked();

	void on_btnDebugControllerReconect_clicked();

	void on_treeDebugConfigFiles_activated(const QModelIndex &index);

	void on_btnDebugConfigSave_clicked();

    void on_btnDebugControllerRestart_clicked();

    void on_btnDebugControllerReconRest_clicked();

    void on_editTerminalCmd_returnPressed();

    void on_btnTerminalClear_clicked();

    void on_btnLinePoolCraneUp_clicked();

    void on_btnLinePoolCraneHMinus_pressed();

    void on_btnLinePoolCraneHMinus_released();

    void on_btnLinePoolCraneHPlus_pressed();

    void on_btnLinePoolCraneHPlus_released();


    void on_sliderSimSpeed_valueChanged(int value);
    void on_btnClearOutput(bool checked);

    void on_tabWidgetConfig_currentChanged(int index);

    void on_comboDebugResolution_currentIndexChanged(int index);

    void on_btnDebugUpdate_clicked();


    void on_checkSimulation_toggled(bool checked);

    void on_checkConnectLocal_toggled(bool checked);

    void on_checkLockScreen_toggled(bool checked);

    void on_spinLockScreen_valueChanged(int arg1);

    void on_checHelpArrow_stateChanged(int arg1);

    void on_checkIgnoreMultitouch_stateChanged(int arg1);

    void on_btnDebugStore_clicked();

    void on_btnDebugRestore_clicked();

    void on_pushLinePoolLeft_clicked();

    void on_pushLinePoolRight_clicked();

    void on_comboLanguage_currentIndexChanged(int index);


    void on_btnCraneAdd_clicked();

    void on_btnCraneRemove_clicked();

    void on_checkStayDisconnected_toggled(bool checked);

    void on_btnCranePrev_clicked();

    void on_btnCraneNext_clicked();

    void on_btnLineRestore_clicked();

    void on_btnWifiRefresh_clicked();

    void on_listWifi_currentRowChanged(int currentRow);

    void on_checkWifiConnect_clicked();

    void on_btnLinePreview_clicked();

    void on_btnLineCraneSaveAll_clicked();

    void on_btnLineCraneReset_clicked();

    void on_btnLineDiff_clicked();

public slots:
    void onWifiScanFinished();
    void onlineStateChanged(bool isOnline);

private:
	Ui::MainWindow *ui;

    // NetManager* mNetManager = nullptr; // obsolete qt6

    bool event(QEvent *e);
	void closeEvent(QCloseEvent * event);
    void moveEvent(QMoveEvent * event);
    void resizeEvent(QResizeEvent* event);
    void keyPressEvent(QKeyEvent* event);

};

extern MainWindow* gMainWindow;

#endif // MAINWINDOW_H
