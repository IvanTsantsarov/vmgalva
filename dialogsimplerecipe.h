#ifndef DIALOGSIMPLERECIPE_H
#define DIALOGSIMPLERECIPE_H

#include <QDialog>
#include "manifacture.h"

class QTableWidgetItem;
class Manifacture;

namespace Ui {
class DialogSimpleRecipe;
}

class DialogSimpleRecipe : public QDialog
{
    Q_OBJECT

    int addStep(Manifacture* m = nullptr);
    bool mIsChanged = false;
    bool mIsReload = false;
    Manifacture mRecipe;

    void setStatus(const QString& txt = "");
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
};

#endif // DIALOGSIMPLERECIPE_H
