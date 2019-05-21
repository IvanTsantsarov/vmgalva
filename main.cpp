#include "mainwindow.h"
#include "settings.h"
#include "Controller/Arduino/version.h"

#include <QApplication>
#include <QStandardPaths>

#include <QDir>
#include <QDebug>

int main(int argc, char *argv[])
{
    qDebug() << APPLICATION_NAME << VERSION_MAJOR << "." << VERSION_MINOR << " is starting in current dir:" << QDir::currentPath();
    qDebug() << "Qt version:"  << QT_VERSION_STR;
    qDebug() << "Config dir is:" << LineSettingsPath;

	QApplication a(argc, argv);
    qDebug() << "Platform OS:" << a.platformName();

	MainWindow w;
	w.show();
	return a.exec();
}
