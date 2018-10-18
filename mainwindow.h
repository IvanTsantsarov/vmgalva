#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QSessionManager>
#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QResizeEvent>
#include <QTimer>
#include <QTime>
#include <QVector>
#include <QSplashScreen>

#include "Controller/Arduino/defines.h"

class QListWidgetItem;

namespace Ui {
class MainWindow;
}

class QLabel;
class QCheckBox;
class QTableWidgetItem;
class Crane;
class Line;
class Svg;
class Pool;
class Task;
class SceneMarker;
class Label;
class ControlElement;
class Manifacture;
class Manager;
class DialogManifacture;
class FormSimple;
class OS;

class SceneView : public QGraphicsView
{
public:
	SceneView(QWidget*& widget);

protected:

	void scrollContentsBy ( int dx, int dy );
	void mouseMoveEvent ( QMouseEvent * event );
	void mousePressEvent( QMouseEvent* event );
	void mouseReleaseEvent( QMouseEvent* event );
	void mouseDoubleClickEvent(QMouseEvent *event);
	void wheelEvent(QWheelEvent *event);
};


class MainWindow : public QMainWindow
{
	Q_OBJECT

	friend class SceneView;

	QTimer mTimer;
	QTime mTime;
	QTimer mTimerUpdateSerial;
	QTimer mTimerManager;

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
	uint mMessageTime = 0;

	FormSimple* mFormSimple = nullptr;

	QPointF pointToScene(const QPoint& fromWindow);
	QPoint pointToWindow(const QPointF& fromScene);

	void setupConfigTab();
	void setupControlTab();
	void setupDebugTab();

	bool checkAreaStart();

	uint mSelectedPool = 0;
	CraneIndex mSelectedCrane = CraneIndex::Front;

	QString mPinConfig;
	QString mPinControl;

	QLabel* mTimeLabel = nullptr;


	void selectControlElement(ControlElement* e);

	void onPoolSelection();
	void onCraneSelection();

	Manifacture* mManif = nullptr;
	DialogManifacture* mDlgManifacture = nullptr;

	bool mIsClosing = true;
	bool mIsScrolling = false;
	QPoint mScrollStart;
	int mScrollVaueStart;
	bool mIsConnected = false;
    bool mIsLoaded = false;

	Manager* mManager = nullptr;
	QCheckBox* mCheckSimple = nullptr;

#ifdef QT_DEBUG
    QCheckBox* mCheckConnectLocal = nullptr;
#endif

    OS* mOs = nullptr;

    bool mIsSimpleControlMode = true;
    bool mIsTouchscreen = false;

protected:
	bool event(QEvent *e);

public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();

	QGraphicsScene mScene;
	Line* mLine = nullptr;

	void resizeEvent(QResizeEvent* event);

	bool isClosing(){ return mIsClosing; }


	void registerElementScene(Svg* se);
	void unregisterElementScene(Svg* se);
	// void registerControlElement

	void setStatus(QString str, int msec = 3000);
	void setMarker(QPoint p, bool stayOnScreen = false);

	void msgInternal(const QString& msg, QColor textColor, const QString& icon, bool isScreenMsg = true);
	void msgInfo(const QString& msg, bool isScreenMsg = true);
	void msgError(const QString& msg, bool isScreenMsg = true);
	void msgWarning(const QString& msg, bool isScreenMsg = true);
	bool msgQuestion(const QString& msg);
	uint msec(); // miliseconds since start of the software

	void output(const QString& str, QColor c = QColor(0, 0, 0));
	void outputError(const QString& str);
	void outputInfo(const QString& str);
	void outputWarning(const QString& str);

	void ensureVisible(QRectF r);
	void ensureVisible(CraneIndex ci);

	void addTask(CraneIndex ci, Task* t);
	void onNextTask(CraneIndex ci, Task* current = nullptr);

	void onConnected();
	void onDisconnected();


	bool isReadyForAutoAndSemi(bool checkMode = true);
	void updateLabels();

    bool isLoaded(){ return mIsLoaded; }

    CraneIndex selectedCrane(){ return mSelectedCrane; }
    uint selectedPool(){ return mSelectedPool; }
    Line* line(){ return mLine; }

    bool isTouchscreen(){ return mIsTouchscreen; }

private slots:
	void onUpdate();
	void onUpdateSerialSetup();
	void onUpdateManager();

	void onPower();
    void onSimple(bool is = true);
	void onShutdown(QSessionManager&manager);

	// CONFIG
	//////////////////////////////////////////////////// Configuration
	void on_btnClearMarkers_clicked();

	void on_radioConfigModeManif_toggled(bool checked);

	void on_radioConfigModeLine_toggled(bool checked);

	void on_radioConfigModeSecurity_toggled(bool checked);

	void on_btnLineSave_clicked();

	void on_btnLinePoolAdd_clicked();

	void on_btnLinePoolRemove_clicked();

	void on_btnLinePoolDistCurrent_clicked();

	void on_btnLinePoolStore_clicked();

	//////////////////////////////////////////////////////// Manifacturing

	void on_btnManualCraneUp_pressed();

	void on_btnManualCraneUp_released();

	void on_btnManualCraneLeft_pressed();

	void on_btnManualCraneLeft_released();

	void on_btnManualCraneRight_pressed();

	void on_btnManualCraneRight_released();

	void on_btnManualCraneDown_pressed();

	void on_btnManualCraneDown_released();



	void on_btnManualCranePick_clicked();

	void on_btnManualCraneDrop_clicked();

	void on_btnInsertProduction_clicked();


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


	void on_btnTaskStopCurrent_clicked();

	void on_radioControlModeManual_toggled(bool checked);

	void on_radioControlModeSemiAuto_toggled(bool checked);

	void on_radioControlModeAuto_toggled(bool checked);

	void on_radioZoomH_toggled(bool checked);

	void on_readioZoomW_toggled(bool checked);

	void on_radioZoomBoth_toggled(bool checked);

	void on_radioZoomFree_toggled(bool checked);

	void on_sliderZoom_sliderMoved(int position);

	void on_checkBoxControlSim_toggled(bool checked);

	void on_sliderControlSimSpeed_valueChanged(int value);

	void on_btnManualCranePick0_clicked();

	void on_btnManualCraneDrop0_clicked();

	void on_btnManualAddPackage_clicked();

	void on_btnManualRemovePackage_clicked();

	void on_btnManualFreeCrane_clicked();

	void on_btnManualLoadCrane_clicked();

	void on_btnLockMode_clicked();

	void on_btnConfigUnlock_clicked();

	void on_btnPinUnlockSave_clicked();

	void on_btnPinConfigSave_clicked();

	void on_tabWidget_currentChanged(int tab);

	void on_btnManualCraneDropick_clicked();

	void on_btnLineCraneSave_clicked();

	void on_btnShowCraneFront_clicked();

	void on_btnShowCraneBack_clicked();

	void on_btnManifSelect_clicked();

	void on_radioConfigMainExactPool_toggled(bool checked);

	void on_radioConfigMainNextFreePool_toggled(bool checked);

	void on_radioConfigMainPrevFreePool_toggled(bool checked);

	void on_btnConfigStepAdd_clicked();

	void on_btnConfigStepRemove_clicked();

	void on_btnManifStepSave_clicked();

	void on_btnManifSave_clicked();

	void on_tableConfigManifSteps_itemSelectionChanged();

	void on_btnConfigStepInsert_clicked();

	void on_btnDebugControllerFreeMem_clicked();

	void on_btnDebugControllerReconect_clicked();


	void on_btnControlAutoRemove_clicked();

	void on_btnControlSemiRemove_clicked();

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

private:
	Ui::MainWindow *ui;

	void closeEvent(QCloseEvent * event);

};

extern MainWindow* gMainWindow;

#endif // MAINWINDOW_H
