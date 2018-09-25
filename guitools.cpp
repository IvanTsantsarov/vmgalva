#include "guitools.h"

#include <QRadioButton>
#include <QCheckBox>
#include <QPushButton>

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
