#ifndef DIALOGSIMPLERECIPE_H
#define DIALOGSIMPLERECIPE_H

#include <QDialog>
#include "manifacture.h"
#include <QTimer>
#include <QTimeEdit>
#include <QComboBox>

class QTableWidgetItem;
class Manifacture;

namespace Ui {
class DialogSimpleRecipe;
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


class DialogSimpleRecipe : public QDialog
{
    Q_OBJECT

    QTimer mTimer;
    int addStep(Manifacture* m = nullptr);
    bool mIsChanged = false;
    bool mIsReload = false;
    bool mIsRefreshingRecipies = false;
    unsigned int mTimeStatus = 0;
    int mLastRecipeIndex = 0;

    bool mIsChoice = false;
    Manifacture mRecipe;

    void setStatus(const QString& txt = "", bool isError = true);
    void updateWidth();
    bool promptSaving();
    bool promptName();
    void refreshRecipies(bool saveCurrentIndex = true);
public:
    explicit DialogSimpleRecipe(bool isChoice, QWidget *parent = nullptr);
    ~DialogSimpleRecipe();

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
    Ui::DialogSimpleRecipe *ui;
private slots:
    void onUpdateStatus();
    void onOperationChanged(int index);
    void onTimeChanged(const QTime &time);

    void on_btnDeleteRecipe_clicked();
    void on_btnSaveAs_clicked();
    void on_btnNew_clicked();
};

#endif // DIALOGSIMPLERECIPE_H
