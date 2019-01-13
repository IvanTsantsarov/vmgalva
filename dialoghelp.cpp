#include <QMediaPlayer>
#include <QVideoWidget>

#include "logger.h"
#include "dialoghelp.h"
#include "ui_dialoghelp.h"

DialogHelp::DialogHelp(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogHelp)
{
    ui->setupUi(this);

    mPlayer = new QMediaPlayer;
    mVideoWidget = new QVideoWidget;
    mPlayer->setVideoOutput(mVideoWidget);
    ui->mainlLayout->addWidget(mVideoWidget);

    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);

    connect(mPlayer, static_cast<void(QMediaPlayer::*)(QMediaPlayer::Error)>(&QMediaPlayer::error),
         [=](QMediaPlayer::Error error){
        gLog.error( QString("Help error:%1").arg(mPlayer->errorString()) );
        hide();
    });

    connect(mPlayer, static_cast<void(QMediaPlayer::*)(QMediaPlayer::MediaStatus)>(&QMediaPlayer::mediaStatusChanged),
         [=](QMediaPlayer::MediaStatus status){

        switch(status) {
        case QMediaPlayer::EndOfMedia: hide(); break;
        case QMediaPlayer::BufferedMedia:
            if( mPlayer->isMetaDataAvailable() )    {
                QSize sz = mPlayer->metaData("Resolution").toSize();
                if( sz.width() > 0 && sz.height() > 0) {
                    resize(sz);
                }
            }
            break;

        }

    });


}

void DialogHelp::play(QWidget *widget)
{
    if( nullptr == widget || this == widget) {
        gLog.warning("Моля клинете върху бутон!", true);
        return;
    }

    if( !mRegister.contains(widget) ) {
        widget->raise();
        gLog.info("Няма видео за този бутон!", true);
        return;
    }

    QString fileName = mRegister[widget];
    QUrl filePath = QUrl( QString("qrc:///res/help/%1").arg(fileName) );

    show();
    mPlayer->setMedia( filePath );
    mPlayer->play();

    grabMouse();
}

void DialogHelp::mousePressEvent(QMouseEvent *event)
{
    releaseMouse();
    mPlayer->stop();
    hide();
}


DialogHelp::~DialogHelp()
{
    delete ui;
}

void DialogHelp::add(QWidget *widget, const QString &fileName)
{
    mRegister[widget] = fileName;
}
