#ifndef DIALOGSIMPLERECIPE_H
#define DIALOGSIMPLERECIPE_H

#include <QWheelEvent>
#include <QDialog>
#include "recipe.h"
#include <QTimer>
#include <QTimeEdit>
#include <QComboBox>
#include <QPushButton>

class QTableWidgetItem;
class Recipe;

namespace Ui {
class DialogRecipe;
}

class DialogRecipe;
class ComboType : public QComboBox
{
    Q_OBJECT

    DialogRecipe* mDlgRecipe = nullptr;

    ComboType* mComboOp = nullptr;
    ComboType* mComboPool = nullptr;
    bool mIsVisibleBug = true;
    void paintEvent(QPaintEvent * e);

    bool mIsReadonly = false;
    void wheelEvent(QWheelEvent *event)    { event->ignore(); }
    void mousePressEvent(QMouseEvent *event)    {
        if(mIsReadonly) event->ignore();
        else QComboBox::mousePressEvent(event);
    }
    void keyPressEvent(QKeyEvent *event) {
        if(mIsReadonly) event->ignore();
        else QComboBox::keyPressEvent(event);
    }

public:
    ComboType(DialogRecipe* dlgRecipe = nullptr, ComboType *comboOp = nullptr, ComboType *comboPool = nullptr, QWidget* parent = nullptr);
    void setVisibleBug(bool is)
    {
        QWidget::setVisible(is);
        mIsVisibleBug = is;
    }

    void setReadOnly(bool is) {
        mIsReadonly = is;
        if( is ) {
            setFocusPolicy(Qt::FocusPolicy::NoFocus);
        } else {
            setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        }
    }


public slots:
    void onChanged(int index);
};

class PushButtonType : public QPushButton
{
    Q_OBJECT

    DialogRecipe* mDlgRecipe = nullptr;

    bool mIsReadonly = false;
    void mousePressEvent(QMouseEvent *event)    {
        if(mIsReadonly) event->ignore();
        else QPushButton::mousePressEvent(event);
    }

    void keyPressEvent(QKeyEvent *event)    { if(mIsReadonly) event->ignore(); }

public:
    PushButtonType(DialogRecipe* dlgRecipe, QWidget* parent = nullptr);
    void setReadOnly(bool is) {
        mIsReadonly = is;
        if( is ) {
            setFocusPolicy(Qt::FocusPolicy::NoFocus);
        } else {
            setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        }
    }
public slots:
    void onToggled(bool checked);
};


class TimeEditStep : public QTimeEdit
{
    Q_OBJECT

    void wheelEvent(QWheelEvent *event)    { event->ignore(); }

    DialogRecipe* mDlgRecipe = nullptr;
    TimeEditStep* mTeRef = nullptr;

public:
    TimeEditStep(QWidget* parent, DialogRecipe *dlg, TimeEditStep *ref);

    void setReadOnly(bool is) {
        if( is ) {
            setFocusPolicy(Qt::FocusPolicy::NoFocus);
        } else {
            setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        }
        QTimeEdit::setReadOnly(is);
    }

    void updateColor();
public slots:
    void changed(const QTime &time);

};

class Line;

class DialogRecipe : public QDialog
{
    Q_OBJECT

    Line* mLine = nullptr;
    Pool* mPool = nullptr;

    QTimer mTimer;
    int addStep(int insertAfter = -1, Recipe* r = nullptr);
    bool mIsChanged = false;
    bool mIsReload = false;
    bool mIsRefreshingRecipies = false;
    unsigned int mTimeStatus = 0;
    int mLastRecipeIndex = 0;

    QList<int> mOperations; // available operations

    bool mIsChoice = false;
    bool mIsStart = false;
    bool mIsLoading = false;
    bool mIsRecipeNameChanged = false;
    bool mIsInit = false;
    Recipe mRecipe;

    void setStatus(const QString& txt = "", bool isError = true);
    void updateWidth();
    bool promptSaving();
    bool promptName();
    void refreshRecipies(bool saveCurrentIndex = true);
    bool checkRecipe();

    explicit DialogRecipe(bool isChoice, Line *line, Pool* pool, QWidget *parent = nullptr, const QString& name = QString() );
    ~DialogRecipe();

public:

    static bool editRecipe(Line* line, QWidget *parent = nullptr);
    static Recipe* getRecipe(Line* line, QWidget *parent = nullptr, const QString &name = QString() );
    static Recipe* hookRecipe( Line* line, Pool* pool, QWidget* parent = nullptr, const QString &name = QString());

    void loadRecipe(const QString& name);
    bool saveRecipe(bool isSaveAs = false);
    void setChanged(bool is = true);
    bool noRecipe();

    Recipe* cloneRecipe();

private:
    void resizeEvent(QResizeEvent *e);
    Ui::DialogRecipe *ui;

private slots:
    void onReload();
    void onUpdateStatus();
    void onOperationChanged(int index);
    void onPoolChanged(int index);
    void onDirChanged(int index);
    void onNumChanged(int index);
    void onTimeChanged(const QTime &time);
    void onIsDipChanged(int state);

    void on_btnRemove_clicked();
    void on_btnAdd_clicked();
    void on_comboRecepies_currentIndexChanged(int index);
    void on_btnSave_clicked();
    void on_btnCancel_clicked();
    void on_btnDeleteRecipe_clicked();
    void on_btnSaveAs_clicked();
    void on_btnNew_clicked();
    void on_btnStart_clicked();
    void on_spinDrySec_valueChanged(int arg1);
    void on_comboCurrentStep_currentIndexChanged(int index);
    void on_btnCurrentStepFinished_toggled(bool checked);
};

#endif // DIALOGSIMPLERECIPE_H
