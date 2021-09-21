#include <QFile>
#include <QStandardPaths>
#include "settings.h"
#include <QDateTime>
#include <QComboBox>
#include <QDir>

QString Settings::fullDir()
{
    QString result = QStandardPaths::writableLocation(
                QStandardPaths::GenericConfigLocation);

    return result.append("/").append(SETTINGS_DIR);
}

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
                                       .arg(dt.toString("_hh:mm:ss_dd-MM-yyyy"))
                                       .arg(SETTINGS_EXT);
    QFile f(fullPath(path));
    return f.copy(pathNew);
}

void Settings::updateList(QComboBox *ls)
{
    ls->clear();
    QString dirName = fullDir();
    QDir dir(dirName);

    QStringList fileNames = dir.entryList(QDir::Files|QDir::NoDotAndDotDot, QDir::Time);

    fileNames.removeOne(SETTINGS_LINE_FULL_NAME);

    foreach(QString fileName, fileNames) {
        ls->addItem(fileName);
    }
}
