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

    QGraphicsScene *mScene;
    QListWidgetItem *addSwitch(Crane::Params::SwitchParams *swp);
public:
    explicit FormMeasure(QWidget *parent = nullptr);
    void setScene(QGraphicsScene *scene){ mScene = scene; }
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
};

#endif // FORMMEASURE_H
