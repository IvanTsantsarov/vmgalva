#ifndef SCENEMARKER_H
#define SCENEMARKER_H

#include <QGraphicsView>

struct SceneMarker
{
	QGraphicsSimpleTextItem *t = nullptr;
	QGraphicsLineItem* hl = nullptr;
	QGraphicsLineItem* vl = nullptr;

	void update(const QPoint& p, QGraphicsView* view);
	void update(const QPointF& ps, QGraphicsScene* scene = nullptr);

	~SceneMarker();
};

#endif // SCENEMARKER_H
