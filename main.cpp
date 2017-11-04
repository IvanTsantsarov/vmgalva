#include "mainwindow.h"
#include <QApplication>

#include <QDir>
#include <QDebug>

QSplashScreen* gSplash = nullptr;

int main(int argc, char *argv[])
{
	qDebug() << APPLICATION_NAME << APPLICATION_VERSION << " is starting in current dir:" << QDir::currentPath();
	QApplication a(argc, argv);

	QSplashScreen splash(QPixmap(":/res/splash.png"));
	gSplash = &splash;
	gSplash->show();

	MainWindow w;
	gSplash->setParent(&w);

	w.show();
	return a.exec();
}
