#ifndef PRODUCTIONPACKAGE_H
#define PRODUCTIONPACKAGE_H

class SceneElement;
class QGraphicsScene;

class ProductionPackage
{
	SceneElement* mPackage = nullptr;
public:
	ProductionPackage(QGraphicsScene* scene);
};

#endif // PRODUCTIONPACKAGE_H
