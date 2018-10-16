#ifndef DIALOGSIMPLERECIPE_H
#define DIALOGSIMPLERECIPE_H

#include <QDialog>

class QTableWidgetItem;
class Manifacture;

namespace Ui {
class DialogSimpleRecipe;
}

class DialogSimpleRecipe : public QDialog
{
    Q_OBJECT

    int addStep(Manifacture* m = nullptr);
public:
    explicit DialogSimpleRecipe(QWidget *parent = nullptr);
    ~DialogSimpleRecipe();

private slots:
    void on_btnRemove_clicked();

    void on_btnAdd_clicked();

private:
    Ui::DialogSimpleRecipe *ui;
};

#endif // DIALOGSIMPLERECIPE_H
