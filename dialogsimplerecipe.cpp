#include <QPushButton>
#include <QTimeEdit>

#include "dialogsimplerecipe.h"
#include "ui_dialogsimplerecipe.h"
#include "guitools.h"
#include "mainwindow.h"
#include "logger.h"
#include "manifacture.h"



DialogSimpleRecipe::DialogSimpleRecipe(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogSimpleRecipe)
{
    ui->setupUi(this);


    QPushButton* btn = ui->buttonBox->button(QDialogButtonBox::Ok);
    btn->setText("Запази");
    btn->setIcon(QIcon(":/res/ok.png"));

    btn = ui->buttonBox->button(QDialogButtonBox::Cancel);
    btn->setText("Отказ");
    btn->setIcon(QIcon(":/res/cancel.png"));

    GuiTools::setPushIcons( ui->btnAdd, "plus.png", "plus.png", 50, 50 );
    GuiTools::setPushIcons( ui->btnRemove, "minus.png", "minus.png", 50, 50 );


    // GuiTools::setPushIcons(, "",)

}

DialogSimpleRecipe::~DialogSimpleRecipe()
{
    delete ui;
}

int DialogSimpleRecipe::addStep(Manifacture* m)
{
    int row = ui->tableSteps->rowCount();
    ui->tableSteps->setRowCount(row+1);


    QComboBox* combo = new QComboBox(ui->tableSteps);
    for( int i = (int)Pool::Operation::None; i < (int)Pool::Operation::Last; i ++)
    {
        Pool::Operation op = (Pool::Operation)i;
        combo->addItem(QIcon(Pool::svgName(op)), Pool::opName(op), i);
    }
    ui->tableSteps->setCellWidget(row, 0, combo );

    QTimeEdit* te = new QTimeEdit(ui->tableSteps);
    ui->tableSteps->setCellWidget(row, 1, te );

    if( m )
    {
        Manifacture::Step s = m->at(row);
        combo->setCurrentIndex( (int) s.operation());
        te->setTime(s.toTime());
    }

    return row;
}


void DialogSimpleRecipe::on_btnAdd_clicked()
{
    addStep();
}


void DialogSimpleRecipe::on_btnRemove_clicked()
{
    int row = ui->tableSteps->currentRow();
    if( row < 0)
        return;

    QComboBox* combo = (QComboBox*) ui->tableSteps->cellWidget(row, 0);
    QString op = Pool::opName((Pool::Operation)combo->currentData().toInt());

    if( !gMainWindow->msgQuestion( QString("Сигурни ли сте, че искате да изтриете стъпка %1 (%2)").arg(row+1).arg(op)) )
            return;

    ui->tableSteps->removeRow(row);
}

