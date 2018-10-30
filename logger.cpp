#include "logger.h"
#include "mainwindow.h"
#include <QDebug>


Logger gLog;

Logger::Logger()
{

}

bool Logger::error(const QString& txt, bool isScreenMsg)
{
	gMainWindow->msgError(txt, isScreenMsg);
	return false;
}

void Logger::warning(const QString& txt, bool isScreenMsg)
{
	gMainWindow->msgWarning(txt, isScreenMsg);
}

void Logger::info(const QString& txt, bool isScreenMsg)
{
	gMainWindow->msgInfo(txt, isScreenMsg);
}

unsigned int Logger::msec()
{
    return gMainWindow->msec();
}

unsigned int Logger::msecReal()
{
    return gMainWindow->msecReal();
}

void Logger::ensureVisible(const QRectF& r)
{
	gMainWindow->ensureVisible(r);
}

void Logger::ensureVisible(CraneIndex ci)
{
	gMainWindow->ensureVisible(ci);
}

void Logger::status(const QString& txt, int msec)
{
	gMainWindow->setStatus(txt, msec);
	qDebug() << txt;
}

void Logger::taskAdd(CraneIndex ci, Task* t)
{
	gMainWindow->addTask(ci, t);
}

void Logger::taskNew(CraneIndex ci, Task* current)
{
	gMainWindow->onNextTask(ci, current);
}
