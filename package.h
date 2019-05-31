#ifndef PRODUCTIONPACKAGE_H
#define PRODUCTIONPACKAGE_H


#include <QPointF>
#include <QList>

#include "Controller/Arduino/defines.h"

class Svg;
class QGraphicsScene;
class Pool;
class Recipe;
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
    Svg* mStar = nullptr;
    QGraphicsScene* mScene = nullptr;
	Recipe* mRecipe = nullptr;
	int mPoolIndex = -1;
    QList<Step> mSteps;
    CraneIndex mCraneIndex = CraneIndex::Invalid;
public:
    Package(QPointF pos, QGraphicsScene* scene, Recipe* r = nullptr);
    inline Recipe* recipe(){ return mRecipe; }
	~Package();
	void setPos(QPointF pos);
	void setRotation(int rpm = true);

    void setPool(uchar poolIndex);
    void removePool(){ mPoolIndex = -1;}
    bool isInPool(){ return 0 <= mPoolIndex; }
    int pool();

    void setCrane(CraneIndex ci){ mCraneIndex = ci; }
    void removeCrane(){ mCraneIndex = CraneIndex::Invalid; }
    bool isOnCrane(){ return CraneIndex::Invalid != mCraneIndex;}
    CraneIndex crane(){ return mCraneIndex; }


	float hookHeight();
    void addNextStep(Pool *pool);
    bool removeStep(int poolIndex);
    void removeAllSteps();
    void showSteps(bool is);
    void setSelected(bool is = true);

    void setRecipe(Recipe* r);
    bool hasRecipe();

    void updateRecipe();

};

#endif // PRODUCTIONPACKAGE_H
