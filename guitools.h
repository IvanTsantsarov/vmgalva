#ifndef GUITOOLS_H
#define GUITOOLS_H

class QAbstractButton;
class QString;
class QRadioButton;
class QCheckBox;
class QPushButton;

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
                              int sx, int sy);

    static void setPushIcons(QPushButton* btn, const QString& imagePressed, const QString& imageReleased,
                              int sx, int sy);

};

#endif // GUITOOLS_H
