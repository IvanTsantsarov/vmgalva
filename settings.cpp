#include <QFile>
#include <QStandardPaths>
#include "settings.h"
#include <QDateTime>
#include <QListWidget>
#include <QDir>

QString Settings::fullPath(QString subPath)
{
    QString path = QStandardPaths::writableLocation(
                QStandardPaths::GenericConfigLocation);
    if( !subPath.isEmpty())
        path = path.append("/").append(subPath);
    path.replace("//", "/");
	return path;
}

bool Settings::remove(QString path)
{
	QFile f(fullPath(path));
    return f.remove();
}

bool Settings::makeCopy(QString path)
{
    QDateTime dt = QDateTime::currentDateTime();
    QString pathNew = QString("%1%2%3").arg(fullPath(SETTINGS_DIR SETTINGS_LINE_FILE))
                                       .arg(dt.toString("_hh:mm:ss_dd.MM.yy"))
                                       .arg(SETTINGS_EXT);
    QFile f(fullPath(path));
    return f.copy(pathNew);
}

void Settings::updateList(QListWidget *ls)
{
    ls->clear();

    // TODO:
    // QDir::
}
