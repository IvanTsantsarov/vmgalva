#include <QThread>
#include <QMap>
#include <QSoundEffect>
#include <QDebug>
#include <QFile>

#include "os.h"
#include "logger.h"
#include "settings.h"
#include "dialogrootpass.h"

//#include "testunit.h" // trash



#ifdef Q_OS_LINUX
    #define SCRIPT_UPDATE "update.sh"
    #define SCRIPT_START "start.sh"
#elif defined Q_OS_WIN
    #define SCRIPT_UPDATE "update.bat"
    #define SCRIPT_START "start.bat"
#endif


#define UPDATE_SOUNDS_INTERVAL 1000

OS gOS;

OS::OS()
{

}

void OS::init()
{
    LineSettings(s);
	// super user password for executing linux commands
	QString pass = s.value("su/pass").toString();
	if( pass.isEmpty() )
	{
		DialogRootPass d;
		pass = d.ask();
		s.setValue("su/pass", pass);
	}
	mSuPass = pass;

    connect(&mTimerSounds, SIGNAL(timeout()), this, SLOT(updateSounds()) );
    mTimerSounds.start(UPDATE_SOUNDS_INTERVAL);


    // copy update script in current directory
    QFile fileUpdate(SCRIPT_UPDATE);
    QFile fileResource(":/scripts/" SCRIPT_UPDATE);
    fileUpdate.remove();
    fileResource.copy(SCRIPT_UPDATE);

    QFile fileStart(SCRIPT_START);
    QFile fileResourceStart(":/scripts/" SCRIPT_START);
    fileStart.remove();
    fileResourceStart.copy(SCRIPT_START);

#ifdef Q_OS_LINUX
    runShellCmd("chmod a+x " SCRIPT_UPDATE);
    runShellCmd("chmod a+x " SCRIPT_START);
#endif

}

bool OS::runShellCmd(QString cmd, bool isRoot, QString* out, int *exitCode, bool isAsync)
{
	QProcess process1;
	QByteArray buffer;
	bool retval = false;

	if( !isRoot)
	{
		process1.start( cmd );

        if( isAsync ) {
            return true;
        }

        if(!process1.waitForStarted())
        {
            gLog.error(QString("Process %1 waitForStarted() returns false!").arg(cmd));
			return false;
        }

        retval = process1.waitForFinished();
        QByteArray strOut = process1.readAllStandardOutput();
        buffer.append(strOut);
        QByteArray strErr = process1.readAllStandardError();
        buffer.append(strErr);

        qDebug() << cmd << "\nexit:" << process1.exitCode() << "\nstdout:" << QString::fromUtf8(strOut) << "\nstderr:" << QString::fromUtf8(strErr);

		if( out)
            *out = QString::fromUtf8(buffer);

        if( !retval)
            gLog.error(QString("Process %1 waitForFinished() error: %2!").arg(cmd).arg(process1.errorString()));

        if( exitCode )
            *exitCode = process1.exitCode();

        return retval;
	}

	QProcess process2;
	process1.setStandardOutputProcess(&process2);

	process1.start( QString("echo %1").arg(mSuPass) );
	process2.start( QString("sudo -S %1").arg(cmd) );
	process2.setProcessChannelMode(QProcess::ForwardedChannels);

    if( isAsync ) {
        return true;
    }

	// Wait for it to start
	if(!process1.waitForStarted())
		return false;


	// To be fair: you only need to wait here for a bit with shutdown,
	// but I will still leave the rest here for a generic solution
    while ((retval = process2.waitForFinished()))
		buffer.append(process2.readAll());

	if( !retval )
	{
		gLog.error( QString("%1:%2").arg(cmd).arg(process2.errorString()), false );
		return false;
	}

    return true;
}

QProcess* OS::runProcess(QString cmd)
{
    QProcess* process = new QProcess();
    process->start(cmd);
    return process;
}

void OS::chmod(QString path, QString mode)
{
	runShellCmd( QString("chmod %1 %2").arg(mode).arg(path), true);
}

bool OS::shuthdown()
{
	return gOS.runShellCmd("shutdown -P now", true);
}

bool OS::restart()
{
    return gOS.runShellCmd("shutdown -r now", true);
}


#ifdef Q_OS_LINUX

bool OS::setupBateries()
{

    QString out;
#ifndef  TEST_UNIT
    bool isOk = runShellCmd("upower -e", false, &out);
    if( !isOk)
    {
        gLog.error("OS::initBatteries()");
        // return false;
    }
#else
    out = TestUnit::powerDevices();
#endif

    mBatteries.clear();
    QStringList paths = out.split("\n");

    QString batStr = "/org/freedesktop/UPower/devices/battery_";
    int batStrLen = batStr.length();

    for( QString path : paths)
    {
        if( path.trimmed().left(batStrLen) == batStr )
            mBatteries.append(new Battery(path));
    }

    updateBatteries();

    return true;
}

int OS::batteriesCount()
{
    return mBatteries.count();
}


#elif defined Q_OS_WIN
bool OS::setupBateries()
{
    return false; // not implemented
}

int OS::batteriesCount()
{
    return 0; // not implemented
}
#endif

void OS::updateBatteries()
{
    foreach( Battery* b, mBatteries )
        b->update();
}


Battery* OS::getBattery(const int index)
{
    if( index < 0 || index >= mBatteries.count() )
    {
        gLog.error(QString("OS::getBaterry index (%1) too big. Only %2 batteries available").arg(index).arg(mBatteries.count()));
        return nullptr;
    }

    return mBatteries.at(index);
}

float OS::averageBatteryCharge()
{
    float count = 0;
    float charge = 0.0f;
    foreach( Battery* b, mBatteries )
    {
        if( !b->available())
            continue;
        charge += b->charge();
        count += 1.0f;
    }

    return charge / count;
}

int OS::avalableBatteries()
{
    int count = 0;
    foreach( Battery* b, mBatteries )
    {
        if( b->available())
            count ++;
    }

    return count;
}

int OS::chargingBatteries()
{
    int count = 0;
    foreach( Battery* b, mBatteries )
    {
        if( b->available() && b->isCharging())
            count ++;
    }

    return count;
}

bool OS::play(const QString &fileName)
{
#ifndef Q_DEBUG
    if( !OS::fileExists(fileName))
        return false;
    QSound::play(fileName);
#else
    Q_UNUSED(fileName);
#endif
    return true;
}

int OS::playSound(const QString &fileName, int loops)
{
#ifndef Q_DEBUG
    QSound* snd = new QSound(fileName, this);
    snd->setLoops(loops < 0 ? QSound::Infinite : loops);
    snd->play();
    snd->deleteLater();
    mSound[++mSoundId] = snd;
#else
    Q_UNUSED(fileName);
    Q_UNUSED(loops);
#endif


    return mSoundId;
}

/*
void OS::stopSound(int &id)
{
    if( !isValidSound(id) )
        return;

    QSound* snd = mSound[id];
    if( nullptr == snd )
        return;

    snd->stop();
    mSound.remove(id);
    id = -1;
}

bool OS::isValidSound(int id)
{
    return id > 0 && nullptr != mSound[id];
}

bool OS::isSoundPlaying(int id)
{
    if( !isValidSound(id))
        return false;

    return !mSound[id]->isFinished();
}
*/

bool OS::fileExists(const QString &filePath)
{
    return QFile::exists(filePath);
}

QByteArray OS::fileReadAll(const QString &filePath)
{
    QFile file(filePath);
    if( !file.open(QIODevice::ReadOnly)) {
        return QByteArray();
    }
    return file.readAll();
}

QString OS::fileReadAllString(const QString &filePath)
{
    return QString::fromUtf8( fileReadAll(filePath) );
}

void OS::updateSounds()
{
/*
    for(QMap<int, QSound*>::const_iterator it = mSound.begin(); it != mSound.end(); it ++)
    {
        if( it.value()->isFinished() )
            mSound.remove(it.key());
    }
*/
}

Battery::Battery(const QString &name)
{
    mName = name;
    mProc = new QProcess;

    connect(mProc, SIGNAL(readyReadStandardOutput()), this, SLOT(updateFromStdOut()) );

    connect(mProc, static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished),
          [=](int exitCode, QProcess::ExitStatus exitStatus){
        Q_UNUSED(exitCode);
        Q_UNUSED(exitStatus);

        // qDebug() << "Updating battery finished!"; // trash
        mIsUpdating  = false;
    });

    connect(mProc, SIGNAL(errorOcured(QProcess::ProcessError)), this,
          SLOT( [=](QProcess::ProcessError errorCode){
        QString errorString;
        switch(errorCode)
        {
        case QProcess::FailedToStart: errorString = "Failed to start"; break;
        case QProcess::Crashed: errorString = "Crashed"; break;
        case QProcess::Timedout: errorString = "Timeout"; break;
        case QProcess::WriteError: errorString = "Write error"; break;
        case QProcess::ReadError: errorString = "Read error"; break;
        case QProcess::UnknownError: errorString = "Unknown error"; break;
        default: errorString = "Unspecified error"; break;
        }

        gLog.error(QString("Battery %1 process error %2:%3").arg(mName).arg(mProc->objectName()).arg(errorString) );
    }) );

}

Battery::~Battery()
{
    disconnect(this, SLOT(updateFromStdOut()));
    disconnect(this, SLOT(updateFinished()) );
    mProc->terminate();
    delete mProc;
    mProc = nullptr;
}

void Battery::update()
{
    if( mIsUpdating )
        return;

    QStringList args;
    args.append("-i");
    args.append(mName);
    mProc->start("upower", args);
    mIsUpdating  = true;
    // qDebug() << "Battery update"; // trash
}

void Battery::updateFromStdOut()
{
    // qDebug() << "Battery string received"; // trash
#ifndef TEST_UNIT
    updateFromString( QString::fromUtf8(mProc->readAllStandardOutput()) );
#else
    updateFromString(TestUnit::battery());
#endif
}



void Battery::updateFromString(const QString &str)
{
    QStringList rows = str.split('\n');
    QMap<QString, QString> map;

    for( QString row : rows)
    {
        QStringList sl = row.split(':');
        if( sl.count() == 2 )
            map[sl[0].trimmed()] = sl[1].trimmed();
    }

    mIsAvailable = true;
    mCharge = map["percentage"].remove('%').toFloat() * 0.01f;
    mIsCharging = map["state"] == "charging";
}




