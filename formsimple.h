#ifndef FORMSIMPLE_H
#define FORMSIMPLE_H

#include <QWidget>
#include <QRadioButton>
#include <QTimer>
#include "Controller/Arduino/defines.h"

class Task;
class QProcess;
class QListWidgetItem;
class DialogLock;
class DialogMagnifier;
class Package;
class Recipe;

namespace Ui {
class FormSimple;
}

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

    bool checkAuto(bool checked);
    void operationNotAllowed();

    void mousePressEvent(QMouseEvent *event);
    DialogHelp* mHelp = nullptr;

    bool mIsLocked = true;
    bool mIsGameModeToggle = false;

    bool mIsAddRemoveHold = false;

    QProcess* mSimulator = nullptr;

    QColor mColorBack;
    bool mIsBlinking = false;

    DialogLock* mDlgLock = nullptr;
    Package* mCurrentPackage = nullptr;
    Recipe* mCurrentRecipe = nullptr;

    QTimer mTimerInfo;
    void updatePackageInfo(Package* package, const QString &info = QString() );

    QTimer mTimerTestRecipe;
    void updateComboRecipe();

    bool mIsAutoModeBlock = false;

    DialogMagnifier* mDlgMagnifier = nullptr;

    bool mIsInitialized = false;

    void updateSizes();

    QPixmap mPixOk, mPixOkMove, mPixOkWork, mPixImpossible;
    bool mIsBlinkAutoTime = false;

    QVector<QRadioButton*> mBtnsSelectCrane;

public:
    explicit FormSimple(Line* line, QWidget *parent = nullptr);
	~FormSimple();

    void showPause(bool is);
    bool isPaused(){ return mIsPaused; }
    bool isEnsureVisibleCrane();
    void removeEnsureVisible();
    bool isMM();

    void onNewTask(uint8_t ci, Task* t);
    void onCurrentTask(uint8_t ci, Task* current);
    void onEndTask(uint8_t ci, Task* current);


    void onCraneSelect();
    void onCraneClick();
    void onPoolClick();
    void onPoolDoubleClick();

    void showHelpArrow();

    void lock(bool is);
    bool locked(){ return mIsLocked; }

    void closeSimulator();

    void blink(const QColor& col);
    void blinkStop();

    DialogLock* dlgLock(){ return mDlgLock; }

    void refreshRecipes();

    void onAddToPool(uint poolIndex);
    void onRemoveFromPool(uint poolIndex);
    void onLockPool(uint poolIndex, bool isLock);
    void onRemovePackage(Package* pack);

    void updateBtnAutoFeed();
    void updateBtnAutoMove();

    void retranslate();
    void onCraneSelectUI(uint8_t craneIndex);

    void addCrane(int index);
    void removeCrane(int index);
private slots:

    void updatePackageInfoAuto();
    void onIncrementDipTime();
    void resizeEvent(QResizeEvent *);

    void on_btnStop_clicked();

    // Manual controll
    void on_btnSimpleManualUp_pressed();
    void on_btnSimpleManualUp_released();
    void on_btnSimpleManualDown_pressed();
    void on_btnSimpleManualDown_released();
    void on_btnSimpleManualLeft_pressed();
    void on_btnSimpleManualLeft_released();
    void on_btnSimpleManualRight_pressed();
    void on_btnSimpleManualRight_released();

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

    bool event(QEvent* e);
    void on_btnAutoFeed_clicked();

    void on_btnSimpleDip_pressed();

    void on_checkMagnifier_toggled(bool checked);

    void on_comboRecipe_currentIndexChanged(const QString &recipeName);

    void on_spinDrySeconds_valueChanged(int drySecs);

    void on_btnBlock_clicked();

    void on_btnHookRecipe_clicked();

    void on_btnAutoMove_clicked();

    void on_radioSimSpeed1_toggled(bool checked);

    void on_radioSimSpeed2_toggled(bool checked);

    void on_radioSimSpeed3_toggled(bool checked);

    void on_radioSimSpeed4_toggled(bool checked);

    void on_radioSimSpeed5_toggled(bool checked);

    void on_btnPoolCalib_clicked();


private:
	Ui::FormSimple *ui;
};

class CraneSelectRadio : public QRadioButton
{
    uint8_t mCraneIndex = 0;
    FormSimple* mFS = nullptr;
protected:
    void nextCheckState();
public:
     CraneSelectRadio( QWidget* group, FormSimple* fs, uint8_t craneIndex);


};


#endif // FORMSIMPLE_H
