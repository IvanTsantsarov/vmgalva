#ifndef GUIARROW_H
#define GUIARROW_H

#include <QDialog>

namespace Ui {
class GuiArrow;
}

class GuiArrow : public QDialog
{
    Q_OBJECT

public:
    explicit GuiArrow(QWidget *parent = 0);
    ~GuiArrow();

private:
    Ui::GuiArrow *ui;
};

#endif // GUIARROW_H
