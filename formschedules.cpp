#include "ui_formschedules.h"

#include "formschedules.h"


FormSchedules::FormSchedules(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormSchedules)
{
    ui->setupUi(this);
}

FormSchedules::~FormSchedules()
{
    delete ui;
}
