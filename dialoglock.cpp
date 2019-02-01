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

    // load from settings
    SaveSettings(s);
    quint32 interval = s.value("lock/time").toUInt();
    setInterval(interval);
    mIsPermitted = s.value("lock/permitted").toBool();

    connect(&mTimerLock, SIGNAL(timeout()), this, SLOT(onLock()) );
    // Auto lock screen dialog setup

    QFont f = font();
    f.setPointSize(18);
    setFont(f);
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
    mTimerLock.start(mInterval*1000);
}

void DialogLock::stop()
{
    mTimerLock.stop();
}

void DialogLock::setPermitted(bool is)
{
    mIsPermitted = is;
}

void DialogLock::onLock()
{
    if( !mIsPermitted || isVisible() ) {
        return;
    }
    stop();
    exec();
}

void DialogLock::on_btnLock_clicked()
{
    close();
    mTimerLock.start(mInterval);
}
