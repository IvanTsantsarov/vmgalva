#include <QFile>
#include <QStandardPaths>
#include "settings.h"

QString Settings::fullPath(QString subPath)
{
    QString path = QStandardPaths::writableLocation(
                QStandardPaths::AppConfigLocation);
    if( !subPath.isEmpty())
        path = path.append("/").append(subPath);
	return path;
}

bool Settings::remove(QString path)
{
	QFile f(fullPath(path));
	return f.remove();
}
