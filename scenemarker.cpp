#include "scenemarker.h"
#include <QFontMetrics>
#include <QGraphicsScene>
#include <QFont>
#include <QPointF>
#include <QGraphicsSimpleTextItem>

#define MARKER_SIZE 10
#define MARKER_SIZE_HALF (MARKER_SIZE/2)


SceneMarker::~SceneMarker()
{
	if(t) delete t;
	if(hl) delete hl;
	if(vl) delete vl;
}

void SceneMarker::update(const QPoint& p, QGraphicsView* view)
{
	QPointF ps = view->mapToScene(p);
	QGraphicsScene* scene = view->scene();

	QString text = QString("%1x%2").arg((int)ps.x()).arg((int)ps.y());

	if( !t )
	{
		t = scene->addSimpleText(text);
		hl = scene->addLine( MARKER_SIZE_HALF, 0, -MARKER_SIZE_HALF, 0 );
		vl = scene->addLine( 0, - MARKER_SIZE_HALF, 0, MARKER_SIZE_HALF );
	}else
	{
		t->setText(text);
		hl->setPos(ps);
		vl->setPos(ps);
	}

	QFont f = t->font();
	QFontMetrics fm(f);
	int w = fm.width(text);
	int h = fm.height();

	QPoint c = view->rect().center();
	int ox = p.x() < c.x() ? h : -w;
	int oy = p.y() < c.y() ? 0 : -h;
	t->setPos( ps + QPointF(ox, oy) );
}


void SceneMarker::update(const QPointF& ps, QGraphicsScene* scene )
{
	QString text = QString("%1x%2").arg((int)ps.x()).arg((int)ps.y());

	if( !t && scene )
	{
		t = scene->addSimpleText(text);
		hl = scene->addLine( MARKER_SIZE_HALF, 0, -MARKER_SIZE_HALF, 0 );
		vl = scene->addLine( 0, - MARKER_SIZE_HALF, 0, MARKER_SIZE_HALF );
	}else
	{
		Q_ASSERT(t && hl && vl);
		t->setText(text);
		hl->setPos(ps);
		vl->setPos(ps);
	}

	t->setPos( ps );
}
