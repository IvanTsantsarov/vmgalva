#include "guitools.h"
#include "dialoglock.h"
#include "settings.h"
#include "ui_dialoglock.h"


DialogLock::DialogLock(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogLock)

{
    ui->setupUi(this);
    GuiTools::setPushIcons(ui->btnLock, "key.png", "key.png", 256, 256 );

    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);

    QFont f = font();
    f.setPointSize(18);
    setFont(f);


    connect(&mTimerLock, SIGNAL(timeout()), this, SLOT(onLock()) );
    // Auto lock screen dialog setup

    // load from settings
    SaveSettings(s);
    setInterval(s.value("lock/time").toUInt());
    start( s.value("lock/start").toBool() );
}

DialogLock::~DialogLock()
{
    delete ui;
}

void DialogLock::setInterval(quint32 interval)
{
    mInterval = interval;
    reset();
}

void DialogLock::reset()
{
    if( mTimerLock.isActive() ) {
        start(true);
    }
}

void DialogLock::start(bool is)
{
    if( is && mIsEnabled ) {
        mTimerLock.start(mInterval*1000);
    } else {
        mTimerLock.stop();
    }
}

void DialogLock::setPermitted(bool is)
{
    mIsPermitted = is;
    if( !mIsPermitted ) {
        if( isVisible() ) {
            close();
        }
    }else {
        reset();
    }

}

void DialogLock::setEnabled(bool is)
{
    mIsEnabled = is;

    if( !mIsEnabled ) {
        mTimerLock.stop();
    } else {
        reset();
    }
}

void DialogLock::lock()
{
    mIsSimpleLock = true;
    exec();
}


void DialogLock::onLock()
{
    if( !mIsEnabled || !mIsPermitted ) {
        return;
    }

    Q_ASSERT( !isVisible() );

    stop();
    exec();
}

void DialogLock::on_btnLock_clicked()
{
    close();

    if( !mIsSimpleLock) {
        start(true);
    }
}
