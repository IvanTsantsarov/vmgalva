#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QResizeEvent>
#include <QTimer>
#include <QTime>

namespace Ui {
class MainWindow;
}

class Line;
class ElementScene;

class MainWindow : public QMainWindow
{
	Q_OBJECT

	QTimer mTimer;
	QTime mTime;

	QList<ElementScene*> mElementScenes;
	void updateScene();
	QGraphicsRectItem* mBackground = nullptr;

public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();

	QGraphicsScene mScene;
	Line* mLine = nullptr;

	void resizeEvent(QResizeEvent* event);

	// miliseconds since start of the software
	int elapsed();

	void registerElementScene(ElementScene* se);
	// void registerControlElement

private slots:
	void onUpdate();

	void on_btnPoolAdd_clicked();

	void on_sliderZoom_sliderMoved(int position);

private:
	Ui::MainWindow *ui;


};

extern MainWindow* gMainWindow;

#endif // MAINWINDOW_H
