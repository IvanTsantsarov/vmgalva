#include <QRadioButton>
#include <QFile>
#include <QDebug>
#include <QGroupBox>
#include <QCheckBox>
#include <QPushButton>
#include <QListWidget>
#include <QSvgRenderer>
#include <QPropertyAnimation>
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollBar>
#include <QGraphicsSvgItem>
#include <QGraphicsColorizeEffect>
#include <QSvgRenderer>

#include "guiarrow.h"
#include "macros.h"
#include "guitools.h"
#include "mainwindow.h"


#ifndef Q_OS_LINUX
    #define CONVERT_SVG 1
#endif

GuiTools* gGuiTools;

#define GUI_TOOLS_ANIM_TIMEOUT 100

GuiTools::GuiTools()
{
    connect( &mTimerAnim, SIGNAL(timeout()), this, SLOT(onAnimUpdate()) );
    mTimerAnim.start(GUI_TOOLS_ANIM_TIMEOUT);
}

void GuiTools::setup()
{
    mArrow = new GuiArrow();
}

bool GuiTools::convertSvgPng(const QString &svgPath, const QString &pngPath, int cx, int cy)
{
    // Load your SVG
    QSvgRenderer renderer(svgPath);

    if( !renderer.isValid())
    {
        qDebug() << "GuiTools::convertSvgPng invalid SVG file:" << svgPath;
        return false;
    }

    // Prepare a QImage with desired characteritisc
    QImage image(cx, cy, QImage::Format_ARGB32);
    image.fill(0x00000000);  // make transparent

    // Get QPainter that paints to the image
    QPainter painter(&image);
    renderer.render(&painter);

    // Save, image format based on file extension
    return image.save(pngPath);
}

QString GuiTools::convertSvgPngRes(const QString &svgName, int cx, int cy)
{
    QString svgPathRes = QString("%1%2").arg(":/res/").arg(svgName);
    if( svgName.right(3).compare("svg", Qt::CaseInsensitive))
        return svgPathRes;

    QString pngPath = svgName + ".png";
    QFile f(pngPath);
    if( !f.exists() )
        GuiTools::convertSvgPng(svgPathRes, pngPath, cx, cy);

    return pngPath;
}

void GuiTools::setIcons(QAbstractButton *btn, const QString &className,
                        const QString &imageOn, const QString &imageOff,
                        int sx, int sy)
{
    Q_ASSERT(btn);

    QString imageOnPath, imageOffPath;

    // TODO: WHen someday svg file support on Windows is done
    // remove this code
#ifdef CONVERT_SVG
    imageOnPath = convertSvgPngRes(imageOn, sx, sy);
    imageOffPath = convertSvgPngRes(imageOff, sx, sy);
#else
    imageOnPath = QString("%1%2").arg(":/res/").arg(imageOn);
    imageOffPath = QString("%1%2").arg(":/res/").arg(imageOff);
#endif

    QString styleStr = QString("\
               %1::indicator\
               {\
                   width: %2px;\
                   height: %3px;\
               }\
               %1::indicator:checked {\
               image: url(%4);\
               }\
               \
               %1::indicator:unchecked {\
               image: url(%5);\
               };").arg(className).arg(sx).arg(sy).arg(imageOnPath).arg(imageOffPath);

            btn->setStyleSheet(styleStr);
}

void GuiTools::setRadioIcons(QRadioButton* radio,
                             const QString& imageOn, const QString& imageOff,
                             int sx, int sy)
{
    setIcons( radio, "QRadioButton", imageOn, imageOff, sx, sy);
}

void GuiTools::setCheckIcons(QCheckBox *check,
                             const QString &imageOn, const QString &imageOff,
                             int sx, int sy)
{
    setIcons( check, "QCheckBox", imageOn, imageOff, sx, sy);
}

void GuiTools::setPushIcons(QPushButton *btn,
                            const QString &imagePressed, const QString &imageReleased,
                            int sx, int sy)
{
    Q_ASSERT(btn);

    QString imagePressPath, imageReleasePath;

#ifdef CONVERT_SVG
    imagePressPath = convertSvgPngRes(imagePressed, sx, sy);
    imageReleasePath = convertSvgPngRes(imageReleased, sx, sy);
#else
    imagePressPath = QString("%1%2").arg(":/res/").arg(imagePressed);
    imageReleasePath = QString("%1%2").arg(":/res/").arg(imageReleased);
#endif


    QString styleStr = QString("\
               QPushButton\
               {\
                   width: %1px;\
                   height: %2px;\
                   qproperty-iconSize: %1px %2px;\
                   qproperty-icon: url(%3) on, url(%4) off;\
                }\
                 QPushButton:pressed{\
                 qproperty-icon: url(%3) on;\
                 border:0px;\
               };").arg(sx).arg(sy).arg(imagePressPath).arg(imageReleasePath);

            btn->setStyleSheet(styleStr);
}

void GuiTools::setWidgetImage(QWidget *widget, const QString &image)
{
    QColor backColor = widget->palette().color(QPalette::Window);
    QString style = QString( "QWidget{ background: url(:/res/%1) no-repeat center center fixed; background-color:%2; }").arg(image).arg(backColor.name());
    widget->setStyleSheet(style);
}

void GuiTools::setListItemDataPtr(QListWidget *list, int row, void* ptr)
{
    setListItemDataPtr(list->item(row), ptr);
}

void GuiTools::setListItemDataPtr(QListWidgetItem *item, void *ptr)
{
    item->setData(Qt::UserRole, QVariant::fromValue<void*>(ptr));
}

void *GuiTools::getListItemDataPtr(QListWidget *list, int row)
{
    Q_ASSERT(list);
    QListWidgetItem* item = list->item(row);
    if( nullptr == list )
        return nullptr;
    return getListItemDataPtr(item);
}


void* GuiTools::getListItemDataPtr(QListWidgetItem *item)
{
    Q_ASSERT(item);
    return item->data(Qt::UserRole).value<void*>();
}

void GuiTools::msgError(const QString &str)
{
    gMainWindow->msgError(str, false);
}

void GuiTools::msgInfo(const QString &str)
{
    gMainWindow->msgInfo(str, false);
}

void GuiTools::arrow(QWidget *w, int msec)
{
    if(!mArrow) {
        return;
    }

    if( w ) {
        mArrow->put(w, msec);
    }else {
        mArrow->hide();
    }

}

QColor GuiTools::colorize(const QColor &col, const QColor &paint, qreal k)
{
    return QColor( col.red()   + ICAST(QFCAST(paint.red() - col.red()) * k),
                   col.green() + ICAST(QFCAST(paint.green() - col.green()) * k),
                   col.blue()  + ICAST(QFCAST(paint.blue() - col.blue()) * k) );
}

int GuiTools::tableWidth(QTableWidget *table, bool isSetAsMinWidth)
{
    int w = table->horizontalHeader()->length() +
            table->verticalHeader()->width() +
            table->verticalScrollBar()->width() +
            table->frameWidth() * 2;

    if( isSetAsMinWidth ) {
        table->setMinimumWidth(w);
    }

    return w;
}

void GuiTools::tableWidthToContent(QTableWidget *table)
{
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

int GuiTools::tableAutoWidth(QTableWidget *table)
{
    tableWidthToContent(table);
    return tableWidth(table, true);
}

// not working
void GuiTools::tableSetCellBorder(QTableWidget *table, int border)
{
    table->setStyleSheet(
        QString("QTableView::item {"
        "border: %1px red;"
                "background-color : none; }").arg(border) );
}

void GuiTools::tableSetGridColor(QTableWidget *table, const QColor &col)
{
    table->setStyleSheet( QString("QTableWidget { gridline-color: %1; }" ).arg(col.name()) );
}

QColor GuiTools::backColor(QWidget *widget)
{
    Q_ASSERT(widget);

    return widget->palette().color(QPalette::Window);
}

void GuiTools::setBackColor(QWidget *widget, const QColor& color)
{
    Q_ASSERT(widget);

    QPalette p = widget->palette();
    p.setColor(QPalette::Window, color);
    widget->setPalette(p);
}


void GuiTools::animBackColor(QWidget *widget, const QColor &color, quint32 cycleDuration)
{
    AnimColor* anim = new AnimColor(widget, backColor(widget), color, cycleDuration);
    mAnimColor.append(anim);
}

void GuiTools::animBackColorStop(QWidget *widget)
{
    for( QList<AnimColor*>::Iterator itt = mAnimColor.begin(); itt != mAnimColor.end(); itt ++ )    {
        if( (*itt)->widget() == widget ) {
            mAnimColor.removeOne(*itt);
        }
    }
}


GuiTools::AnimColor::AnimColor(QWidget *widget, const QColor &colorStart, const QColor &colorEnd, quint32 msec)
{
    mWidget = widget;
    mColorStart = colorStart;
    mColorEnd = colorEnd;
    mCycleDuration = msec;
    mTimeStart = gMainWindow->msecReal();
}

void GuiTools::AnimColor::update()
{
    quint32 timeCurrent = gMainWindow->msecReal();
    quint32 timeElapsed = timeCurrent - mTimeStart;
    quint32 cycles = timeElapsed / mCycleDuration;
    quint32 timeNow = timeElapsed - cycles * mCycleDuration;

    qreal k = QFCAST(timeNow) / QFCAST(mCycleDuration);

    if( k > 0.5 ) {
        k = 1.0 - k;
    }

    setBackColor(mWidget, colorize(mColorStart, mColorEnd, k) );
}


void GuiTools::onAnimUpdate()
{
    foreach (AnimColor* anim, mAnimColor) {
        anim->update();
    }
}
