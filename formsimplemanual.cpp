#include "formsimplemanual.h"
#include "ui_formsimplemanual.h"
#include "guitools.h"

FormSimpleManual::FormSimpleManual(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormSimpleManual)
{
    ui->setupUi(this);

    int sx = 64, sy = 64;
    GuiTools::setPushIcons(ui->btnSimpleManualDown, "simpe_arrow_down_on.svg", "simpe_arrow_down_off.svg", sx, sy);
    GuiTools::setPushIcons(ui->btnSimpleManualUp, "simpe_arrow_up_on.svg", "simpe_arrow_up_off.svg", sx, sy);
    GuiTools::setPushIcons(ui->btnSimpleManualLeft, "simpe_arrow_left_on.svg", "simpe_arrow_left_off.svg", sx, sy);
    GuiTools::setPushIcons(ui->btnSimpleManualRight, "simpe_arrow_right_on.svg", "simpe_arrow_right_off.svg", sx, sy);
}

FormSimpleManual::~FormSimpleManual()
{
    delete ui;
}
