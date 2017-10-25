#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QResizeEvent>
#include <QTimer>
#include <QTime>

namespace Ui {
class MainWindow;
}

class Line;
class Svg;

class SceneView : public QGraphicsView
{
public:
	SceneView(QWidget*& widget);

protected:

	void scrollContentsBy ( int dx, int dy );
	void mouseMoveEvent ( QMouseEvent * event );
	void mousePressEvent( QMouseEvent* event );
};


struct SceneMarker
{
	QGraphicsSimpleTextItem *t;
	QGraphicsLineItem* hl;
	QGraphicsLineItem* vl;

	void null()
	{
		t = nullptr;
		hl = nullptr;
		vl = nullptr;
	}
	void del();

	SceneMarker(){ null(); }
	~SceneMarker(){ del(); }
};

class MainWindow : public QMainWindow
{
	Q_OBJECT

	friend class SceneView;


	QTimer mTimer;
	QTime mTime;
	QTimer mTimerUpdateSerial;

	QList<Svg*> mElementScenes;
	void updateScene();
	void onSceneMouseMove( QMouseEvent * mouseEvent);
	void onSceneMousePress( QMouseEvent * mouseEvent);
	QGraphicsRectItem* mBackground = nullptr;

	SceneMarker mMarker;
	QList<SceneMarker> mMarkers;

	QPointF pointToScene(const QPoint& fromWindow);
	QPoint pointToWindow(const QPointF& fromScene);
protected:
	bool event(QEvent *e);

public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();

	QGraphicsScene mScene;
	Line* mLine = nullptr;

	void resizeEvent(QResizeEvent* event);

	void output(QString str);

	// miliseconds since start of the software
	int elapsed();

	void registerElementScene(Svg* se);
	// void registerControlElement

	void setStatus(QString str, int msec = 3000);
	void setMarker(QPoint p, bool stayOnScreen = false);

private slots:
	void onUpdate();
	void onUpdateSerialSetup();

	void on_btnPoolAdd_clicked();


	void on_btnPoolRemove_clicked();

	void on_btnClearMarkers_clicked();

private:
	Ui::MainWindow *ui;


};

extern MainWindow* gMainWindow;

#endif // MAINWINDOW_H
