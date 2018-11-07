#include "guitools.h"
#include "mainwindow.h"

#include <QRadioButton>
#include <QGroupBox>
#include <QCheckBox>
#include <QPushButton>
#include <QListWidget>
#include <QSvgRenderer>

GuiTools::GuiTools()
{

}

bool GuiTools::convertSvgPng(const QString &svgPath, const QString &pngPath, int cx, int cy)
{
    // Load your SVG
    QSvgRenderer renderer(svgPath);

    // Prepare a QImage with desired characteritisc
    QImage image(cx, cy, QImage::Format_ARGB32);
    image.fill(0x00000000);  // make transparent

    // Get QPainter that paints to the image
    QPainter painter(&image);
    renderer.render(&painter);

    // Save, image format based on file extension
    return image.save(pngPath);
}

void GuiTools::setIcons(QAbstractButton *btn, const QString &className,
                        const QString &imageOn, const QString &imageOff,
                        int sx, int sy)
{
    Q_ASSERT(btn);

    QString imageOnPath, imageOffPath;

    imageOnPath = QString("%1%2").arg(":/res/").arg(imageOn);
    imageOffPath = QString("%1%2").arg(":/res/").arg(imageOff);


    // TODO: WHen someday svg file support on Windows is done
    // remove this code
#ifndef __linux__
    if( imageOn.right(3) == "svg" )
    {

        QString imageOnPng = imageOn + ".png";
        QFile f(imageOnPng);
        if( !f.exists() )
            GuiTools::convertSvgPng(imageOnPath, imageOnPng, sx, sy);
        imageOnPath = imageOnPng;
    }

    if( imageOff.right(3) == "svg" )
    {
        QString imageOffPng = imageOff + ".png";
        QFile f(imageOffPng);
        if( !f.exists() )
            GuiTools::convertSvgPng(imageOffPath, imageOffPng, sx, sy);
        imageOffPath = imageOffPng;
    }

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

    QString styleStr = QString("\
               QPushButton\
               {\
                   width: %1px;\
                   height: %2px;\
                   qproperty-iconSize: %1px %2px;\
                   qproperty-icon: url(:/res/%3) on, url(:/res/%4) off;\
                }\
                 QPushButton:pressed{\
                 qproperty-icon: url(:/res/%3) on;\
                 border:0px;\
               };").arg(sx).arg(sy).arg(imagePressed).arg(imageReleased);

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
