#include "package.h"
#include "svg.h"
#include "manifacture.h"

Package::Package(QPointF pos, QGraphicsScene* scene, Manifacture* m)
{
	mDrum = new Svg(":/res/package_drum.svg", scene);
	mHandle = new Svg(":/res/package_handle.svg", scene);
	mManifacture = m;
	setPos(pos);
}

Package::~Package()
{
	delete mDrum;
	delete mHandle;
	if( mManifacture )
		delete mManifacture;
}

void Package::setPos(QPointF pos)
{
	QRectF r = mHandle->rect();
	mHandle->setPos( QPointF(pos.x() - r.center().x(), pos.y() - r.height()) );
	mDrum->setPos(pos);
	mDrum->rotate(0);
}

void Package::setRotation(int rpm)
{
	if( rpm )
		mDrum->startRotation(rpm);
	else
		mDrum->stopRotation();
}



float Package::hookHeight()
{
	return 20;// because of svg file
}

