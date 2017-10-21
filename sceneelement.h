#ifndef SCENEELEMENT_H
#define SCENEELEMENT_H

#include <QString>
#include <QPointF>

class QGraphicsSvgItem;
class QGraphicsScene;

class SceneElement
{
	QGraphicsSvgItem* mSvgItem = nullptr;

public:
	SceneElement(QString fileName, QGraphicsScene* scene);
	QGraphicsSvgItem* item(){ return mSvgItem; }
	operator QGraphicsSvgItem*() {return mSvgItem; }
	QPointF center();
	void setX(float distance);
	void setPos(QPointF pos);
	void rotate(float angle);

	void startRotation(float speed);
	void stopRotation();
};


#include <QTimer>
class Animator : public QObject
{
	Q_OBJECT

	struct Node
	{
		SceneElement* e = nullptr;
		float a = 0;
		Node( SceneElement* _e, float _a) { e = _e; a = _a; }
	};

	QTimer mTimer;
	QList<Node*> mList;

	Node* find(SceneElement* e);

public:
	Animator();
	void init();
	void rotate(SceneElement* e, float speed);
	void rotateStop(SceneElement* e, bool isInit = true);

private slots:
	void onUpdate();
};

extern Animator gAnimator;

#endif // SCENEELEMENT_H
