#include <QPushButton>
#include <QTimeEdit>
#include <QSettings>
#include <QScrollBar>

#include "dialogsimplerecipe.h"
#include "ui_dialogsimplerecipe.h"
#include "guitools.h"
#include "mainwindow.h"
#include "logger.h"

#define UPDATE_STATUS_INTERVAL 300
#define STATUS_TIMEOUT 3000


DialogSimpleRecipe::DialogSimpleRecipe(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogSimpleRecipe)
{
    ui->setupUi(this);


    ui->btnSave->setIcon(QIcon(":/res/ok.png"));
    ui->btnCancel->setIcon(QIcon(":/res/cancel.png"));

    GuiTools::setPushIcons( ui->btnAdd, "plus.png", "plus.png", 50, 50 );
    GuiTools::setPushIcons( ui->btnRemove, "minus.png", "minus.png", 50, 50 );

    // load all recepies
    QStringList all = Manifacture::files();

    int currentIndex = ui->comboRecepies->currentIndex();

    foreach(QString file, all)
        ui->comboRecepies->addItem(file);

    if( currentIndex < 0 )
        currentIndex = 0;

    ui->comboRecepies->setCurrentIndex(currentIndex);

    connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdateStatus()) );
    mTimer.start(UPDATE_STATUS_INTERVAL);

    ui->editStatus->setStyleSheet( "color: red;"
                                   "border:0px" );

    QFont f = ui->tableSteps->verticalHeader()->font();
    f.setPointSize(f.pointSize() * 1.2f);
    ui->tableSteps->verticalHeader()->setFont(f);

    updateWidth();
}

void DialogSimpleRecipe::updateWidth()
{
    int w = ui->tableSteps->width() -
            ui->tableSteps->columnWidth(1) -
            ui->tableSteps->verticalHeader()->width() -
            (ui->tableSteps->verticalScrollBar()->isVisible() ? ui->tableSteps->verticalScrollBar()->width() : 0);
    ui->tableSteps->setColumnWidth(0, w);

    ui->comboRecepies->setMinimumWidth( ui->editName->width() );
}

DialogSimpleRecipe::~DialogSimpleRecipe()
{
    delete ui;
}

void DialogSimpleRecipe::loadRecipe(const QString &name)
{
    if( !mRecipe.load(name))
        return;

    ui->tableSteps->setRowCount(0);
    for( int i = 0; i < mRecipe.count(); i ++ )
        addStep(&mRecipe);

    mIsChanged = false;

    updateWidth();
}

bool DialogSimpleRecipe::saveRecipe()
{
    if( ui->comboRecepies->currentIndex() == 0)
    {
        QString name = ui->editName->text().trimmed();
        if(name.isEmpty())
        {
            setStatus("Моля, въведете името на новата рецепта!");
            ui->editName->setFocus();
            return false;
        }

        mRecipe.create(name);
    }

    for( int i = 0; i < ui->tableSteps->rowCount(); i ++)
    {
        Pool::Operation op = (Pool::Operation) ((QComboBox*)ui->tableSteps->cellWidget(i, 0))->currentData().toInt();
        QTime tm = ((QTimeEdit*)ui->tableSteps->cellWidget(i, 1))->time();
        Manifacture::Step s(Manifacture::Step::Type::None, op, 0, tm.minute()* 60 + tm.second() );
        mRecipe.add(s);
    }


    bool result = mRecipe.save();
    if( result )
        setStatus(QString("Рецепта \"%1\" запазена успешно!").arg(mRecipe.name()));
    else
        setStatus(QString("Грешка при запазването на рецепта \"%1\"!").arg(mRecipe.name()));

    return result;
}

int DialogSimpleRecipe::addStep(Manifacture* m)
{
    int row = ui->tableSteps->rowCount();
    ui->tableSteps->setRowCount(row+1);

    // fill combo in cell with operations
    QComboBox* combo = new QComboBox(ui->tableSteps);
    for( int i = (int)Pool::Operation::None; i < (int)Pool::Operation::Last; i ++)
    {
        Pool::Operation op = (Pool::Operation)i;
        combo->addItem(QIcon(Pool::svgName(op)), Pool::opName(op), i);
    }
    ui->tableSteps->setCellWidget(row, 0, combo );

    QTimeEdit* te = new QTimeEdit(ui->tableSteps);
    te->setDisplayFormat("mm:ss");
    ui->tableSteps->setCellWidget(row, 1, te );

    if( m )
    {
        Manifacture::Step s = m->at(row);
        combo->setCurrentIndex( (int) s.operation());
        te->setTime(s.toTime());
    }

    updateWidth();
    return row;
}

void DialogSimpleRecipe::setStatus(const QString &txt)
{
    mTimeStatus = gLog.msec() + STATUS_TIMEOUT;
    ui->editStatus->setText(txt);
}


void DialogSimpleRecipe::on_btnAdd_clicked()
{
    addStep();
}


void DialogSimpleRecipe::on_btnRemove_clicked()
{
    int row = ui->tableSteps->currentRow();
    if( row < 0)
    {
        setStatus("Моля, първо изберете стъпка!");
        return;
    }

    QComboBox* combo = (QComboBox*) ui->tableSteps->cellWidget(row, 0);
    QString op = Pool::opName((Pool::Operation)combo->currentData().toInt());

    if( !gMainWindow->msgQuestion( QString("Сигурни ли сте, че искате да изтриете стъпка %1 (%2)").arg(row+1).arg(op)) )
            return;

    ui->tableSteps->removeRow(row);
}


void DialogSimpleRecipe::on_tableSteps_cellChanged(int row, int column)
{
    mIsChanged = true;
}

void DialogSimpleRecipe::on_comboRecepies_currentIndexChanged(int index)
{
    if( mIsChanged )
    {
        if( gMainWindow->msgQuestion("Текущата рецепта е променена. Желаете ли да запазите промените?"))
            saveRecipe();
    }

    ui->editName->setVisible(index == 0);

    if( index >= 1)
        loadRecipe(ui->comboRecepies->itemText(index));
    else
    if( index == 0)
        ui->tableSteps->setRowCount(0);
}

void DialogSimpleRecipe::on_btnSave_clicked()
{
    if( saveRecipe())
        close();
}

void DialogSimpleRecipe::on_btnCancel_clicked()
{
    if( mIsChanged )
    {
        if( gMainWindow->msgQuestion("Текущата рецепта е променена. Желаете ли да запазите промените?"))
        {
            if( !saveRecipe())
                return;
        }
    }

    close();
}

void DialogSimpleRecipe::onUpdateStatus()
{
    if( mTimeStatus && gLog.msec() > mTimeStatus)
    {
        ui->editStatus->clear();
        mTimeStatus = 0;
    }
}
