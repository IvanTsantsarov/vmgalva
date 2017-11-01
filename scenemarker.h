#ifndef SCENEMARKER_H
#define SCENEMARKER_H

#include <QGraphicsView>

class SceneMarker
{

	QGraphicsSimpleTextItem *t = nullptr;
	QGraphicsLineItem* hl = nullptr;
	QGraphicsLineItem* vl = nullptr;

	void create(QGraphicsScene* scene, QString& text, bool isCross = true);
	QPointF mPos;

public:
	void update(const QPoint& p, QGraphicsView* view, bool isCross = true);
	void update(const QPointF& ps, QGraphicsScene* scene = nullptr, bool isCross = true);
	QPointF pos(){ return mPos; }

	~SceneMarker();
};

#endif // SCENEMARKER_H
