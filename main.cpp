#include "mainwindow.h"
#include <QApplication>

#include <QDir>
#include <QDebug>

int main(int argc, char *argv[])
{
	qDebug() << APPLICATION_NAME << APPLICATION_VERSION << " is starting in current dir:" << QDir::currentPath();
	QApplication a(argc, argv);

	MainWindow w;
	w.show();

	return a.exec();
}
