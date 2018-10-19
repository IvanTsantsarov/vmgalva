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
    bool mIsChanged = true;
    bool mIsReload = false;
    unsigned int mTimeStatus = 0;
    Manifacture mRecipe;

    void setStatus(const QString& txt = "");
    void updateWidth();
    void promptSaving();
public:
    explicit DialogSimpleRecipe(QWidget *parent = nullptr);
    ~DialogSimpleRecipe();

    void loadRecipe(const QString& name);
    bool saveRecipe();
    void setChanged(bool is = true);

private slots:
    void on_btnRemove_clicked();

    void on_btnAdd_clicked();

    void on_comboRecepies_currentIndexChanged(int index);

    void on_btnSave_clicked();

    void on_btnCancel_clicked();

private:
    Ui::DialogSimpleRecipe *ui;
private slots:
    void onUpdateStatus();
    void onOperationChanged(int index);
    void onTimeChanged(const QTime &time);

};

#endif // DIALOGSIMPLERECIPE_H
