#ifndef PRODUCTIONPACKAGE_H
#define PRODUCTIONPACKAGE_H

#include <QPointF>
#include <QList>

class Svg;
class QGraphicsScene;
class Pool;
class Manifacture;
class QGraphicsPathItem;
class Pool;


class Package
{
    struct Step
    {
        QGraphicsPathItem* mArrow = nullptr;
        int mPoolIndex = -1;
        QPointF mPt;
    };

	Svg* mDrum = nullptr;
	Svg* mHandle = nullptr;
    QGraphicsScene* mScene = nullptr;
	Manifacture* mManifacture = nullptr;
	int mPoolIndex = -1;
    QList<Step> mSteps;
public:
	Package(QPointF pos, QGraphicsScene* scene, Manifacture* m = nullptr);
	Manifacture* manifacture(){ return mManifacture; }
	~Package();
	void setPos(QPointF pos);
	void setRotation(int rpm = true);
    void setPool(uchar poolIndex);
    int pool();
	float hookHeight();
    void addNextStep(Pool *pool);
    bool removeStep(int poolIndex);
    void removeAllSteps();
    void showSteps(bool is);
};

#endif // PRODUCTIONPACKAGE_H
