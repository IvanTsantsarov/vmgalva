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
        Q_UNUSED(error);
        gLog.error( QString("Help error:%1").arg(mPlayer->errorString()) );
        hide();
    });

    connect(mPlayer, static_cast<void(QMediaPlayer::*)(QMediaPlayer::MediaStatus)>(&QMediaPlayer::mediaStatusChanged),
         [=](QMediaPlayer::MediaStatus status){

        switch(status) {
        case QMediaPlayer::EndOfMedia: hide(); break;
        case QMediaPlayer::BufferedMedia:
            if( mPlayer->isMetaDataAvailable() )    {
                QSize sz = mVideoWidget->sizeHint() + QSize(20, 20);;
                setMinimumSize(sz);
                setMaximumSize(sz);
            }
            break;
        default:
            // just to avoid warning
            break;

        }

    });


}

void DialogHelp::play(QWidget *widget)
{
    if( nullptr == widget || this == widget) {
        gLog.warning(tr("Please click on the button!"), true);
        return;
    }

    gLog.info( widget->toolTip(), true );

    if( !mRegister.contains(widget) ) {
        hide();
        return;
    }

    Record rec = mRegister[widget];

    ui->labelImage->setVisible(!rec.mIsVideo);
    QString filePath = QString("qrc:///res/help/%1").arg(rec.mFileName);

    if( rec.mIsVideo ) {
        QUrl url = QUrl( filePath );
        mPlayer->setMedia( url );
        mPlayer->play();
    }else {
        QPixmap pixmap(filePath);
        ui->labelImage->setPixmap(pixmap);
    }

    show();

    grabMouse();
}

void DialogHelp::mousePressEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    releaseMouse();
    mPlayer->stop();
    hide();
}


DialogHelp::~DialogHelp()
{
    delete ui;
}

void DialogHelp::addVideo(QWidget *widget, const QString &fileName)
{
    mRegister[widget] = Record( true, fileName );
}

void DialogHelp::addImage(QWidget *widget, const QString &fileName)
{
    mRegister[widget] = Record( false, fileName );
}
