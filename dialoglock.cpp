#include "guitools.h"
#include "dialoglock.h"
#include "ui_dialoglock.h"


DialogLock::DialogLock(QWidget *parent, quint32 interval) :
    QDialog(parent),
    ui(new Ui::DialogLock),
    mInterval(interval)
{
    ui->setupUi(this);
    GuiTools::setPushIcons(ui->btnLock, "key.png", "key.png", 256, 256 );

    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);

    connect(&mTimerLock, SIGNAL(timeout()), this, SLOT(onLock()) );
    setInterval(interval);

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
    mTimerLock.start(mInterval);
}

void DialogLock::stop()
{
    mTimerLock.stop();
}

void DialogLock::onLock()
{
    if( isVisible() ) {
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
