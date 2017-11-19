#include "logger.h"
#include "mainwindow.h"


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

void Logger::ensureVisible(const QRectF& r, bool isCrane)
{
	gMainWindow->ensureVisible(r, isCrane);
}

void Logger::status(const QString& txt, int msec)
{
	gMainWindow->setStatus(txt, msec);
}

void Logger::taskAdd(Crane* crane, Task* t)
{
	gMainWindow->addTask(crane, t);
}

void Logger::taskNew(Crane* crane, Task* current)
{
	gMainWindow->onNextTask(crane, current);
}
