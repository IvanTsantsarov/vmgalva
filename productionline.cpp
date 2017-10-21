#include "productionline.h"
#include "productionpool.h"
#include "productionpackage.h"


ProductionLine::ProductionLine(QGraphicsScene* scene)
{
	for( int i = 0; i < 10; i ++ )
	{
		QPointF pos = QPointF(80 + i * 160, 250);
		if( i % 4 )
		{
			new ProductionPackage(scene, pos);
		}

		pos += QPointF(0, 50);
		new ProductionPool(QString("Pool #%1").arg(i), pos, pos.x(), scene);
	}
}
