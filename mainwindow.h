#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QResizeEvent>

namespace Ui {
class MainWindow;
}

class ProductionLine;

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();

	QGraphicsScene mScene;
	ProductionLine* mLine = nullptr;

	void resizeEvent(QResizeEvent* event);
	void updateScene();

private:
	Ui::MainWindow *ui;

};

extern MainWindow* gMainWindow;

#endif // MAINWINDOW_H
