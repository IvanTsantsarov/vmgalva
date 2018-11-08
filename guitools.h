#ifndef GUITOOLS_H
#define GUITOOLS_H

#include <QListWidgetItem>
#include <QString>

class QAbstractButton;
class QRadioButton;
class QCheckBox;
class QPushButton;
class QListWidget;
class QWidget;
class QGroupBox;

class GuiTools
{
    static void setIcons(QAbstractButton* btn, const QString& className,
                         const QString& imageOn, const QString& imageOff,
                         int sx = 64, int sy = 64);
public:
    GuiTools();
    static bool convertSvgPng(const QString &svgPath, const QString& pngPath, int cx, int cy);
    static QString convertSvgPngRes(const QString &svgName, int cx, int cy);

    static void setRadioIcons(QRadioButton* radio, const QString& imageOn, const QString& imageOff,
                              int sx = 64, int sy = 64);
    static void setCheckIcons(QCheckBox* check, const QString& imageOn, const QString& imageOff,
                              int sx = 64, int sy = 64);




    // currently is unable to change button's pressed/released image
    static void setPushIcons(QPushButton* btn, const QString& imagePressed, const QString& imageReleased = QString(""),
                              int sx = 64, int sy = 64);

    static void setWidgetImage(QWidget* widget, const QString& image);

    static void setListItemDataPtr(QListWidget* list, int row, void *ptr);
    static void setListItemDataPtr(QListWidgetItem* item, void *ptr);


    static void* getListItemDataPtr(QListWidget* list, int row);
    static void *getListItemDataPtr(QListWidgetItem* item);

    static void msgError(const QString& str);
    static void msgInfo(const QString& str);
};

#endif // GUITOOLS_H
