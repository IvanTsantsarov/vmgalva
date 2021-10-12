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

void SceneMarker::create(QGraphicsScene* scene, QString& text, bool isCross )
{
	float z = 10.0f;
	t = scene->addSimpleText(text);
	t->setZValue(z);

	if( isCross )
	{
		hl = scene->addLine( MARKER_SIZE_HALF, 0, -MARKER_SIZE_HALF, 0 );
		hl->setZValue(z);
		vl = scene->addLine( 0, - MARKER_SIZE_HALF, 0, MARKER_SIZE_HALF );
		vl->setZValue(z);
	}
}

void SceneMarker::update(const QPoint& p, QGraphicsView* view, bool isCross)
{
	QPointF ps = view->mapToScene(p);
	mPos = ps;
	QGraphicsScene* scene = view->scene();


	QString text = QString("%1x%2").arg((int)ps.x()).arg((int)ps.y());

	if( !t )
	{
		create(scene, text, isCross);
	}else
	{
		t->setText(text);
		hl->setPos(ps);
		vl->setPos(ps);
	}

    QFont f = view->scene()->font();
    t->setFont(f);
	QFontMetrics fm(f);
    int w = fm.size(Qt::TextSingleLine, text).width();
	int h = fm.height();

	QPoint c = view->rect().center();
	int ox = p.x() < c.x() ? h : -w;
	int oy = p.y() < c.y() ? 0 : -h;
	t->setPos( ps + QPointF(ox, oy) );
}


void SceneMarker::update(const QPointF& ps, QGraphicsScene* scene, bool isCross )
{
	mPos = ps;
	QString text = QString("%1x%2").arg((int)ps.x()).arg((int)ps.y());

	if( !t && scene )
	{
		create(scene, text, isCross);
	}else
	{
		Q_ASSERT(t && hl && vl);
		t->setText(text);
		hl->setPos(ps);
		vl->setPos(ps);
	}

	t->setPos( ps );
}
