#include <QProcess>
#include <QThread>
#include <QMap>

#include "os.h"
#include "logger.h"
#include "settings.h"
#include "dialogrootpass.h"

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
}

bool OS::runShellCmd(QString cmd, bool isRoot, QString* out)
{
	QProcess process1;
	QByteArray buffer;
	bool retval = false;

	if( !isRoot)
	{
		process1.start( cmd );
		if(!process1.waitForStarted())
        {
            gLog.error(QString("Process %1 waitForStarted() returns false!").arg(cmd));
			return false;
        }

        retval = process1.waitForFinished();
        buffer.append(process1.readAll());

		if( out)
            *out = QString::fromUtf8(buffer);

        if( !retval)
            gLog.error(QString("Process %1 waitForFinished() error: %2!").arg(cmd).arg(process1.errorString()));

        return retval;
	}

	QProcess process2;
	process1.setStandardOutputProcess(&process2);

	process1.start( QString("echo %1").arg(mSuPass) );
	process2.start( QString("sudo -S %1").arg(cmd) );
	process2.setProcessChannelMode(QProcess::ForwardedChannels);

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
    return gOS.runShellCmd("shutdown -R now", true);
}


#ifdef __linux__

bool OS::setupBateries()
{
    QString out;
    bool isOk = runShellCmd("upower -e", false, &out);
    if( !isOk)
    {
        gLog.error("OS::initBatteries()");
        // return false;
    }

    mBatteries.clear();
    QStringList paths = out.split("\n");

    QString batStr = "/org/freedesktop/UPower/devices/battery_";
    int batStrLen = batStr.length();

    for( QString path : paths)
    {
        if( path.left(batStrLen) == batStr )
            mBatteries.append(Battery(path));
    }

    updateBatteries();

    return true;
}

int OS::batteriesCount()
{
    return mBatteries.count();
}


native-path:          BAT0
vendor:               Hewlett-Packard
model:                Primary
serial:               00663 2013/06/21
power supply:         yes
updated:              16.12.2018 (нд) 17:31:19 EET (24 seconds ago)
has history:          yes
has statistics:       yes
battery
  present:             yes
  rechargeable:        yes
  state:               discharging
  warning-level:       none
  energy:              38,0212 Wh
  energy-empty:        0 Wh
  energy-full:         43,2752 Wh
  energy-full-design:  43,2752 Wh
  energy-rate:         7,7404 W
  voltage:             15,524 V
  time to empty:       4,9 hours
  percentage:          87%
  capacity:            100%
  technology:          lithium-ion
  icon-name:          'battery-full-symbolic'
History (charge):
  1544974279  87,000  discharging
History (rate):
  1544974279  7,740   discharging
  1544974235  9,768   discharging
  1544974213  7,755   discharging
  1544974210  14,001  discharging
"
void OS::updateBatteries()
{

    /// TODO: This should run on other than main thread!!

    QString out;
    for( Battery& b : mBatteries )
    {
        b.mIsAvailable = false;

        bool isOk = runShellCmd( QString("upower -i %1").arg(b.mName), false, &out);
        if( !isOk)
        {
            gLog.error( QString("OS::updateBatteries() on %1").arg(b.mName) );
            continue;
        }

        QStringList rows = out.split('\n');
        QMap<QString, QString> map;

        for( QString row : rows)
        {
            QStringList sl = row.split(':');
            if( sl.count() == 2 )
                map[sl[0]] = sl[1];
        }

        b.mIsAvailable = true;
        b.mCharge = map["percentage"].toFloat() * 0.01f;
        b.mIsCharging = map["state"] == "charging";

    }
}


#else

#endif

const OS::Battery OS::getBattery(const int index)
{
    if( index < 0 || index >= mBatteries.count() )
    {
        gLog.error(QString("OS::getBaterry index (%1) too big. Only %2 batteries available").arg(index).arg(mBatteries.count()));
        return Battery("<invalid>");
    }

    return mBatteries.at(index);
}
