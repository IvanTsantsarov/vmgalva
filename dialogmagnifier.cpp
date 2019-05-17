#include <QBitmap>
#include <QPainter>
#include <QScreen>
#include <QMouseEvent>

#include "mainwindow.h"
#include "dialogmagnifier.h"
#include "ui_dialogmagnifier.h"

#define MAGNIFY_UPDATE_TIMEOUT 200
#define MAGNIFY_BORDER 2


DialogMagnifier::DialogMagnifier(QWidget *parent) :
    QDialog(parent),
    mField(this),
    ui(new Ui::DialogMagnifier)
{
    ui->setupUi(this);

    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);

    connect(&mTimerMangifier, SIGNAL(timeout()), this, SLOT(onMagnify()) );

    updateMagnify();

    setStyleSheet("background-color:red;");
}

DialogMagnifier::~DialogMagnifier()
{
    delete ui;
}

void DialogMagnifier::setVisible(bool is)
{
    if( is ) {
        mTimerMangifier.start(MAGNIFY_UPDATE_TIMEOUT);
        mField.show();
    } else {
        mTimerMangifier.stop();
        mField.hide();
    }

    QWidget::setVisible(is);
}

void DialogMagnifier::mouseMoveEvent(QMouseEvent *event)
{
    if( !ui->btn->isDown()) {
        return;
    }

    QPoint newPos = event->globalPos() - mDragPos;
    move( newPos );
    mField.move(newPos + QPoint(-1.5f * MAGNIFY_BORDER, size().height() -1.5f * MAGNIFY_BORDER) );
    onMagnify();
}

void DialogMagnifier::on_btn_pressed()
{
    mDragPos = mapFromGlobal( cursor().pos() );
    grabMouse();
    setMouseTracking(true);
}


void DialogMagnifier::mouseReleaseEvent(QMouseEvent *event)
{
    releaseMouse();
    setMouseTracking(false);
}



void DialogMagnifier::updateMagnify()
{
    mFieldSize.setWidth( static_cast<float>(ui->btn->size().width()) / mMagnify );
    mFieldSize.setHeight( static_cast<float>(ui->btn->size().height()) / mMagnify );

    int w = mFieldSize.width();
    int h = mFieldSize.height();

    QPixmap pixmap(w + 2*MAGNIFY_BORDER, h + 2*MAGNIFY_BORDER);
    pixmap.fill(QColor(0, 0, 0, 0));
    QPainter painter;
    painter.begin(&pixmap);
    painter.setPen( QPen(QColor(50, 50, 100, 255), MAGNIFY_BORDER));
    painter.drawRect(MAGNIFY_BORDER, MAGNIFY_BORDER, w, h);
    painter.end();
    mField.window()->setMask(pixmap.mask());
    mField.setMinimumSize(pixmap.size());
    mField.setMaximumSize(pixmap.size());
}


void DialogMagnifier::onMagnify()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen)
        return;

    updateMagnify();

    QSize sz = ui->btn->size();
    QPoint p = pos() + QPoint(0, size().height() );

    QPixmap pixmap = screen->grabWindow(0, p.x(), p.y(), mFieldSize.width() * mMagnify, mFieldSize.height() * mMagnify);
    pixmap = pixmap.scaled(sz * mMagnify);

    QPalette palette;
    palette.setBrush(ui->btn->backgroundRole(), QBrush(pixmap));
    ui->btn->setPalette(palette);
    ui->btn->setFlat(true);
    ui->btn->setAutoFillBackground(true);
}
