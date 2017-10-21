#include "productionpackage.h"
#include "sceneelement.h"

ProductionPackage::ProductionPackage(QGraphicsScene* scene)
{
	mPackage = new SceneElement(":/res/package.svg", scene);
}
