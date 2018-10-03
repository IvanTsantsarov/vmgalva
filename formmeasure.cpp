#include "formmeasure.h"
#include "formmeasure.h"
#include "crane.h"
#include "guitools.h"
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

    ui->radioCraneSmoothMeasure->setChecked(true);
}

FormMeasure::~FormMeasure()
{
    delete ui;
}


void FormMeasure::on_radioCraneSmoothMeasure_toggled(bool checked)
{
    ui->widgetMeasureDiscrette->setEnabled(!checked);
    ui->labelCraneMeasureDevice->setEnabled(checked);
    ui->comboBoxCraneMeasureDevice->setEnabled(checked);
}

void FormMeasure::on_radioCraneDiscretMeasure_toggled(bool checked)
{
    ui->widgetMeasureDiscrette->setEnabled(checked);
    ui->labelCraneMeasureDevice->setEnabled(!checked);
    ui->comboBoxCraneMeasureDevice->setEnabled(!checked);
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
        GuiTools::msgError("Няма селектиран краен изключвател");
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
        GuiTools::msgError("Няма селектиран краен изключвател");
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
    Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(current);
    ui->checkCraneSwNormOn->setChecked(swp->mIsNormalOn);
    ui->spinCraneSwPos->setValue(swp->mPos);
    ui->spinCraneSwPin->setValue(swp->mPin);
}

void FormMeasure::save(Crane::Params::Dimension &dim)
{
    dim.mIsSmoothMeasure = ui->radioCraneSmoothMeasure->isChecked();
    dim.mDevice = (Device::Type) ui->comboBoxCraneMeasureDevice->currentData().toInt();
    int swCount = ui->listCraneSwitches->count();
    dim.clearSwitches();
    for( int row = 0; row < swCount; row ++)
    {
        Crane::Params::SwitchParams* swp = (Crane::Params::SwitchParams*) GuiTools::getListItemDataPtr(ui->listCraneSwitches, row);
        dim.mSwitches.append(swp);
    }
}

void FormMeasure::load(Crane::Params::Dimension &dim)
{
    ui->radioCraneSmoothMeasure->setChecked(dim.mIsSmoothMeasure);
    ui->comboBoxCraneMeasureDevice->setCurrentIndex(ui->comboBoxCraneMeasureDevice->findData((int)dim.mDevice));

    ui->listCraneSwitches->clear();
    for( int row = 0; row < dim.mSwitches.count(); row ++)
    {
        Crane::Params::SwitchParams* swp = new Crane::Params::SwitchParams;
        addSwitch(dim.mSwitches[row]);
    }

    ui->radioCraneDiscretMeasure->setChecked(dim.mIsSmoothMeasure);
}

