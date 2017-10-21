#include "sceneelement.h"
#include <QScopedPointer>
#include <QSvgRenderer>
#include <QGraphicsScene>
#include <QGraphicsSvgItem>

#define UPDATE_INTERVAL (1000/20)


Animator gAnimator;

SceneElement::SceneElement(QString fileName, QGraphicsScene* scene)
{
	Q_ASSERT(scene);
	QScopedPointer<QGraphicsSvgItem> svgItem(new QGraphicsSvgItem(fileName));
	Q_ASSERT(svgItem->renderer()->isValid());
	mSvgItem = svgItem.take();
	scene->addItem(mSvgItem);
}

QPointF SceneElement::center()
{
	QRectF r = mSvgItem->boundingRect();
	return r.center();
}

void SceneElement::setX(float distance)
{
	mSvgItem->setPos(QPointF(distance, mSvgItem->pos().y()) );
}

void SceneElement::setPos(QPointF pos)
{
	mSvgItem->setPos( pos );
}


void SceneElement::rotate(float angle)
{
	mSvgItem->setRotation(mSvgItem->rotation() + angle);
}

void SceneElement::startRotation(float speed)
{
	gAnimator.rotate(this, speed);
}

void SceneElement::stopRotation()
{
	gAnimator.rotateStop(this);
}

Animator::Animator()
{
}

void Animator::init()
{
	connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdate()) );
	mTimer.start(UPDATE_INTERVAL);
}

Animator::Node* Animator::find(SceneElement* e)
{
	foreach( Node* n, mList)
	{
		if(n->e == e)
			return n;
	}

	return nullptr;
}

void Animator::rotate(SceneElement* e, float speed)
{
	Node* n = find(e);
	float a = speed / (float)UPDATE_INTERVAL;
	if( n == nullptr )
		mList.append( new Node(e, a) );
	else
		n->a = a;
}

void Animator::rotateStop(SceneElement* e, bool isInit)
{
	Q_ASSERT(e);

	if( isInit )
		e->rotate(0.0f);

	Node* n = find(e);
	if( !e)
		return;

	delete e;
	mList.removeOne(n);
}

#include "mainwindow.h"

void Animator::onUpdate()
{
	bool isUpdate = false;
	foreach( Node* n, mList)
	{
		isUpdate = true;
		n->e->rotate(n->a);
	}

	gMainWindow->updateScene();
}
