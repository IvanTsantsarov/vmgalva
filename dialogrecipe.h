#ifndef DIALOGSIMPLERECIPE_H
#define DIALOGSIMPLERECIPE_H

#include <QDialog>
#include "recipe.h"
#include <QTimer>
#include <QTimeEdit>
#include <QComboBox>

class QTableWidgetItem;
class Recipe;

namespace Ui {
class DialogRecipe;
}

class ComboOp : public QComboBox
{
    void wheelEvent(QWheelEvent *event)    { event->ignore();    }
public:
    ComboOp(QWidget* parent = nullptr) : QComboBox(parent) {}
};

class TimeEditStep : public QTimeEdit
{
    void wheelEvent(QWheelEvent *event)    { event->ignore();    }
public:
    TimeEditStep(QWidget* parent = nullptr) : QTimeEdit(parent) {}
};


class DialogRecipe : public QDialog
{
    Q_OBJECT

    int mPoolsCount = 0;

    QTimer mTimer;
    int addStep(Recipe* r = nullptr);
    bool mIsChanged = false;
    bool mIsReload = false;
    bool mIsRefreshingRecipies = false;
    unsigned int mTimeStatus = 0;
    int mLastRecipeIndex = 0;

    bool mIsChoice = false;
    Recipe mRecipe;

    void setStatus(const QString& txt = "", bool isError = true);
    void updateWidth();
    bool promptSaving();
    bool promptName();
    void refreshRecipies(bool saveCurrentIndex = true);
public:
    explicit DialogRecipe(bool isChoice, int poolsCount, QWidget *parent = nullptr);
    ~DialogRecipe();

    void loadRecipe(const QString& name);
    bool saveRecipe(bool isSaveAs = false);
    void setChanged(bool is = true);


private slots:
    void on_btnRemove_clicked();

    void on_btnAdd_clicked();

    void on_comboRecepies_currentIndexChanged(int index);

    void on_btnSave_clicked();

    void on_btnCancel_clicked();

private:
    void resizeEvent(QResizeEvent *e);
    Ui::DialogRecipe *ui;
private slots:
    void onUpdateStatus();
    void onOperationChanged(int index);
    void onDirChanged(int index);
    void onNumChanged(int index);
    void onTimeChanged(const QTime &time);

    void on_btnDeleteRecipe_clicked();
    void on_btnSaveAs_clicked();
    void on_btnNew_clicked();
};

#endif // DIALOGSIMPLERECIPE_H
