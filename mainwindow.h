#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QSessionManager>
#include <QSettings>
#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QResizeEvent>
#include <QTimer>
#include <QTime>
#include <QVector>
#include <QSplashScreen>


#define APPLICATION_NAME "vmGalva"
#define APPLICATION_VERSION "1.0"

#define SETTINGS_DIR "settings/"
#define SETTINGS_LINE_FILE "line.ini"
#define SETTINGS_LINE_PATH SETTINGS_DIR SETTINGS_LINE_FILE

#define SETTINGS_MANIF_EXT ".ini"


namespace Ui {
class MainWindow;
}

class QLabel;
class Crane;
class Line;
class Svg;
class Pool;
class Task;
class SceneMarker;
class Label;
class ControlElement;

class SceneView : public QGraphicsView
{
public:
	SceneView(QWidget*& widget);

protected:

	void scrollContentsBy ( int dx, int dy );
	void mouseMoveEvent ( QMouseEvent * event );
	void mousePressEvent( QMouseEvent* event );
	void wheelEvent(QWheelEvent *event);
};


class MainWindow : public QMainWindow
{
	Q_OBJECT

	friend class SceneView;

	QTimer mTimer;
	QTime mTime;
	QTimer mTimerUpdateSerial;

	QList<Svg*> mElementScenes;
	void updateScene();
	void onSceneMouseMove( QMouseEvent * mouseEvent);
	void onSceneMousePress( QMouseEvent * mouseEvent);
	QGraphicsRectItem* mBackground = nullptr;
	QGraphicsRectItem *mFloor = nullptr;

	SceneMarker* mMarker = nullptr;
	QList<SceneMarker*> mMarkers;
	QList<Label*> mLabels;
	Label* mMessageLabel = nullptr;
	uint mMessageTime = 0;

	QPointF pointToScene(const QPoint& fromWindow);
	QPoint pointToWindow(const QPointF& fromScene);

	void setupConfigTab();
	void setupControlTab();

	void checkStartRect();

	Pool* mSelectedPool = nullptr;

	QString mPinConfig;
	QString mPinControl;

	QLabel* mTimeLabel = nullptr;

	QString mSuPass;

	bool runRootShellCmd(QString cmd);
	void selectControlElement(ControlElement* e);

	void onPoolSelection();
	void onCraneSelection();

protected:
	bool event(QEvent *e);

public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();

	QGraphicsScene mScene;
	Line* mLine = nullptr;

	void resizeEvent(QResizeEvent* event);



	void registerElementScene(Svg* se);
	void unregisterElementScene(Svg* se);
	// void registerControlElement

	void setStatus(QString str, int msec = 3000);
	void setMarker(QPoint p, bool stayOnScreen = false);

	void msgInternal(const QString& msg, QColor textColor, const QString& icon);
	void msgInfo(const QString& msg);
	void msgError(const QString& msg);
	void msgWarning(const QString& msg);
	bool msgQuestion(const QString& msg);
	uint msec(); // miliseconds since start of the software

	void output(const QString& str, QColor c = QColor(0, 0, 0));
	void outputError(const QString& str);
	void outputInfo(const QString& str);
	void outputWarning(const QString& str);


	void ensureVisible(QRectF r, bool isCrane = false);

	void addTask(Crane* crane, Task* t);
	void onNextTask(Crane* crane, Task* current = nullptr);

	void onConnected();


	bool isReadyForAutoAndSemi(bool checkMode = true);
	void updateLabels();

	void chmod(QString path, QString mode);
private slots:
	void onUpdate();
	void onUpdateSerialSetup();
	void onPower();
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
	void on_comboManifName_activated(const QString &arg1);

	void on_btnManifSave_clicked();

	void on_btnManifPoolSave_clicked();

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

private:
	Ui::MainWindow *ui;

	void closeEvent(QCloseEvent * event);


};

extern MainWindow* gMainWindow;

#endif // MAINWINDOW_H
