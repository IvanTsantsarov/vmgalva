#include <QFile>
#include <QStandardPaths>
#include "settings.h"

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
