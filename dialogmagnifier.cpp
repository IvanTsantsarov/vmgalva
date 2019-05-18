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
    ui->btn->setStyleSheet("border:0px;");
}

DialogMagnifier::~DialogMagnifier()
{
    delete ui;
}

bool DialogMagnifier::event(QEvent* e)
{
    switch( e->type() )
    {
        case QEvent::KeyRelease:
        case QEvent::KeyPress:
        case QEvent::Close:
        case QEvent::Quit:
            e->ignore();
            return false;
        default: break;
    }

    return QDialog::event(e);
}

void DialogMagnifier::setVisible(bool is)
{
    if( is ) {
        mField.show();
    } else {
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
}

void DialogMagnifier::on_btn_pressed()
{
    mField.returnBackground();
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
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen)
        return;

    int wBig = ui->btn->size().width();
    int hBig = ui->btn->size().height();
    int wSmall = qRound( static_cast<float>(wBig) / mMagnify );
    int hSmall = qRound( static_cast<float>(hBig) / mMagnify );

    QSize szSmall = QSize(wSmall, hSmall);
    mField.setMinimumSize(szSmall);
    mField.setMaximumSize(szSmall);


    QPoint p = mField.pos();
    QPixmap pixmapScreen = screen->grabWindow(0, p.x(), p.y(), wSmall, hSmall );
    pixmapScreen = pixmapScreen.scaled(QSize(wBig, hBig));

    QPalette palette;
    palette.setBrush(ui->btn->backgroundRole(), QBrush(pixmapScreen));
    ui->btn->setPalette(palette);
    ui->btn->setFlat(true);
    ui->btn->setAutoFillBackground(true);
}
////////////////////////////////////////////////////////////////////////
/// DialogMagnifierLens
////////////////////////////////////////////////////////////////////////

DialogMagnifierLens::DialogMagnifierLens(DialogMagnifier *monitor) :
    QDialog(monitor), mMonitor(monitor)
{
    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
    returnBackground();
    connect(&mTimerMangifier, SIGNAL(timeout()), this, SLOT(onMagnify()) );
}

void DialogMagnifierLens::returnBackground()
{
    window()->setMask(QBitmap());

    QPalette palette;
    QBitmap bm(":/res/btn_magnifier.png");
    palette.setBrush(backgroundRole(), QBrush(bm));
    setPalette(palette);
}


void DialogMagnifierLens::onMagnify()
{
    mMonitor->updateMagnify();
}


void DialogMagnifierLens::mousePressEvent(QMouseEvent *event)
{
    int w = size().width();
    int h = size().height();

    QPixmap pixmap(w + 2*MAGNIFY_BORDER, h + 2*MAGNIFY_BORDER);
    pixmap.fill(QColor(0, 0, 0, 0));
    QPainter painter;
    painter.begin(&pixmap);
    painter.setPen( QPen(QColor(50, 50, 100, 255), MAGNIFY_BORDER));
    painter.drawRect(MAGNIFY_BORDER, MAGNIFY_BORDER, w, h);
    painter.end();
    window()->setMask(pixmap.mask());
    setMinimumSize(pixmap.size());
    setMaximumSize(pixmap.size());

    mDragPos = mapFromGlobal( cursor().pos() );
    grabMouse();
    setMouseTracking(true);
}

void DialogMagnifierLens::mouseMoveEvent(QMouseEvent *event)
{
    QPoint newPos = event->globalPos() - mDragPos;
    move( newPos );
    mMonitor->updateMagnify();
}

void DialogMagnifierLens::mouseReleaseEvent(QMouseEvent *event)
{
    releaseMouse();
    setMouseTracking(false);
}

void DialogMagnifierLens::setVisible(bool is)
{
    if( is ) {
        mTimerMangifier.start(MAGNIFY_UPDATE_TIMEOUT);
    } else {
        mTimerMangifier.stop();
    }

    QWidget::setVisible(is);
}
