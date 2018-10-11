#include "guitools.h"
#include "mainwindow.h"

#include <QRadioButton>
#include <QGroupBox>
#include <QCheckBox>
#include <QPushButton>
#include <QListWidget>

GuiTools::GuiTools()
{

}

void GuiTools::setIcons(QAbstractButton *btn, const QString &className,
                        const QString &imageOn, const QString &imageOff,
                        int sx, int sy)
{
    Q_ASSERT(btn);

    QString styleStr = QString("\
               %1::indicator\
               {\
                   width: %2px;\
                   height: %3px;\
               }\
               %1::indicator:checked {\
               image: url(:/res/%4);\
               }\
               \
               %1::indicator:unchecked {\
               image: url(:/res/%5);\
               };").arg(className).arg(sx).arg(sy).arg(imageOn).arg(imageOff);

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
