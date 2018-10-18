#ifndef DIALOGSIMPLERECIPE_H
#define DIALOGSIMPLERECIPE_H

#include <QDialog>
#include "manifacture.h"
#include <QTimer>

class QTableWidgetItem;
class Manifacture;

namespace Ui {
class DialogSimpleRecipe;
}

class DialogSimpleRecipe : public QDialog
{
    Q_OBJECT

    QTimer mTimer;
    int addStep(Manifacture* m = nullptr);
    bool mIsChanged = false;
    bool mIsReload = false;
    unsigned int mTimeStatus = 0;
    Manifacture mRecipe;

    void setStatus(const QString& txt = "");
    void updateWidth();
public:
    explicit DialogSimpleRecipe(QWidget *parent = nullptr);
    ~DialogSimpleRecipe();

    void loadRecipe(const QString& name);
    bool saveRecipe();

private slots:
    void on_btnRemove_clicked();

    void on_btnAdd_clicked();

    void on_tableSteps_cellChanged(int row, int column);

    void on_comboRecepies_currentIndexChanged(int index);

    void on_btnSave_clicked();

    void on_btnCancel_clicked();

private:
    Ui::DialogSimpleRecipe *ui;
private slots:
    void onUpdateStatus();
};

#endif // DIALOGSIMPLERECIPE_H
