#include <QBitmap>
#include <QPainter>
#include <QPixmap>
#include <QScreen>
#include <QMouseEvent>
#include "ui_dialogmagnifier.h"

#include "settings.h"
#include "mainwindow.h"
#include "dialogmagnifier.h"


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
    ui->slider->setValue(50);

    move(parent->width() - width(), 0);

    SaveSettings(ss);
    mMagnify = ss.value("magnify").toFloat();
    if( mMagnify < 1.0f) {
        mMagnify = 1.8f;
    }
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
    Q_UNUSED(event);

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
    // THIS HERE IS A QT BUG ! Coordinates must not be calculated like this!
    p = gMainWindow->mapFromGlobal(p);
    QPixmap pixmapScreen = gMainWindow->grab( QRect(p.x() + MAGNIFY_BORDER, p.y() + MAGNIFY_BORDER,
                                                    wSmall - MAGNIFY_BORDER*2, hSmall - MAGNIFY_BORDER*2) );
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
    window()->clearMask();

    QPalette palette;
    QPixmap pixmap = QPixmap(":/res/magnifier_window.png").scaled(size());
    palette.setBrush(backgroundRole(), QBrush(pixmap));

    window()->setMask(pixmap.createMaskFromColor(QColor(0,0,0), Qt::MaskMode::MaskInColor));
    setPalette(palette);
}


void DialogMagnifierLens::onMagnify()
{
    mMonitor->updateMagnify();
}


void DialogMagnifierLens::mousePressEvent(QMouseEvent *event)
{
    Q_UNUSED(event);

    int w = size().width();
    int h = size().height();

    QPixmap pixmap(w, h);
    pixmap.fill(QColor(0, 0, 0, 0));
    QPainter painter;
    painter.begin(&pixmap);
    painter.setPen( QPen(QColor(50, 50, 100, 255), MAGNIFY_BORDER));
    painter.drawRect(MAGNIFY_BORDER, MAGNIFY_BORDER, w - MAGNIFY_BORDER, h - MAGNIFY_BORDER);
    painter.end();
    window()->setMask(pixmap.mask());
    setMinimumSize(pixmap.size());
    setMaximumSize(pixmap.size());


    QPalette palette;
    palette.setBrush(backgroundRole(), QBrush(QColor("#f183c2")));
    setPalette(palette);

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
    Q_UNUSED(event);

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

void DialogMagnifier::on_slider_valueChanged(int value)
{
    mMagnify = 1.0f + 5.0f * static_cast<float>(value) * 0.01f;
    mField.returnBackground();

    SaveSettings(ss);
    ss.setValue("magnify", mMagnify);
}
