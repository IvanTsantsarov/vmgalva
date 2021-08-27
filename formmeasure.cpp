#include "formmeasure.h"
#include "formmeasure.h"
#include "ethernet.h"
#include "crane.h"
#include "pool.h"
#include "line.h"
#include "guitools.h"
#include "mainwindow.h"
#include "ui_formmeasure.h"


FormMeasure::FormMeasure(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormMeasure)
{
    ui->setupUi(this);

    for( int i = (int)Device::Type::None; i < (int)Device::Type::Unknown; i ++)
    {
        ui->comboBoxCraneMeasureDevice->addItem(QString(Device::name((Device::Type)i)), i);
    }
}

void FormMeasure::setParams(QGraphicsScene *scene, EthernetPort *eth, Line* line, bool isHorizontal)
{
    mScene = scene;
    mEth = eth;
    mLine = line;
    mIsHoriz = isHorizontal;

    ui->comboLaserPools->clear();
    int count = mLine->poolsCount();
    for( auto i = 0; i < count; i ++) {
        Pool* pool = mLine->pool(i);
        QIcon icon = QIcon(Pool::svgName(pool->operation()));
        ui->comboLaserPools->addItem( icon, QString( "%1 %2").arg(i).arg(pool->operationName()) );
    }
}

FormMeasure::~FormMeasure()
{
    delete ui;
}


void FormMeasure::on_radioCraneSmoothMeasure_toggled(bool checked)
{
    ui->widgetDiscrette->setVisible(!checked);
    ui->labelCraneMeasureDevice->setVisible(checked);
    ui->comboBoxCraneMeasureDevice->setVisible(checked);
    ui->comboLaserPools->setVisible(checked);
}

void FormMeasure::on_radioCraneDiscretMeasure_toggled(bool checked)
{
    ui->widgetDiscrette->setVisible(checked);
    ui->widgetSmooth->setVisible(!checked);
    ui->comboLaserPools->setVisible(!checked);
}

 QListWidgetItem* FormMeasure::addSwitch(Crane::Params::SwitchParams* swp)
{
    QListWidgetItem* item = new QListWidgetItem( QString("%1").arg(swp->mPos,2), ui->listCraneSwitches );
    GuiTools::setListItemDataPtr(item, swp);
    //ui->listCraneSwitchesH->addItem(item);
    ui->listCraneSwitches->setCurrentItem(item);
    return item;
}


void FormMeasure::on_btnCraneSwAdd_clicked()
{
    Crane::Params::SwitchParams* swp = new Crane::Params::SwitchParams;
    swp->mIsNormalOn = ui->checkCraneSwNormOn->isChecked();
    swp->mPos = ui->spinCraneSwPos->value();
    swp->mPin = ui->spinCraneSwPin->value();
    addSwitch(swp);
}

void FormMeasure::on_btnCraneSwRemove_clicked()
{
    if( !ui->listCraneSwitches->currentItem() )
    {
        GuiTools::msgError("Switch not selected");
        return;
    }

    QListWidgetItem* item = ui->listCraneSwitches->currentItem();
    uint row = ui->listCraneSwitches->currentRow();
    delete item;
}


void FormMeasure::on_btnCraneSwChange_clicked()
{
    QListWidgetItem* item = ui->listCraneSwitches->currentItem();
    if( !item )
    {
        GuiTools::msgError("Switch not selected");
        return;
    }

    Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(item);
    swp->mIsNormalOn = ui->checkCraneSwNormOn->isChecked();
    swp->mPos = ui->spinCraneSwPos->value();
    swp->mPin = ui->spinCraneSwPin->value();
    item->setText(QString("%1").arg(swp->mPos,2));
}


void FormMeasure::on_listCraneSwitches_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous)
{
    if( !current )
        return;

    Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(current);
    ui->checkCraneSwNormOn->setChecked(swp->mIsNormalOn);
    ui->spinCraneSwPos->setValue(swp->mPos);
    ui->spinCraneSwPin->setValue(swp->mPin);
}

void FormMeasure::save(Crane::Params::Dimension &dim)
{
    dim.mIsSmoothMeasure = ui->radioCraneSmoothMeasure->isChecked();
    dim.mDevice = (Device::Type) ui->comboBoxCraneMeasureDevice->currentData().toInt();

    dim.mFastV = ui->spinFastV->value();
    dim.mSlowV = ui->spinSlowV->value();

    dim.mSimV = ui->spinSimV->value();
    dim.mSimA = ui->spinSimA->value();
    dim.mSimF = ui->spinSimF->value();

    // read real distance from laser, because it is stored directly from ethernet
    mLaserParams.mDistS = dim.mLaser.mDistS;

    mLaserParams.mIsPrimary = ui->radioLaserPrimary->isChecked();
    mLaserParams.mIsOposite = ui->checkLaserOposite->isChecked();
    mLaserParams.mCorrection = ui->spinLaserCorrection->value();
    dim.mLaser = mLaserParams;

    // sent new correction value to crane to test it
    mLine->eth()->sendFloat(Cmd::CraneCorrection, mLaserParams.mCorrection, gMainWindow->selectedCrane() );

    int swCount = ui->listCraneSwitches->count();

    dim.clearSwitches();
    for( int row = 0; row < swCount; row ++)
    {
        Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(ui->listCraneSwitches, row);
        dim.mSwitches.append(swp);
    }

    dim.mIsAdaptive = ui->checkAdaptiwe->isChecked();
    dim.mAdaptiveDist = ui->spinAdaptiveDist->value();
    dim.mAdaptiveError = ui->spinAdaptiveError->value();
    dim.mAdaptiveStep = ui->spinAdaptiveStep->value();

    dim.mDistSlow = ui->spinCranDistSlow->value();
    dim.mDistStop = ui->spinCranDistStop->value();

    dim.mIsSoftwareSerial = ui->checkDeviceSerial->isChecked();
    dim.mSerialRX = ui->spinSerialRX->value();
    dim.mSerialTX = ui->spinSerialTX->value();

}

void FormMeasure::load(Crane::Params::Dimension &dim)
{
    ui->comboBoxCraneMeasureDevice->setCurrentIndex(ui->comboBoxCraneMeasureDevice->findData((int)dim.mDevice));
    mLaserParams = dim.mLaser;

    if( dim.mIsSmoothMeasure ) {
        ui->radioLaserPrimary->setChecked(mLaserParams.mIsPrimary);
        ui->radioLaserSecondary->setChecked(!mLaserParams.mIsPrimary);
        ui->checkLaserOposite->setChecked(mLaserParams.mIsOposite);
        ui->spinLaserCorrection->setValue(mLaserParams.mCorrection);
    }

    ui->spinFastV->setValue(dim.mFastV);
    ui->spinSlowV->setValue(dim.mSlowV);

    ui->spinSimV->setValue(dim.mSimV);
    ui->spinSimA->setValue(dim.mSimA);
    ui->spinSimF->setValue(dim.mSimF);

    ui->spinFastV->setValue(dim.mFastV);
    ui->spinSlowV->setValue(dim.mFastV);


    ui->spinCranDistSlow->setValue(dim.mDistSlow);
    ui->spinCranDistStop->setValue(dim.mDistStop);

    ui->listCraneSwitches->clear();
    for( int row = 0; row < dim.mSwitches.count(); row ++)
    {
        addSwitch(dim.mSwitches[row]);
    }

    if( dim.mIsSmoothMeasure )
        ui->radioCraneSmoothMeasure->setChecked(true);
    else
        ui->radioCraneDiscretMeasure->setChecked(true);

    ui->checkAdaptiwe->setChecked(dim.mIsAdaptive);
    ui->spinAdaptiveDist->setValue(dim.mAdaptiveDist);
    ui->spinAdaptiveError->setValue(dim.mAdaptiveStep);

    ui->checkDeviceSerial->setChecked(dim.mIsSoftwareSerial);
    ui->spinSerialRX->setValue(dim.mSerialRX);
    ui->spinSerialTX->setValue(dim.mSerialTX);
}


void FormMeasure::on_checkAdaptiwe_toggled(bool checked)
{
    ui->spinAdaptiveDist->setEnabled(checked);
    ui->spinAdaptiveError->setEnabled(checked);
    ui->spinAdaptiveStep->setEnabled(checked);
}

#ifdef Q_DEBUG
void FormMeasure::on_spinA_editingFinished()
{
    if( !mEth || !mEth->isOK() )
        return;

    mEth->sendFloat(mIsHoriz ? Cmd::CraneSimHA : Cmd::CraneSimVA, ui->spinSimA->value(), mSelectedCrane);
}

void FormMeasure::on_spinF_editingFinished()
{
    if( !mEth || !mEth->isOK() )
        return;

    mEth->sendFloat(mIsHoriz ? Cmd::CraneSimHF : Cmd::CraneSimVF, ui->spinSimF->value(), mSelectedCrane);
}
#endif

void FormMeasure::calibrate(float distReal)
{
    // get secondary distance from second laser
    mLaserParams.mDistS = distReal;

    // get primary distance from pool
    mLaserParams.mDistP = mLine->pool(ui->comboLaserPools->currentIndex())->distance();
}


void FormMeasure::on_btnLaserCallibrate_clicked()
{
    mLine->eth()->sendCmd( Cmd::CraneRealH, gMainWindow->selectedCrane() );
}


void FormMeasure::on_radioLaserSecondary_toggled(bool checked)
{
    ui->btnLaserCallibrate->setEnabled(checked);
    ui->comboLaserPools->setEnabled(checked);
}


void FormMeasure::on_checkDeviceSerial_toggled(bool checked)
{
    ui->spinSerialTX->setEnabled(checked);
    ui->spinSerialRX->setEnabled(checked);
}

