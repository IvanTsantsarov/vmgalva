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

bool OS::runRootShellCmd(QString cmd)
{
	QProcess process1;
	QProcess process2;

	process1.setStandardOutputProcess(&process2);

	process1.start( QString("echo %1").arg(mSuPass) );
	process2.start( QString("sudo -S %1").arg(cmd) );
	process2.setProcessChannelMode(QProcess::ForwardedChannels);

	// Wait for it to start
	if(!process1.waitForStarted())
		return false;

	bool retval = false;
	QByteArray buffer;
	// To be fair: you only need to wait here for a bit with shutdown,
	// but I will still leave the rest here for a generic solution
	while ((retval = process2.waitForFinished()));
		buffer.append(process2.readAll());

	if( !retval )
	{
		gLog.error( QString("%1:%2").arg(cmd).arg(process2.errorString()) );
		return false;
	}

	return true;
}


void OS::chmod(QString path, QString mode)
{
	runRootShellCmd( QString("chmod %1 %2").arg(mode).arg(path));
}
