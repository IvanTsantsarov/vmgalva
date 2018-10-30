#ifndef LOGGER_H
#define LOGGER_H

#include <QString>
#include <QRectF>

#include "Controller/Arduino/defines.h"

class Crane;
class Task;

class Logger
{
public:
	Logger();
	bool error(const QString& txt, bool isScreenMsg = false);
	void warning(const QString& txt, bool isScreenMsg = false);
	void info(const QString& txt, bool isScreenMsg = false);
	unsigned int msec();
    unsigned int msecReal();
	void ensureVisible(const QRectF& r);
	void ensureVisible(CraneIndex ci);
	void status(const QString& txt, int msec = 3000);

	void taskAdd(CraneIndex ci, Task* t);
	void taskNew(CraneIndex ci, Task* current);
};

extern Logger gLog;

#endif // LOGGER_H
