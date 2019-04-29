#include <QPushButton>
#include <QSettings>
#include <QScrollBar>

#include "dialogrecipe.h"
#include "ui_dialogrecipe.h"
#include "guitools.h"
#include "dialogname.h"
#include "mainwindow.h"
#include "logger.h"
#include "line.h"

#define UPDATE_STATUS_INTERVAL 300
#define STATUS_TIMEOUT 3000

#define DIALOG_RECIPE_NAME "Рецепта"

ComboOp::ComboOp(DialogRecipe* dlgRecipe, QWidget *parent) : QComboBox(parent), mDlgRecipe(dlgRecipe)
{
    Q_ASSERT(mDlgRecipe);

}

void ComboOp::onPoolChanged(int index)
{
    setEnabled(index < 2);
    mDlgRecipe->setChanged(true);
}

TimeEditStep::TimeEditStep(QWidget *parent) : QTimeEdit(parent)
{

}

DialogRecipe::DialogRecipe(bool isChoice, Line* line, QWidget *parent) :
    QDialog(parent),
    mLine(line),
    mIsChoice(isChoice),
    ui(new Ui::DialogRecipe)
{
    Q_ASSERT(mLine);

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

    ui->tableSteps->setEnabled(!mIsChoice);
}

void DialogRecipe::updateWidth()
{
    int cc = ui->tableSteps->columnCount();

    if( !cc) {
        return;
    }

    int border = 4;
    int w = ui->tableSteps->width() -
            border -
            ui->tableSteps->verticalHeader()->width() -
            (ui->tableSteps->verticalScrollBar()->isVisible() ? ui->tableSteps->verticalScrollBar()->width() : 0);

    int cw = w / cc;

    for( int i = 0; i < cc; i ++) {
        ui->tableSteps->setColumnWidth(i, cw);
    }

}

DialogRecipe::~DialogRecipe()
{
    delete ui;
}

void DialogRecipe::editRecipe(Line *line, QWidget *parent)
{
    DialogRecipe dlg( false, line, parent );
    dlg.exec();
}

Recipe *DialogRecipe::getRecipe(Line *line, QWidget *parent)
{
    DialogRecipe dlg( true, line, parent );
    dlg.exec();
    if( !dlg.mIsStart ) {
        return nullptr;
    }

    return new Recipe( dlg.mRecipe );
}

void DialogRecipe::loadRecipe(const QString &name)
{
    if( !mRecipe.load(name))
        return;

    ui->tableSteps->setRowCount(0);
    for( uint i = 0; i < mRecipe.count(); i ++ )
        addStep(&mRecipe);

    updateWidth();
}

bool DialogRecipe::promptName()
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

bool DialogRecipe::saveRecipe(bool isSaveAs)
{
    if( ui->tableSteps->rowCount() == 0 )
    {
        setStatus("Рецептата е празна!");
        return false;
    }

    if( isSaveAs || mRecipe.name().isEmpty() )
    {
        if( !promptName() )
            return false;
    }

    mRecipe.clear();
    for( int i = 0; i < ui->tableSteps->rowCount(); i ++)
    {
        QComboBox* comboPool = reinterpret_cast<QComboBox*>( ui->tableSteps->cellWidget(i, 0) );
        int pool = comboPool->currentIndex() - 2;

        QComboBox* cb = reinterpret_cast<QComboBox*>( ui->tableSteps->cellWidget(i, 1) );
        Pool::Operation op = static_cast<Pool::Operation>( cb->currentIndex() );

        QTimeEdit* te = reinterpret_cast<QTimeEdit*>( ui->tableSteps->cellWidget(i, 2) );
        QTime tm = te->time();
        if( !tm.second() && !tm.minute() && Pool::Operation::Loading != op )
        {
            setStatus(QString("Стъпка %1 е с нулево време!").arg(i+1));
            ui->tableSteps->cellWidget(i, 2)->setFocus();
            mRecipe.clear();
            return false;
        }

        Recipe::Step s(op, pool, static_cast<uint>(tm.minute()* 60 + tm.second()) );
        mRecipe.add(s);
    }

    // if last operation is not loading - add one
    if( mRecipe.last().operation() != Pool::Operation::Loading)
    {
        Recipe::Step s(Pool::Operation::Loading, 0, 0 );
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

void DialogRecipe::setChanged(bool is)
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

int DialogRecipe::addStep(Recipe* r)
{
    int row = ui->tableSteps->rowCount();
    ui->tableSteps->setRowCount(row+1);

    // add direction column (column 0)
    QComboBox* comboPool = new QComboBox( ui->tableSteps );
    comboPool->addItem("Предишна свободна (-)");
    comboPool->addItem("Следваща свободна (+)");
    for( uint i = 0; i < mLine->poolsCount(); i ++) {
        Pool::Operation op = mLine->pool(i)->operation();
        comboPool->addItem(QIcon(Pool::svgName(op)),
                           QString("%1 (%2)").arg(i).arg(Pool::opName(op)));
    }
    ui->tableSteps->setCellWidget(row, 0, comboPool );


    // fill combo in cell with operations (column 1)
    ComboOp* comboOp = new ComboOp(this, ui->tableSteps);
    for( int i = static_cast<int>(Pool::Operation::None); i < static_cast<int>(Pool::Operation::Last); i ++)
    {
        Pool::Operation op = static_cast<Pool::Operation>(i);
        comboOp->addItem(QIcon(Pool::svgName(op)), Pool::opName(op), i);
        comboOp->setEnabled(!mIsChoice);
    }
    ui->tableSteps->setCellWidget(row, 1, comboOp );
    connect(comboOp, SIGNAL(currentIndexChanged(int)), this, SLOT(onOperationChanged(int)) );

    // connect comboPool from prev column to comboOp
    connect(comboPool, SIGNAL(currentIndexChanged(int)), comboOp, SLOT(onPoolChanged(int)) );

    // add time widget (column 3)
    TimeEditStep* te = new TimeEditStep(ui->tableSteps);
    te->setDisplayFormat("mm:ss");
    ui->tableSteps->setCellWidget(row, 2, te );
    connect(te, SIGNAL(timeChanged(const QTime)), this, SLOT(onTimeChanged(const QTime)) );
    te->setEnabled(!mIsChoice);

    if( r )
    {
        // Init from recipe
        Recipe::Step s = r->at( static_cast<uint>(row) );
        comboPool->setCurrentIndex( s.poolRaw() + 2 );
        comboOp->setCurrentIndex( static_cast<int>( s.operation() ));
        te->setTime(s.toTime());
    }

    updateWidth();
    return row;
}

void DialogRecipe::setStatus(const QString &txt, bool isError)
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


void DialogRecipe::on_btnAdd_clicked()
{
    addStep();
    setChanged();
}


void DialogRecipe::on_btnRemove_clicked()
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


void DialogRecipe::on_comboRecepies_currentIndexChanged(int index)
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

void DialogRecipe::on_btnCancel_clicked()
{
    if( !mIsChoice ) {
        promptSaving();
    }

    close();
}

void DialogRecipe::resizeEvent(QResizeEvent *e)
{
    updateWidth();
}

void DialogRecipe::onUpdateStatus()
{
    if( mTimeStatus && gLog.msecReal() > mTimeStatus)
    {
        ui->editStatus->clear();
        mTimeStatus = 0;
    }
}

void DialogRecipe::onOperationChanged(int index)
{
    setChanged();
}

void DialogRecipe::onDirChanged(int index)
{
    setChanged();
}

void DialogRecipe::onNumChanged(int index)
{
    setChanged();
}


void DialogRecipe::onTimeChanged(const QTime &time)
{
    setChanged();
}


bool DialogRecipe::promptSaving()
{
    if( mIsChanged && gMainWindow->msgQuestion("Текущата рецепта е променена. Желаете ли да я запазите?"))
        return saveRecipe();

    if( !ui->comboRecepies->currentIndex() )
        refreshRecipies();
    return true;
}

void DialogRecipe::refreshRecipies(bool saveCurrentIndex)
{
    if( mIsRefreshingRecipies )
        return;

    mIsRefreshingRecipies = true;

    int currentIndex = ui->comboRecepies->currentIndex();
    ui->comboRecepies->clear();

    // load all recepies
    QStringList all = Recipe::files();

    foreach(QString file, all)
        ui->comboRecepies->addItem(file);

    if( currentIndex < 0 )
        currentIndex = 0;

    mIsRefreshingRecipies = false;
    if( saveCurrentIndex )
        ui->comboRecepies->setCurrentIndex(currentIndex);
}

void DialogRecipe::on_btnDeleteRecipe_clicked()
{
    QString name = mRecipe.name();

    QString path = RecipesSettingsPath + name + SETTINGS_EXT;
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

void DialogRecipe::on_btnSaveAs_clicked()
{
    saveRecipe(true);
}

void DialogRecipe::on_btnSave_clicked()
{
    saveRecipe();
}

void DialogRecipe::on_btnNew_clicked()
{
    if( promptName())
        ui->tableSteps->setRowCount(0);

    ui->comboRecepies->addItem(mRecipe.name());
    mIsRefreshingRecipies = true;
    ui->comboRecepies->setCurrentIndex(ui->comboRecepies->findText(mRecipe.name()));
    mIsRefreshingRecipies = false;

    if( !gMainWindow->msgQuestion( QString("Искате ли да се генерира обичайна рецепта?")) )
            return;

}


void DialogRecipe::on_btnStart_clicked()
{
    mIsStart = true;
    close();
}
