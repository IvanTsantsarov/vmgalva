#include <QProcess>
#include <QThread>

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
	QSettings s(SETTINGS_LINE_PATH);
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
			return false;

        while ((retval = process1.waitForFinished()))
			buffer.append(process1.readAll());

		if( out)
			*out = QString::fromLatin1(buffer);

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
