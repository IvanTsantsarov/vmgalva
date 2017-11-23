#ifndef LOGGER_H
#define LOGGER_H

#include <QString>
#include <QRectF>

class Crane;
class Task;

class Logger
{
public:
	Logger();
	bool error(const QString& txt, bool isScreenMsg = true);
	void warning(const QString& txt, bool isScreenMsg = true);
	void info(const QString& txt, bool isScreenMsg = true);
	unsigned int msec();
	void ensureVisible(const QRectF& r);
	void ensureVisible(Crane* c);
	void status(const QString& txt, int msec = 3000);

	void taskAdd(Crane* crane, Task* t);
	void taskNew(Crane* crane, Task* current);
};

extern Logger gLog;

#endif // LOGGER_H
