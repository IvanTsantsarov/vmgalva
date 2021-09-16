#include "logger.h"
#include "mainwindow.h"
#include <QDebug>
#include <QDir>
#include <QFile>
#define LOG_DIR "log"

Logger gLog;

void Logger::appendToFile(const QString &str, Type type)
{
    if( !mFile->isOpen() )
        return;

    QString typeStr;
    switch(type)
    {
    case NONE: typeStr = "N:"; break;
    case INFO: typeStr = "I:"; break;
    case WARN: typeStr = "W:"; break;
    case ERRO: typeStr = "E:"; break;
    case ASSE: typeStr = "A:"; break;
    case DEBG: typeStr = "D:"; break;
    case CTRL: typeStr = "C:"; break;
    case QUES: typeStr = "Q:"; break;
    default:
        typeStr = "?:"; break;
        break;
    }

    QString head = QString("[%1]").arg(QDateTime::currentDateTime().toString("HH:mm:ss"));
    QString all = QString("%1%2%3\n").arg(head).arg(typeStr).arg(str);
    if( !mFile->write(all.toUtf8()) )
        qDebug() << "Error writing into log file:" << mFile->fileName();
    else
        mFile->flush();
}

Logger::Logger()
{
    QDir dir(QDir::current());
    if( !dir.exists(LOG_DIR))
        dir.mkdir(LOG_DIR);

    QString fileName = QString("%1/%2.txt").arg(LOG_DIR).arg(QDateTime::currentDateTime().toString("yyyy_MM_dd_HH_mm_ss"));
    mFile = new QFile(fileName);
    if( !mFile->open(QIODevice::WriteOnly))
        qDebug() << "Error opening log file:" << fileName;
}

Logger::~Logger()
{
    mFile->close();
}

bool Logger::error(const QString& txt, bool isScreenMsg)
{
    appendToFile(txt, Type::ERRO);
	gMainWindow->msgError(txt, isScreenMsg);
	return false;
}

void Logger::warning(const QString& txt, bool isScreenMsg)
{
    appendToFile(txt, Type::WARN);
	gMainWindow->msgWarning(txt, isScreenMsg);
}

void Logger::info(const QString& txt, bool isScreenMsg)
{
    appendToFile(txt, Type::INFO);
    gMainWindow->msgInfo(txt, isScreenMsg);
}

void Logger::debug(const QString &txt, bool isScreenMsg)
{
    appendToFile(txt, Type::DEBG);
    gMainWindow->msgInfo(txt, isScreenMsg);
}

void Logger::ctrl(const QString &txt)
{
    appendToFile(txt, Type::CTRL);
}

bool Logger::question(const QString &txt)
{
    bool result = gMainWindow->msgQuestion(txt);
    appendToFile( QString("%1=>%2").arg(txt).arg(result ? "YES" : "NO") , Type::DEBG);
    return result;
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

void Logger::ensureVisible(uint8_t ci)
{
	gMainWindow->ensureVisible(ci);
}

void Logger::status(const QString& txt, int msec)
{
	gMainWindow->setStatus(txt, msec);
	qDebug() << txt;
}

void Logger::taskAdd(uint8_t ci, Task* t)
{
	gMainWindow->addTask(ci, t);
}

void Logger::taskNew(uint8_t ci, Task* current)
{
    gMainWindow->onNextTask(ci, current);
}

void Logger::taskEnd(uint8_t ci, Task *current)
{
    gMainWindow->onEndTask(ci, current);
}

void Logger::onAddToPool(uint poolIndex)
{
    gMainWindow->onAddToPool(poolIndex);
}

void Logger::onRemoveFromPool(uint poolIndex)
{
    gMainWindow->onRemoveFromPool(poolIndex);
}

void Logger::onLockPool(uint poolIndex, bool isLock)
{
    gMainWindow->onLockPool(poolIndex, isLock);
}

void Logger::onRemovePackage(Package *pack)
{
    gMainWindow->onRemovePackage(pack);
}

void Logger::onRefreshMeasure(Crane *c, bool isHorizontal)
{
    gMainWindow->onRefreshMeasure(c, isHorizontal);
}

void Logger::onSerialSpy()
{
    gMainWindow->onSerialSpy();
}
