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
    bool mIsHoriz;
    QListWidgetItem *addSwitch(Crane::Params::SwitchParams *swp);

public:
    explicit FormMeasure(QWidget *parent = nullptr);
    void setParams(QGraphicsScene *scene, EthernetPort* eth, bool isHorizontal);
    void setCrane(uint8_t crane){ mSelectedCrane = crane; }
    ~FormMeasure();

    void save(Crane::Params::Dimension& dim);
    void load(Crane::Params::Dimension& dim);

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
};

#endif // FORMMEASURE_H
