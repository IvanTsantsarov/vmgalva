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

public:
    explicit FormMeasure(QWidget *parent = nullptr);
    ~FormMeasure();

    void save(Crane::Params::Dimension& dim);

private:
    Ui::FormMeasure *ui;
private slots:
    void on_radioCraneSmoothMeasure_toggled(bool checked);

    void on_btnCraneSwAdd_clicked();

    void on_btnCraneSwRemove_clicked();

    void on_btnCraneSwChange_clicked();

    void on_listCraneSwitches_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);



};

#endif // FORMMEASURE_H
