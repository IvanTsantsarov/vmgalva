#include <QRadioButton>
#include <QDebug>
#include <QGroupBox>
#include <QCheckBox>
#include <QPushButton>
#include <QListWidget>
#include <QSvgRenderer>
#include <QPropertyAnimation>

#include "macros.h"
#include "guitools.h"
#include "mainwindow.h"


#ifndef Q_OS_LINUX
    #define CONVERT_SVG 1
#endif

GuiTools gGuiTools;

GuiTools::GuiTools()
{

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

void GuiTools::animJump(QWidget *widget)
{
    GuiAnimJump* anim = new GuiAnimJump(widget, 1.2, 5, 1000);

}


GuiAnimJump::GuiAnimJump(QWidget *widget, qreal scale, int loopsCount, int msec)
{
    mAnim = new QPropertyAnimation(widget, "size");

    mAnim->setLoopCount(loopsCount * 2);
    mAnim->setDuration(msec);
    mScale = scale;

    updateNewSize(0);

    connect( mAnim, SIGNAL(currentLoopChanged(int)), this, SLOT(loopChanged(int)) );
}

void GuiAnimJump::updateNewSize(int loop)
{
    qreal scale = mScale * (1.0 - QFCAST(loop) / QFCAST(mAnim->loopCount()));
    bool isBigger = (loop % 2) > 0;
    QWidget* widget = reinterpret_cast<QWidget*>(mAnim->targetObject());
    mAnim->setStartValue(widget->size() * (isBigger ? scale : 1.0 - scale));
    mAnim->setEndValue(widget->size() * scale);
}

void GuiAnimJump::animFinished()
{
    deleteLater();
}

void GuiAnimJump::loopChanged(int loop)
{
    updateNewSize(loop);
}

#include <guiarrow.h>

void GuiTools::arrow(QWidget *w)
{
//      QSplashScreen* ss = new QSplashScreen( gMainWindow, QPixmap(":/res/gui_arrow.png") );
//      ss->show();
//      ss->move( w->pos() - QPoint(ss->size().width(), ss->size().height()) );
    GuiArrow* a = new GuiArrow();
    a->show();
}
