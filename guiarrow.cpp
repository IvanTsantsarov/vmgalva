#include <QGraphicsOpacityEffect>

#include "guiarrow.h"
#include "ui_guiarrow.h"

#include <QLabel>

GuiArrow::GuiArrow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::GuiArrow)
{
    ui->setupUi(this);
    /// TODO:
/*
    QLinearGradient alphaGradient(rect().topLeft(), QPoint(100, 100));
    alphaGradient.setColorAt(0.0, Qt::transparent);
    alphaGradient.setColorAt(0.5, Qt::black);
    alphaGradient.setColorAt(1.0, Qt::transparent);

    // e->setOpacityMask(QBrush(":/res/gui_arrow.png"));
    QGraphicsOpacityEffect* e = new QGraphicsOpacityEffect(alphaGradient);
    e->setOpacityMask(alphaGradient);
    e->setOpacity(0.5);

    window()->setGraphicsEffect(e);
*/
}

GuiArrow::~GuiArrow()
{
    delete ui;
}
