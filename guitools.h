#ifndef GUITOOLS_H
#define GUITOOLS_H

#include <QString>

class QAbstractButton;
class QRadioButton;
class QCheckBox;
class QPushButton;
class QWidget;

class GuiTools
{
    static void setIcons(QAbstractButton* btn, const QString& className,
                         const QString& imageOn, const QString& imageOff,
                         int sx = 64, int sy = 64);
public:
    GuiTools();
    static void setRadioIcons(QRadioButton* radio, const QString& imageOn, const QString& imageOff,
                              int sx = 64, int sy = 64);
    static void setCheckIcons(QCheckBox* check, const QString& imageOn, const QString& imageOff,
                              int sx = 64, int sy = 64);

    // currently is unable to change button's pressed/released image
    static void setPushIcons(QPushButton* btn, const QString& imagePressed, const QString& imageReleased = QString(""),
                              int sx = 64, int sy = 64);

    static void setWidgetImage(QWidget* widget, const QString& image);
};

#endif // GUITOOLS_H
