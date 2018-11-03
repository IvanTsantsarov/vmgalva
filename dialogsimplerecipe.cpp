#include <QPushButton>
#include <QSettings>
#include <QScrollBar>

#include "dialogsimplerecipe.h"
#include "ui_dialogsimplerecipe.h"
#include "guitools.h"
#include "dialogname.h"
#include "mainwindow.h"
#include "logger.h"

#define UPDATE_STATUS_INTERVAL 300
#define STATUS_TIMEOUT 3000

#define DIALOG_RECIPE_NAME "Рецепта"

DialogSimpleRecipe::DialogSimpleRecipe(bool isChoice, QWidget *parent) :
    QDialog(parent),
    mIsChoice(isChoice),
    ui(new Ui::DialogSimpleRecipe)
{
    ui->setupUi(this);

    ui->btnSave->setIcon(QIcon(":/res/ok.png"));
    ui->btnSaveAs->setIcon(QIcon(":/res/copy.png"));
    ui->btnCancel->setIcon(QIcon(":/res/cancel.png"));
    ui->btnNew->setIcon(QIcon(":/res/empty.png"));


    GuiTools::setPushIcons( ui->btnStart, "start_flag.png", "start_flag.png", 50, 50 );
    GuiTools::setPushIcons( ui->btnAdd, "plus.png", "plus.png", 50, 50 );
    GuiTools::setPushIcons( ui->btnRemove, "minus.png", "minus.png", 50, 50 );

    int h = ui->comboRecepies->height();
    refreshRecipies();

    connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdateStatus()) );
    mTimer.start(UPDATE_STATUS_INTERVAL);

    QFont f = ui->tableSteps->verticalHeader()->font();
    f.setPointSize(f.pointSize() * 1.2f);
    ui->tableSteps->verticalHeader()->setFont(f);


    setStatus("Добре дошли в редактора на рецепти!", false);

    updateWidth();

    ui->comboRecepies->setCurrentIndex(-1);
    if( ui->comboRecepies->count() )
    {
        ui->comboRecepies->setCurrentIndex(0);
        updateWidth();
    }

    ui->btnRemove->setVisible(!mIsChoice);
    ui->btnAdd->setVisible(!mIsChoice);
    ui->btnNew->setVisible(!mIsChoice);
    ui->btnSave->setVisible(!mIsChoice);
    ui->btnSaveAs->setVisible(!mIsChoice);
    ui->btnDeleteRecipe->setVisible(!mIsChoice);
    ui->btnStart->setVisible(mIsChoice);

    if(!mIsChoice)
        ui->horizontalLayoutMenu->removeItem(ui->horizontalSpacerMenu);
}

void DialogSimpleRecipe::updateWidth()
{
    int border = 4;
    int w = ui->tableSteps->width() -
            border -
            ui->tableSteps->columnWidth(1) -
            ui->tableSteps->verticalHeader()->width() -
            (ui->tableSteps->verticalScrollBar()->isVisible() ? ui->tableSteps->verticalScrollBar()->width() : 0);
    ui->tableSteps->setColumnWidth(0, w);

    //ui->comboRecepies->setMinimumWidth( ui->editName->width() );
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

    updateWidth();
}

bool DialogSimpleRecipe::promptName()
{
    DialogName dn("Въведете име на рецептата", this);
    if( !dn.run())
        return false;

    QString name = dn.str();
    if(name.isEmpty())
    {
        setStatus("Името на новата рецепта е празно!");
        return false;
    }

    if( ui->comboRecepies->findText(name) >= 0 )
    {
        setStatus("Рецепта с това име вече съществува!");
        return false;
    }

    mRecipe.create(name);
    return true;
}

bool DialogSimpleRecipe::saveRecipe(bool isSaveAs)
{
    if( ui->tableSteps->rowCount() == 0 )
    {
        setStatus("Рецептата е празна!");
        return false;
    }

    if( isSaveAs )
    {
        if( !promptName() )
            return false;
    }

    mRecipe.clear();
    for( int i = 0; i < ui->tableSteps->rowCount(); i ++)
    {
        Pool::Operation op = (Pool::Operation) ((QComboBox*)ui->tableSteps->cellWidget(i, 0))->currentData().toInt();
        if( Pool::Operation::None == op )
        {
            setStatus(QString("Стъпка %1 е празна!").arg(i+1));
            ui->tableSteps->cellWidget(i, 0)->setFocus();
            mRecipe.clear();
            return false;
        }

        QTime tm = ((QTimeEdit*)ui->tableSteps->cellWidget(i, 1))->time();
        if( !tm.second() && !tm.minute() && Pool::Operation::Loading != op )
        {
            setStatus(QString("Стъпка %1 е с нулево време!").arg(i+1));
            ui->tableSteps->cellWidget(i, 1)->setFocus();
            mRecipe.clear();
            return false;
        }

        Manifacture::Step s(Manifacture::Step::Type::None, op, 0, tm.minute()* 60 + tm.second() );
        mRecipe.add(s);
    }

    // if last operation is not loading - add one
    if( mRecipe.last().operation() != Pool::Operation::Loading)
    {
        Manifacture::Step s(Manifacture::Step::Type::None, Pool::Operation::Loading, 0, 0 );
        mRecipe.add(s);
    }


    bool result = mRecipe.save();
    if( result )
    {
        setStatus(QString("Рецепта \"%1\" запазена успешно!").arg(mRecipe.name()), false);
        setChanged(false);
        ui->btnDeleteRecipe->setEnabled(true);
        refreshRecipies(!isSaveAs);
        int index = ui->comboRecepies->findText(mRecipe.name());
        ui->comboRecepies->setCurrentIndex(index);
    }
    else
        setStatus(QString("Грешка при запазването на рецепта \"%1\"!").arg(mRecipe.name()));

    return result;
}

void DialogSimpleRecipe::setChanged(bool is)
{
    if( mIsRefreshingRecipies )
        return;

    if( is == mIsChanged)
        return;

    ui->btnSave->setEnabled(is);

    mIsChanged = is;
    QString title = DIALOG_RECIPE_NAME;
    title += " ";

    if( mRecipe.name().isEmpty() )
        title += "<Нова>";
    else
        title += mRecipe.name();

    if( is )
        title += " *";

    setWindowTitle(title);
}

int DialogSimpleRecipe::addStep(Manifacture* m)
{
    int row = ui->tableSteps->rowCount();
    ui->tableSteps->setRowCount(row+1);

    // fill combo in cell with operations
    ComboOp* combo = new ComboOp(ui->tableSteps);
    for( int i = (int)Pool::Operation::None; i < (int)Pool::Operation::Last; i ++)
    {
        Pool::Operation op = (Pool::Operation)i;
        combo->addItem(QIcon(Pool::svgName(op)), Pool::opName(op), i);
        combo->setEnabled(!mIsChoice);
    }
    ui->tableSteps->setCellWidget(row, 0, combo );
    connect(combo, SIGNAL(currentIndexChanged(int)), this, SLOT(onOperationChanged(int)) );


    TimeEditStep* te = new TimeEditStep(ui->tableSteps);
    te->setDisplayFormat("mm:ss");
    ui->tableSteps->setCellWidget(row, 1, te );
    connect(te, SIGNAL(timeChanged(const QTime)), this, SLOT(onTimeChanged(const QTime)) );
    te->setEnabled(!mIsChoice);

    if( m )
    {
        Manifacture::Step s = m->at(row);
        combo->setCurrentIndex( (int) s.operation());
        te->setTime(s.toTime());
    }

    updateWidth();
    return row;
}

void DialogSimpleRecipe::setStatus(const QString &txt, bool isError)
{
    if( isError )
        ui->editStatus->setStyleSheet( "color: red;"
                                       "border:0px" );
    else
        ui->editStatus->setStyleSheet( "color: blue;"
                                       "border:0px" );


    mTimeStatus = gLog.msecReal() + STATUS_TIMEOUT;
    ui->editStatus->setText(txt);
}


void DialogSimpleRecipe::on_btnAdd_clicked()
{
    addStep();
    setChanged();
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

    setChanged();
}


void DialogSimpleRecipe::on_comboRecepies_currentIndexChanged(int index)
{
    ui->btnDeleteRecipe->setEnabled(index >= 0);

    if( mIsRefreshingRecipies || index < 0)
        return;

    if( !promptSaving())
    {
        mIsRefreshingRecipies = true;
        ui->comboRecepies->setCurrentIndex(mLastRecipeIndex);
        mIsRefreshingRecipies = false;
        return;
    }

    mLastRecipeIndex = index;

    loadRecipe(ui->comboRecepies->itemText(index));

    setChanged(false);
}

void DialogSimpleRecipe::on_btnCancel_clicked()
{
    promptSaving();
    close();
}

void DialogSimpleRecipe::resizeEvent(QResizeEvent *e)
{
    updateWidth();
}

void DialogSimpleRecipe::onUpdateStatus()
{
    if( mTimeStatus && gLog.msecReal() > mTimeStatus)
    {
        ui->editStatus->clear();
        mTimeStatus = 0;
    }
}

void DialogSimpleRecipe::onOperationChanged(int index)
{
    setChanged();
}

void DialogSimpleRecipe::onTimeChanged(const QTime &time)
{
    setChanged();
}


bool DialogSimpleRecipe::promptSaving()
{
    if( mIsChanged && gMainWindow->msgQuestion("Текущата рецепта е променена. Желаете ли да я запазите?"))
        return saveRecipe();

    if( !ui->comboRecepies->currentIndex() )
        refreshRecipies();
    return true;
}

void DialogSimpleRecipe::refreshRecipies(bool saveCurrentIndex)
{
    if( mIsRefreshingRecipies )
        return;

    mIsRefreshingRecipies = true;

    int currentIndex = ui->comboRecepies->currentIndex();
    ui->comboRecepies->clear();

    // load all recepies
    QStringList all = Manifacture::files();

    foreach(QString file, all)
        ui->comboRecepies->addItem(file);

    if( currentIndex < 0 )
        currentIndex = 0;

    mIsRefreshingRecipies = false;
    if( saveCurrentIndex )
        ui->comboRecepies->setCurrentIndex(currentIndex);
}

void DialogSimpleRecipe::on_btnDeleteRecipe_clicked()
{
    QString name = mRecipe.name();

    QString path = ManifSettingsPath + name + SETTINGS_EXT;
    QFile f(path);

    if( !f.exists() )
    {
        ui->tableSteps->setRowCount(0);
        ui->comboRecepies->removeItem(ui->comboRecepies->currentIndex());
        return;
    }

    if( !gMainWindow->msgQuestion( QString("Искате да изтриете рецепта %1?").arg(name) ) )
        return;

    if( !f.remove() )
        setStatus(QString("Грешка при изтриването на рецепта %1!").arg(name));
    else
    {
        setStatus(QString("Рецепта %1 изтрита успешно!").arg(name), false);
        ui->btnDeleteRecipe->setEnabled(true);
    }


    refreshRecipies();
}

void DialogSimpleRecipe::on_btnSaveAs_clicked()
{
    saveRecipe(true);
}

void DialogSimpleRecipe::on_btnSave_clicked()
{
    saveRecipe();
}

void DialogSimpleRecipe::on_btnNew_clicked()
{
    if( promptName())
        ui->tableSteps->setRowCount(0);

    ui->comboRecepies->addItem(mRecipe.name());
    mIsRefreshingRecipies = true;
    ui->comboRecepies->setCurrentIndex(ui->comboRecepies->findText(mRecipe.name()));
    mIsRefreshingRecipies = false;
}
