#include "mainwindow.h"
#include "settings.h"
#include <QApplication>
#include <QStandardPaths>

#include <QDir>
#include <QDebug>

int main(int argc, char *argv[])
{
	qDebug() << APPLICATION_NAME << APPLICATION_VERSION << " is starting in current dir:" << QDir::currentPath();
	qDebug() << "Config dir is:" << QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
	QApplication a(argc, argv);
	MainWindow w;
	w.show();
	return a.exec();
}
