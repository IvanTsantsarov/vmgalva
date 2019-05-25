#ifndef LOGGER_H
#define LOGGER_H

#include <QString>
#include <QRectF>

#include "Controller/Arduino/defines.h"

class Crane;
class Task;
class QFile;
class Package;

class Logger
{
    enum Type
        {
            NONE = 0,
            DEBG = 1,
            INFO = 2,
            WARN = 3,
            ERRO = 4,
            ASSE = 5,
            CTRL = 6
        };

    void appendToFile(const QString &str, Type type);
public:


	Logger();
    ~Logger();
	bool error(const QString& txt, bool isScreenMsg = false);
	void warning(const QString& txt, bool isScreenMsg = false);
	void info(const QString& txt, bool isScreenMsg = false);
    void debug(const QString& txt, bool isScreenMsg = false);
    void ctrl(const QString& txt);

	unsigned int msec();
    unsigned int msecReal();
	void ensureVisible(const QRectF& r);
	void ensureVisible(CraneIndex ci);
	void status(const QString& txt, int msec = 3000);
    QFile* mFile = nullptr;

	void taskAdd(CraneIndex ci, Task* t);
	void taskNew(CraneIndex ci, Task* current);
    void taskEnd(CraneIndex ci, Task* current);

    void onAddToPool(uint poolIndex);
    void onRemoveFromPool(uint poolIndex);
    void onLockPool(uint poolIndex, bool isLock);
    void onRemovePackage(Package* pack);
};

extern Logger gLog;

#endif // LOGGER_H
