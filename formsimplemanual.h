#ifndef FORMSIMPLEMANUAL_H
#define FORMSIMPLEMANUAL_H

#include <QWidget>

namespace Ui {
class FormSimpleManual;
}

class FormSimpleManual : public QWidget
{
    Q_OBJECT

public:
    explicit FormSimpleManual(QWidget *parent = nullptr);
    ~FormSimpleManual();

private:
    Ui::FormSimpleManual *ui;
};

#endif // FORMSIMPLEMANUAL_H
