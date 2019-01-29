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

    struct Record{
        bool mIsVideo = false;
        QString mFileName;

        Record(){}
        Record( bool isVideo, const QString& fileName) {
            mIsVideo = isVideo;
            mFileName = fileName;
        }
    };

    QMediaPlayer* mPlayer = nullptr;
    QVideoWidget* mVideoWidget = nullptr;
    QMap<QWidget*, Record> mRegister;

public:
    explicit DialogHelp(QWidget *parent = 0);
    ~DialogHelp();
    void addVideo(QWidget *widget, const QString &fileName);
    void addImage(QWidget *widget, const QString &fileName);

    void play(QWidget *widget);
private:
    Ui::DialogHelp *ui;

    void mousePressEvent(QMouseEvent *event);
};

#endif // DIALOGHELP_H
