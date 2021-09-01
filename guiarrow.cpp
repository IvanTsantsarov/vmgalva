#include <QGraphicsOpacityEffect>
#include <QLabel>
#include <QPixmap>
#include <QBitmap>
#include <QTimer>
#include <QHideEvent>

#include "guiarrow.h"
#include "ui_guiarrow.h"


void GuiArrow::show()
{
    QDialog::show();
}

GuiArrow::GuiArrow() :
    QDialog(nullptr),
    ui(new Ui::GuiArrow)
{
    ui->setupUi(this);
    QPixmap pixmap = QPixmap(":/res/gui_arrow.png");
    window()->setMask(pixmap.mask());
    ui->label->setPixmap(pixmap);
    mSize = pixmap.size();

    setMinimumSize(mSize);
    setMaximumSize(mSize);

    setWindowFlags(Qt::WindowStaysOnTopHint);
}

GuiArrow::~GuiArrow()
{
    delete ui;
}

void GuiArrow::put(QWidget* widget, int msec)
{
    QPoint widgetPos = widget->mapToGlobal(QPoint(0, 0));
    QPoint pos = QPoint(widgetPos.x() - mSize.width(), widgetPos.y() - mSize.height());
    setGeometry(pos.x(), pos.y(), mSize.width(), mSize.height());
    show();

    grabMouse();
    QTimer::singleShot(msec, this, SLOT(onTimer()));
}

void GuiArrow::hideEvent(QHideEvent *event)
{
    Q_UNUSED(event);
    releaseMouse();
}

void GuiArrow::mousePressEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    hide();
}


void GuiArrow::onTimer()
{
    hide();
}
