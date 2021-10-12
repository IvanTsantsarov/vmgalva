#include <QPushButton>
#include <QSettings>
#include <QScrollBar>
#include <QSpinBox>
#include <QFile>
#include "ui_dialogrecipe.h"

#include "dialogrecipe.h"
#include "guitools.h"
#include "dialogname.h"
#include "mainwindow.h"
#include "logger.h"
#include "line.h"
#include "os.h"
#include "clock.h"

#define UPDATE_STATUS_INTERVAL 300
#define STATUS_TIMEOUT 3000
#define STATUS_TIMEOUT_ERROR 5000

#define DIALOG_RECIPE_NAME tr("Recipe")

void TimeEditStep::updateColor()
{
    if( !mTeRef ) {
        return;
    }

    QString ss;
    if( time() < mTeRef->time() ) {
        ss = "color:black;";
    } else if( time() == mTeRef->time() ) {
        ss = "color:magenta;";
    } else {
        ss = "color:red;";
    }
    setStyleSheet(ss);
}

TimeEditStep::TimeEditStep(QWidget *parent, DialogRecipe *dlg = nullptr, TimeEditStep *ref = nullptr) :
    QTimeEdit(parent),
    mDlgRecipe(dlg),
    mTeRef(ref)
{

}

void TimeEditStep::changed(const QTime &time)
{
    Q_UNUSED(time);

    if( mDlgRecipe ) {
        mDlgRecipe->setChanged();
    }

    updateColor();
}

DialogRecipe::DialogRecipe(bool isChoice, Line* line, Pool* pool, QWidget *parent, const QString &name) :
    QDialog(parent),
    mLine(line),
    mPool(pool),
    mIsChoice(isChoice),
    ui(new Ui::DialogRecipe)
{
    Q_ASSERT(mLine);

    ui->setupUi(this);

    // controlls withh bigger font
    QFont f = font();
    f.setPointSize(f.pointSize() * 2.0f);
    setFont(f);

    f.setPointSize(f.pointSize() * 1.3f);
    ui->comboRecepies->setFont(f);
    ui->btnCurrentStepFinished->setFont(f);

    // Gather available operations
    for( int op = static_cast<int>(Pool::Operation::None); op < static_cast<int>(Pool::Operation::Last); op ++)
    {
        for( int poolIndex = 0; poolIndex < mLine->poolsCount(); poolIndex ++) {
            if( mLine->pool(poolIndex)->operation() ==  static_cast<Pool::Operation>(op) ) {
                mOperations.append(op);
                break;
            }
        }
    }


    ui->btnSave->setIcon(QIcon(":/res/ok.png"));
    ui->btnSaveAs->setIcon(QIcon(":/res/copy.png"));
    ui->btnNew->setIcon(QIcon(":/res/empty.png"));

    if( mIsChoice) {
        GuiTools::setPushIcons( ui->btnCancel, "cancel.png", "cancel.png", 100, 100 );
    } else {
        ui->btnCancel->setIcon(QIcon(":/res/cancel.png"));
    }


    GuiTools::setPushIcons( ui->btnStart, "start_flag.png", "start_flag.png", 100, 100 );
    GuiTools::setPushIcons( ui->btnAdd, "plus.png", "plus.png", 50, 50 );
    GuiTools::setPushIcons( ui->btnRemove, "minus.png", "minus.png", 50, 50 );

    refreshRecipies();

    connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdateStatus()) );
    mTimer.start(UPDATE_STATUS_INTERVAL);


    ui->comboRecepies->setCurrentIndex(-1);
    if( ui->comboRecepies->count() ) {
        ui->comboRecepies->setCurrentIndex(0);
    }

    ui->btnRemove->setVisible(!mIsChoice);
    ui->btnAdd->setVisible(!mIsChoice);
    ui->btnNew->setVisible(!mIsChoice);
    ui->btnSave->setVisible(!mIsChoice);
    ui->btnSaveAs->setVisible(!mIsChoice);
    ui->btnDeleteRecipe->setVisible(!mIsChoice);
    ui->btnStart->setVisible(mIsChoice);

    //ui->tableSteps->setSelectionBehavior(mIsChoice ? QAbstractItemView::SelectRows : QAbstractItemView::SelectItems);

    if(!mIsChoice)
        ui->horizontalLayoutMenu->removeItem(ui->horizontalSpacerMenu);

    ui->spinDrySec->setEnabled(!mIsChoice);

    if( !name.isEmpty() ) {
        ui->comboRecepies->setCurrentText(name);
    }

    ui->labelCurrentStep->setVisible(mPool);
    ui->comboCurrentStep->setVisible(mPool);

    if( mPool ) {
        setWindowTitle( QString( tr("Attach a recipe to the pool") + "%1 %2").arg(mPool->index()).arg(mPool->operationName()) );
    } else {
        if( mIsChoice ) {
            setWindowTitle( tr("Start manifacturing with a recipe") );
        } else {
            setWindowTitle( tr("Recipe editor") );
        }
    }

    ui->btnCurrentStepFinished->setVisible(pool);

    ui->checkNoRecipe->setVisible(mIsChoice);
    ui->btnCurrentStepFinished->setChecked(true);

    setStyleSheet(OS::fileReadAll(":/res/spinbox.css"));
    ui->tableSteps->setStyleSheet(OS::fileReadAll(":/res/timeedit.css"));

    setStatus(tr("Welcome to the recipe editor!"), false);

    QTimer::singleShot(500, this, SLOT(onReload()) );

    mIsInit = true;
}

void DialogRecipe::updateWidth()
{
    // ui->tableSteps->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    GuiTools::tableAutoWidth(ui->tableSteps);
}

DialogRecipe::~DialogRecipe()
{
    delete ui;
}

bool DialogRecipe::editRecipe(Line *line, QWidget *parent)
{
    DialogRecipe dlg( false, line, nullptr, parent );
    dlg.exec();

    return dlg.mIsRecipeNameChanged;
}

Recipe *DialogRecipe::getRecipe(Line *line, QWidget *parent, const QString& name )
{
    DialogRecipe dlg( true, line, nullptr, parent, name );
    dlg.exec();
    if( !dlg.mIsStart ) {
        return nullptr;
    }

    if( !dlg.checkRecipe()) {
        gLog.error( QString(tr("Recipe") + "%1" + tr(" contains errors"))
                    .arg(dlg.mRecipe.name()) );
    }

    return new Recipe( dlg.noRecipe() ? Recipe() : dlg.mRecipe );
}

Recipe *DialogRecipe::hookRecipe(Line *line, Pool *pool, QWidget *parent, const QString &name)
{
    DialogRecipe dlg( true, line, pool, parent, name);
    dlg.exec();
    if( !dlg.mIsStart ) {
        return nullptr;
    }

    if( !dlg.checkRecipe()) {
        gLog.error( QString(tr("Recipe") + "%1" + tr(" contains errors"))
                    .arg(dlg.mRecipe.name()) );
    }

    return new Recipe( dlg.noRecipe() ? Recipe() : dlg.mRecipe );
}

void DialogRecipe::loadRecipe(const QString &name)
{
    if( !mRecipe.load(name))
        return;

    mIsLoading = true;
    ui->tableSteps->setRowCount(0);
    for( uint i = 0; i < mRecipe.count(); i ++ )
        addStep(-1, &mRecipe);
    mIsLoading = false;
    updateWidth();

    ui->spinDrySec->setValue( mRecipe.drySeconds() );

    checkRecipe();

    if( !mPool ) {
        // if not hooking recipe to the pool
        return;
    }

    ui->comboCurrentStep->clear();

    // try to guess wich step is suitable
    // for selected pool
    QList<int> values;
    Pool::Operation op = mPool->operation();
    for( int i = 0; i < int(mRecipe.count()); i ++ ) {
        Recipe::Step s = mRecipe.at(i);

        bool isAdd = false;

        if( s.isExact() ) {
            if( s.poolIndex() == mPool->index() ) isAdd = true;
        } else if( s.operation(mLine) == op ) {
            isAdd = true;
        }

        if( isAdd && ui->comboCurrentStep->findData(i) < 0 ) {
            ui->comboCurrentStep->addItem(QString("%1 " + tr("step") + " %2").arg(i+1).arg(mPool->operationName()), i);
        }
    }

    updateWidth();
}

bool DialogRecipe::promptName()
{
    DialogName dn( tr("Enter name of the recipe"), this);
    if( !dn.run())
        return false;

    QString name = dn.str();
    if(name.isEmpty())
    {
        setStatus(tr("Name of the recipe is empty"));
        return false;
    }

    if( ui->comboRecepies->findText(name) >= 0 )
    {
        setStatus(tr("Recipe with specified name already exists"));
        return false;
    }

    mIsRecipeNameChanged = true;
    mRecipe.create(name);
    return true;
}

bool DialogRecipe::saveRecipe(bool isSaveAs)
{
    if( ui->tableSteps->rowCount() == 0 )
    {
        setStatus(tr("Recipe is empty"));
        return false;
    }

    if( isSaveAs || mRecipe.name().isEmpty() )
    {
        if( !promptName() )
            return false;
    }


    mRecipe.clear();

    mRecipe.setDrySeconds( ui->spinDrySec->value() );
    QTime timeZero(0, 0);

    for( int i = 0; i < ui->tableSteps->rowCount(); i ++)
    {
        ComboType* comboType = reinterpret_cast<ComboType*>( ui->tableSteps->cellWidget(i, 0) );
        Recipe::Step::Type stepType = static_cast<Recipe::Step::Type>( comboType->currentIndex() );

        QComboBox* cb = reinterpret_cast<QComboBox*>( ui->tableSteps->cellWidget(i, 1) );
        Pool::Operation poolOp = static_cast<Pool::Operation>( cb->currentData().toInt() );

        QComboBox* comboPool = reinterpret_cast<ComboType*>( ui->tableSteps->cellWidget(i, 2) );
        uint poolIndex = comboPool->currentIndex();

        QTimeEdit* te = reinterpret_cast<QTimeEdit*>( ui->tableSteps->cellWidget(i, 3) );
        uint sec = static_cast<uint>( timeZero.secsTo(te->time()) );

        QTimeEdit* tem = reinterpret_cast<QTimeEdit*>( ui->tableSteps->cellWidget(i, 4) );
        uint secm = static_cast<uint>( timeZero.secsTo(tem->time()) );

        PushButtonType* cdip = reinterpret_cast<PushButtonType*>( ui->tableSteps->cellWidget(i, 5) );
        bool isDip = cdip->isChecked();

        Recipe::Step s( i, stepType, poolOp, poolIndex, sec, isDip, secm );
        mRecipe.add(s);
    }

    // if last operation is not loading - add one
    if( mRecipe.last().operation(mLine) != Pool::Operation::Loading)
    {
        Recipe::Step s;
        mRecipe.add(s);
    }

    if( !checkRecipe() ) {
        return false;
    }

    bool result = mRecipe.save();
    if( result )
    {
        setStatus(QString(tr("Recipe saved:") + " %1").arg(mRecipe.name()), false);
        setChanged(false);
        ui->btnDeleteRecipe->setEnabled(true);
        refreshRecipies(!isSaveAs);
        int index = ui->comboRecepies->findText(mRecipe.name());
        ui->comboRecepies->setCurrentIndex(index);
    }
    else
        setStatus(QString(tr("Error saving recipe:") + " %1!").arg(mRecipe.name()));

    return result;
}

bool DialogRecipe::checkRecipe()
{
    int currentPool = 0;
    for( int i = 0; i < ui->tableSteps->rowCount(); i ++)
    {
        ComboType* comboType = reinterpret_cast<ComboType*>( ui->tableSteps->cellWidget(i, 0) );
        Recipe::Step::Type stepType = static_cast<Recipe::Step::Type>( comboType->currentIndex() );

        QComboBox* cb = reinterpret_cast<QComboBox*>( ui->tableSteps->cellWidget(i, 1) );
        Pool::Operation poolOp = static_cast<Pool::Operation>( cb->currentData().toInt() );

        QComboBox* comboPool = reinterpret_cast<ComboType*>( ui->tableSteps->cellWidget(i, 2) );
        uint poolIndex = comboPool->currentIndex();

        QTimeEdit* te = reinterpret_cast<QTimeEdit*>( ui->tableSteps->cellWidget(i, 3) );
        QTime tm = te->time();

        if( Recipe::Step::Type::Exact != stepType ) {

            if( -1 == mOperations.indexOf(static_cast<int>(poolOp)) ) {
                setStatus( QString(tr("Invalid operation for step:") + " %1" ).arg(i+1));
                ui->tableSteps->cellWidget(i, 1)->setFocus();
                return false;
            }

            bool isPool = false;
            bool isBackward = Recipe::Step::Type::Prev == stepType;
            for( int i = currentPool + (isBackward ? -1 : 1);
                 isBackward ? i >= 0 : i < (int)mLine->poolsCount();
                 isBackward ? i-- : i++)
            {
                Pool* p = mLine->pool(i);
                if( p->operation() == poolOp ) {
                    isPool = true;
                    currentPool = i;
                    break;
                }
            }

            if( !isPool ) {
                setStatus(QString(tr("Imposible direction of step:") + "%1").arg(i+1) );
                ui->tableSteps->cellWidget(i, 0)->setFocus();
                return false;
            }

        } else {
            currentPool = poolIndex;

            if( int(poolIndex) >= mLine->poolsCount() ) {
                setStatus(QString( tr("Invalid pool index for step:") + "%1" ).arg(i+1));
                ui->tableSteps->cellWidget(i, 0)->setFocus();
                return false;
            }
        }

        if( !tm.hour() && !tm.second() && !tm.minute() ) {
            if( (Recipe::Step::Type::Exact == stepType && 0 != poolIndex) ||
                (Recipe::Step::Type::Exact != stepType && Pool::Operation::Loading != poolOp) ) {
                setStatus(QString( tr("Duration not specified for step:") + "%1").arg(i+1));
                ui->tableSteps->cellWidget(i, 2)->setFocus();
                return false;
            }
        }

        if( (i+1) == ui->tableSteps->rowCount() &&
                mLine->pool(poolIndex)->operation() != Pool::Operation::Loading ) {
            setStatus(QString(tr("In Loading pool must be the last step:") + "%1").arg(i+1));
            ui->tableSteps->cellWidget(i, 0)->setFocus();
            return false;
        }
    }

    return true;
}

void DialogRecipe::setChanged(bool is)
{
    if( mIsLoading || mIsRefreshingRecipies )
        return;

    if( is == mIsChanged)
        return;

    ui->btnSave->setEnabled(is);

    mIsChanged = is;
    QString title = DIALOG_RECIPE_NAME;
    title += " ";

    if( mRecipe.name().isEmpty() )
        title += tr("<New>");
    else
        title += mRecipe.name();

    if( is )
        title += " *";

    setWindowTitle(title);
}

bool DialogRecipe::noRecipe()
{
    return ui->checkNoRecipe->isChecked();
}

int DialogRecipe::addStep(int insertAfter, Recipe* r)
{
    int row = insertAfter < 0 ? ui->tableSteps->rowCount() : insertAfter + 1;
    ui->tableSteps->insertRow(row);

    // fill combo in cell with operations (column 1)
    ComboType* comboOp = new ComboType();
    foreach(int i, mOperations)
    {
        Pool::Operation op = static_cast<Pool::Operation>(i);
        comboOp->addItem(QIcon(Pool::svgName(op)), Pool::opName(op), i);
    }
    ui->tableSteps->setCellWidget(row, 1, comboOp );
    connect(comboOp, SIGNAL(currentIndexChanged(int)), this, SLOT(onOperationChanged(int)) );

    ComboType* comboPool = new ComboType();
    for( int i = 0; i < mLine->poolsCount(); i ++) {
        Pool::Operation op = mLine->pool(i)->operation();
        comboPool->addItem(QIcon(Pool::svgName(op)),
                           QString("%1 (%2)").arg(i).arg(Pool::opName(op)));
    }
    ui->tableSteps->setCellWidget(row, 2, comboPool );
    connect(comboPool, SIGNAL(currentIndexChanged(int)), this, SLOT(onPoolChanged(int)) );


    // add direction column (column 0)
    ComboType* comboType = new ComboType( this, comboOp, comboPool, ui->tableSteps );
    comboType->addItem(tr("Prev") + "(-)");
    comboType->addItem(tr("Exact") );
    comboType->addItem( tr("Next") + "(+)");
    ui->tableSteps->setCellWidget(row, 0, comboType );

    // connect comboPool from prev column to comboOp
    connect(comboType, SIGNAL(currentIndexChanged(int)), comboType, SLOT(onChanged(int)) );

    // add time widget (column 3)
    TimeEditStep* te = new TimeEditStep(ui->tableSteps);
    te->setDisplayFormat("hh:mm:ss");
    ui->tableSteps->setCellWidget(row, 3, te );
    connect(te, SIGNAL(timeChanged(const QTime)), this, SLOT(onTimeChanged(const QTime)) );

    // add time widget (column 4)
    TimeEditStep* tem = new TimeEditStep(ui->tableSteps, this, te);
    tem->setDisplayFormat("hh:mm:ss");
    ui->tableSteps->setCellWidget(row, 4, tem );
    connect(tem, SIGNAL(timeChanged(const QTime)), tem, SLOT(changed(const QTime)) );

    PushButtonType* cdip = new PushButtonType(this);
    cdip->setCheckable(true);
    cdip->setText("<-- -->");
    ui->tableSteps->setCellWidget(row, 5, cdip );
    connect(cdip, SIGNAL(toggled(bool)), cdip, SLOT(onToggled(bool)) );

    if( r )
    {
        // Init from recipe
        Recipe::Step s = r->at( static_cast<uint>(row) );
        comboType->setCurrentIndex( static_cast<int>(s.type()) );
        comboOp->setCurrentIndex( comboOp->findData( static_cast<int>(s.operation(mLine))) );
        comboPool->setCurrentIndex( s.poolIndex() );
        te->setTime(s.toTime(false));
        tem->setTime(s.toTime(true));
        cdip->setChecked( s.isDip() );
    }else {
        comboType->setFocus();
    }

    tem->updateColor();

    int index = comboType->currentIndex();
    comboOp->setVisibleBug(1 != index );
    comboPool->setVisibleBug(1 == index);

    comboType->setReadOnly(mIsChoice);
    comboOp->setReadOnly(mIsChoice);
    comboPool->setReadOnly(mIsChoice);
    te->setReadOnly(mIsChoice);
    tem->setReadOnly(mIsChoice);
    cdip->setReadOnly(mIsChoice);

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


    mTimeStatus = gLog.msecReal() + (isError ? STATUS_TIMEOUT_ERROR : STATUS_TIMEOUT);
    ui->editStatus->setText(txt);
}


void DialogRecipe::on_btnAdd_clicked()
{
    addStep(ui->tableSteps->currentRow());
    setChanged();
}


void DialogRecipe::on_btnRemove_clicked()
{
    int row = ui->tableSteps->currentRow();
    if( row < 0)
    {
        setStatus(tr("Step not selected!"));
        return;
    }

    QComboBox* combo = (QComboBox*) ui->tableSteps->cellWidget(row, 0);
    QString op = Pool::opName((Pool::Operation)combo->currentData().toInt());

    if( !gMainWindow->msgQuestion( QString(tr("Delete step?: ") + "%1 (%2)").arg(row+1).arg(op)) )
            return;

    ui->tableSteps->removeRow(row);

    setChanged();
}


void DialogRecipe::on_comboRecepies_currentIndexChanged(int index)
{
    if( !mIsInit ) {
        return;
    }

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
    Q_UNUSED(e);

    updateWidth();
}

void DialogRecipe::onReload()
{
    loadRecipe(ui->comboRecepies->currentText());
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
    Q_UNUSED(index);

    setChanged();
}

void DialogRecipe::onPoolChanged(int index)
{
    Q_UNUSED(index);
    setChanged();
}

void DialogRecipe::onDirChanged(int index)
{
    Q_UNUSED(index);
    setChanged();
}

void DialogRecipe::onNumChanged(int index)
{
    Q_UNUSED(index);
    setChanged();
}


void DialogRecipe::onTimeChanged(const QTime &time)
{
    Q_UNUSED(time);
    setChanged();
}

void DialogRecipe::onIsDipChanged(int state)
{
    Q_UNUSED(state);
    setChanged();
}


bool DialogRecipe::promptSaving()
{
    if( mIsChanged && gMainWindow->msgQuestion( tr("Current recipe is changed. Do you want to save it?")) )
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

    if( !gMainWindow->msgQuestion( QString( tr("Delete recipe?:") + "%1?").arg(name) ) )
        return;

    if( !f.remove() )
        setStatus(QString( tr("Error deleting recipe:") + "%1!").arg(name));
    else
    {
        setStatus(QString(tr("Recipe deleted!:") + "%1").arg(name), false);
        ui->btnDeleteRecipe->setEnabled(true);
    }

    refreshRecipies();

    mIsRecipeNameChanged = true;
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
}


void DialogRecipe::on_btnStart_clicked()
{
    mIsStart = true;

    if( mPool ) {

        if( !ui->comboCurrentStep->currentData().isValid() ) {
            setStatus( tr("Can't start a recipe without a current step!") );
            return;
        }

        mRecipe.setCurrentStep( ui->comboCurrentStep->currentData().toInt() );

        if( mPool && mRecipe.current() && ui->btnCurrentStepFinished->isChecked() ) {
            mRecipe.current()->skip();
        }
    }

    close();
}

void ComboType::paintEvent(QPaintEvent *e)
{
    if( !mIsVisibleBug ) {
        e->ignore();
        setVisible(false);
    } else {
        QComboBox::paintEvent(e);
    }
}

ComboType::ComboType(DialogRecipe *dlgRecipe, ComboType *comboOp, ComboType *comboPool, QWidget *parent) :
    mDlgRecipe(dlgRecipe), mComboOp(comboOp), mComboPool(comboPool)
{
    Q_UNUSED(parent);
    setFocusPolicy(Qt::FocusPolicy::StrongFocus);
}

void ComboType::onChanged(int index)
{
    if( !mComboOp || !mComboPool) {
        return;
    }
    mComboOp->setVisibleBug(1 != index );
    mComboPool->setVisibleBug(1 == index);
    mDlgRecipe->setChanged(true);
}

PushButtonType::PushButtonType(DialogRecipe *dlgRecipe, QWidget *parent) :
    QPushButton (parent),  mDlgRecipe( dlgRecipe )
{
    setFocusPolicy(Qt::FocusPolicy::StrongFocus);
}

void PushButtonType::onToggled(bool checked)
{
    if( checked ) {
        setText( tr("Sink"));
    } else {
        setText("<-- -->");
    }

    mDlgRecipe->setChanged(true);
}

void DialogRecipe::on_spinDrySec_valueChanged(int arg1)
{
    Q_UNUSED(arg1);
    setChanged(true);
}

void DialogRecipe::on_comboCurrentStep_currentIndexChanged(int index)
{
    if( nullptr == mPool || index < 0) {
       return;
    }

    int stepIndex = ui->comboCurrentStep->currentData().toInt();
    ui->tableSteps->setCurrentCell(stepIndex, 0);
}

void DialogRecipe::on_btnCurrentStepFinished_toggled(bool checked)
{
    ui->btnCurrentStepFinished->setText(checked ? tr("Skip step") : tr("Finish step") );
}
