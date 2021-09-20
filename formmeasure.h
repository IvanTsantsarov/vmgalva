#ifndef FORMMEASURE_H
#define FORMMEASURE_H

#include <QWidget>
#include "crane.h"

class QListWidgetItem;

namespace Ui {
class FormMeasure;
}

class FormMeasure : public QWidget
{
    Q_OBJECT

    uint8_t mSelectedCrane = 0;
    QGraphicsScene *mScene = nullptr;
    EthernetPort* mEth = nullptr;
    Line* mLine = nullptr;
    bool mIsHoriz;
    QListWidgetItem *addSwitch(Crane::Params::SwitchParams *swp);

    // only for secondary laser
    Crane::Params::Dimension::Laser mLaserParams;

public:
    explicit FormMeasure(QWidget *parent = nullptr);
    void setParams(QGraphicsScene *scene, EthernetPort* eth, Line *line, bool isHorizontal);
    void setCrane(uint8_t crane){ mSelectedCrane = crane; }
    ~FormMeasure();

    void storeIn(Crane::Params::Dimension& dim);
    void fillFrom(Crane::Params::Dimension& dim);
    void refreshFromParams(Crane::Params& p);

private:
    Ui::FormMeasure *ui;
private slots:
    void on_radioCraneSmoothMeasure_toggled(bool checked);

    void on_radioCraneDiscretMeasure_toggled(bool checked);

    void on_btnCraneSwAdd_clicked();

    void on_btnCraneSwRemove_clicked();

    void on_btnCraneSwChange_clicked();

    void on_listCraneSwitches_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);

    void on_checkAdaptiwe_toggled(bool checked);
#ifdef Q_DEBUG
    void on_spinA_editingFinished();
    void on_spinF_editingFinished();
#endif

    void on_btnLaserCallibrate_clicked();
    void on_radioLaserSecondary_toggled(bool checked);
    void on_checkDeviceSerial_toggled(bool checked);
    void on_comboDeviceSerial_currentIndexChanged(int index);
    void on_btnDeviceTest_clicked();
    void on_btnSerialSpy_clicked();
};

#endif // FORMMEASURE_H
