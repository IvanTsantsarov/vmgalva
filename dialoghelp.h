#ifndef DIALOGHELP_H
#define DIALOGHELP_H

#include <QDialog>
#include <QMap>

class QMediaPlayer;
class QVideoWidget;


namespace Ui {
class DialogHelp;
}

class DialogHelp : public QDialog
{
    Q_OBJECT
    QMediaPlayer* mPlayer = nullptr;
    QVideoWidget* mVideoWidget = nullptr;
    QMap<QWidget*, QString> mRegister;

public:
    explicit DialogHelp(QWidget *parent = 0);
    ~DialogHelp();
    void add(QWidget *widget, const QString &fileName);

    void play(QWidget *widget);
private:
    Ui::DialogHelp *ui;

    void mousePressEvent(QMouseEvent *event);
};

#endif // DIALOGHELP_H
