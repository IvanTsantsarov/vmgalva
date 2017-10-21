#include "productionline.h"
#include "productionpool.h"
#include "productionpackage.h"


ProductionLine::ProductionLine(QGraphicsScene* scene)
{
	for( int i = 0; i < 10; i ++ )
	{
		new ProductionPool(QString("Pool #%1").arg(i), 0, QPointF(0, i * 100), scene);
		new ProductionPackage(scene);
	}
}
