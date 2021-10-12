#include "ui_formmeasure.h"

#include "formmeasure.h"
#include "ethernet.h"
#include "crane.h"
#include "pool.h"
#include "line.h"
#include "guitools.h"
#include "mainwindow.h"


FormMeasure::FormMeasure(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormMeasure)
{
    ui->setupUi(this);

    for( int i = (int)Device::Type::None; i < (int)Device::Type::Unknown; i ++)
    {
        ui->comboBoxCraneMeasureDevice->addItem(QString(Device::name((Device::Type)i)), i);
    }

    for( int i = (int)SerialBaudrate::_9600; i <= (int)SerialBaudrate::_256000; i ++) {
        uint32_t br = SCom::getBaudrate((SerialBaudrate)i);
        ui->comboSerialBaudrate->addItem(QString("%1").arg(br), i);
    }

}

void FormMeasure::setParams(QGraphicsScene *scene, EthernetPort *eth, Line* line, bool isHorizontal)
{
    mScene = scene;
    mEth = eth;
    mLine = line;
    mIsHoriz = isHorizontal;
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
    ui->spinLaserCorrection->setVisible(checked);
    ui->editLaserDistP->setVisible(checked);
    ui->editLaserDistS->setVisible(checked);
}

void FormMeasure::on_radioCraneDiscretMeasure_toggled(bool checked)
{
    ui->widgetDiscrette->setVisible(checked);
    ui->widgetSmooth->setVisible(!checked);
    ui->editLaserDistP->setVisible(!checked);
    ui->editLaserDistS->setVisible(!checked);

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

void FormMeasure::storeIn(Crane::Params::Dimension &dim)
{
    dim.mIsSmoothMeasure = ui->radioCraneSmoothMeasure->isChecked();
    dim.mDevice = (Device::Type) ui->comboBoxCraneMeasureDevice->currentData().toInt();

    dim.mFastV = ui->spinFastV->value();
    dim.mSlowV = ui->spinSlowV->value();

    dim.mSimV = ui->spinSimV->value();
    dim.mSimA = ui->spinSimA->value();
    dim.mSimF = ui->spinSimF->value();

    // DistP  & DistS are uploaded to crane settings from ethernet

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

    dim.mSerialType = (SerialType)ui->comboDeviceSerial->currentIndex();
    dim.mSerialBaudrate = (SerialBaudrate)ui->comboSerialBaudrate->currentIndex();
    dim.mSerialIndex = (SerialBaudrate)ui->spinSerialIndex->value();
    dim.mSerialRX = ui->spinSerialRX->value();
    dim.mSerialTX = ui->spinSerialTX->value();

}

void FormMeasure::fillFrom(Crane::Params::Dimension &dim)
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
    ui->spinAdaptiveStep->setValue(dim.mAdaptiveStep);
    ui->spinAdaptiveError->setValue(dim.mAdaptiveError);

    ui->comboDeviceSerial->setCurrentIndex((int)dim.mSerialType);
    ui->spinSerialIndex->setValue((int)dim.mSerialIndex);
    ui->comboSerialBaudrate->setCurrentIndex((int)dim.mSerialBaudrate);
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
    if( !mEth || !mEth->isConnected() )
        return;

    mEth->sendFloat(mIsHoriz ? Cmd::CraneSimHA : Cmd::CraneSimVA, ui->spinSimA->value(), mSelectedCrane);
}

void FormMeasure::on_spinF_editingFinished()
{
    if( !mEth || !mEth->isConnected() )
        return;

    mEth->sendFloat(mIsHoriz ? Cmd::CraneSimHF : Cmd::CraneSimVF, ui->spinSimF->value(), mSelectedCrane);
}
#endif


void FormMeasure::refreshFromParams(Crane::Params& p)
{
    if( mIsHoriz ) {
        // get primary distance from pool
        mLaserParams.mDistP = p.mHoriz.mLaser.mDistP;

        // get secondary distance from second laser
        mLaserParams.mDistS = p.mHoriz.mLaser.mDistS;
    }else {
        // get primary distance from pool
        mLaserParams.mDistP = p.mVert.mLaser.mDistP;

        // get secondary distance from second laser
        mLaserParams.mDistS = p.mVert.mLaser.mDistS;
    }

    ui->editLaserDistS->setText(QString("%1").arg( int(mLaserParams.mDistS)) );
    ui->editLaserDistP->setText(QString("%1").arg( int(mLaserParams.mDistP)) );
}


void FormMeasure::on_btnLaserCallibrate_clicked()
{
    // request secondary distance
    mLine->eth()->sendCmd( Cmd::CraneRealH, gMainWindow->selectedCrane() );
}


void FormMeasure::on_radioLaserSecondary_toggled(bool checked)
{
    ui->btnLaserCallibrate->setEnabled(checked);
}


void FormMeasure::on_checkDeviceSerial_toggled(bool checked)
{
    ui->spinSerialTX->setEnabled(checked);
    ui->spinSerialRX->setEnabled(checked);
}


void FormMeasure::on_comboDeviceSerial_currentIndexChanged(int index)
{
    ui->spinSerialIndex->setEnabled(1 != index);
    ui->spinSerialRX->setEnabled(1 == index);
    ui->spinSerialTX->setEnabled(1 == index);
}

void FormMeasure::on_btnDeviceTest_clicked()
{
    mEth->sendBool( Cmd::DeviceTest, mIsHoriz, mSelectedCrane );
}


void FormMeasure::on_btnSerialSpy_clicked()
{
    gMainWindow->showSerialSpy(mSelectedCrane, mIsHoriz);
}
