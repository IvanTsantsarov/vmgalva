#ifndef GUITOOLS_H
#define GUITOOLS_H

#include <QListWidgetItem>
#include <QString>
#include <QTimer>

class QAbstractButton;
class QRadioButton;
class QCheckBox;
class QPushButton;
class QListWidget;
class QWidget;
class QGroupBox;
class QPropertyAnimation;
class QTableWidget;
class GuiArrow;


class GuiTools : public QObject
{
    Q_OBJECT

    static void setIcons(QAbstractButton* btn, const QString& className,
                         const QString& imageOn, const QString& imageOff,
                         int sx = 64, int sy = 64);

    GuiArrow* mArrow = nullptr;

    class AnimColor : public QObject {
        QWidget* mWidget = nullptr;
        QColor mColorStart, mColorEnd;
        quint32 mCycleDuration = 0;
        quint32 mTimeStart = 0;

    public:
        AnimColor(QWidget* widget, const QColor& colorStart, const QColor& colorEnd, quint32 msec);
        void update();
        QWidget* widget(){ return mWidget; }
    };

    QList<AnimColor*> mAnimColor;
    QTimer mTimerAnim;

public:
    GuiTools();
    void setup();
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

    static void setBackColor(QWidget* widget, const QColor& color);
    static QColor backColor(QWidget* widget);

    void animBackColor(QWidget* widget, const QColor& color, quint32 cycleDuration = 400);
    void animBackColorStop(QWidget* widget);

    void arrow(QWidget* w = nullptr, int msec = 3000);

    static QColor colorize(const QColor& col, const QColor& paint, qreal k);

    static int tableWidth(QTableWidget* table, bool isSetAsMinWidth = false);
    static void tableWidthToContent(QTableWidget* table);
    static int tableAutoWidth(QTableWidget* table);
    static void tableSetCellBorder(QTableWidget* table, int border);
    static void tableSetGridColor(QTableWidget* table, const QColor& col);


private slots:
    void onAnimUpdate();
};

extern GuiTools* gGuiTools;

#endif // GUITOOLS_H
