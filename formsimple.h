#ifndef FORMSIMPLE_H
#define FORMSIMPLE_H

#include <QWidget>
#include "Controller/Arduino/defines.h"

class Task;
class QProcess;
class QListWidgetItem;
class DialogLock;

namespace Ui {
class FormSimple;
}

class QRadioButton;
class QPushButton;
class DialogHelp;

class Line;

class FormSimple : public QWidget
{
	Q_OBJECT

    Line* mLine = nullptr;

    void on_btnSimpleManual_pressed(int dirh, int dirv);
    void on_btnSimpleManual_released(int dirh, int dirv);

    void onModeChanged();


    QWidget* mTabs[3];
    bool mModeCanceled = false;
    bool mIsPaused = false;
    int mPickFromPool = -1;

    void checkAuto(bool checked);
    void operationNotAllowed();

    void mousePressEvent(QMouseEvent *event);
    DialogHelp* mHelp = nullptr;

    bool mIsLocked = true;
    bool mIsGameModeToggle = false;

    bool mIsAddRemoveHold = false;

    QProcess* mSimulator = nullptr;

    QColor mColorBack;
    bool mIsBlinking = false;

    DialogLock* mLock = nullptr;
public:
    explicit FormSimple(Line* line, QWidget *parent = nullptr);
	~FormSimple();

    void showPause(bool is);
    bool isPaused(){ return mIsPaused; }
    bool isEnsureVisibleCrane();
    bool isMM();

    void onNewTask(CraneIndex ci, Task* t);
    void onNextTask(CraneIndex ci, Task* current);

    void onCraneClick();
    void onPoolClick();
    void onPoolDoubleClick();

    void showHelpArrow();

    void lock(bool is);
    bool locked(){ return mIsLocked; }

    void closeSimulator();

    void blink(const QColor& col);
    void blinkStop();

private slots:
    void on_btnStop_clicked();

    // Manual controll
    void on_btnSimpleManualUp_pressed()     { on_btnSimpleManual_pressed ( 0, -1); }
    void on_btnSimpleManualUp_released()    { on_btnSimpleManual_released( 0, -1); }
    void on_btnSimpleManualDown_pressed()   { on_btnSimpleManual_pressed ( 0,  1); }
    void on_btnSimpleManualDown_released()  { on_btnSimpleManual_released( 0,  1); }
    void on_btnSimpleManualLeft_pressed()   { on_btnSimpleManual_pressed (-1,  0); }
    void on_btnSimpleManualLeft_released()  { on_btnSimpleManual_released(-1,  0); }
    void on_btnSimpleManualRight_pressed()  { on_btnSimpleManual_pressed ( 1,  0); }
    void on_btnSimpleManualRight_released() { on_btnSimpleManual_released( 1,  0); }

    void on_radioSControlManual_toggled(bool checked);

    void on_radioSControlSemi_toggled(bool checked);

    void on_radioSControlAuto_toggled(bool checked);

    void on_btnSimpleLoad_clicked();

    void on_btnSimpleReadyIn_clicked();

    void on_btnSimpleSink_clicked();

    void on_btnSimplePick_clicked();

    void on_btnSimpleDip_clicked();

    void on_btnSimpleReturn_clicked();

    void on_btnSimpleReadyOut_clicked();


    void on_btnCraneGotoInitial_clicked();

    void on_checkCraneM_toggled(bool checked);

    void on_btnRecipe_clicked();

    void on_btnCraneGotoInitialCancel_clicked();

    void on_btnSimpleManualFast_pressed();

    void on_btnSimpleManualFast_released();

    void on_checkManualFast_toggled(bool checked);

    void on_checkMovePackage_toggled(bool checked);

    void on_listTasks_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);

    void on_btnHelp_clicked();

    void on_checkSControlGame_toggled(bool checked);

    void on_checkAddRemovePackages_pressed();
    void on_checkAddRemovePackages_toggled(bool checked);
    void onAddRemovePackages();

private:
	Ui::FormSimple *ui;
};

#endif // FORMSIMPLE_H
