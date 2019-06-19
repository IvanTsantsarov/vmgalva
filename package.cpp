#include <QGraphicsScene>
#include <QGraphicsPathItem>
#include <QPainterPath>
#include "package.h"
#include "svg.h"
#include "recipe.h"
#include "line.h"

#define PACKAGE_PATH_HIGHT 400
#define PACKAGE_PATH_ARROW_SIZE 100

Package::Package(QPointF pos, QGraphicsScene* scene, Recipe* r)
{
	mDrum = new Svg(":/res/package_drum.svg", scene);
	mHandle = new Svg(":/res/package_handle.svg", scene);
    mStar = new Svg(":/res/package_star.svg", scene);
    mQuestion = new Svg(":/res/package_question.svg", scene, 10 );
    mQuestion->show(false);
    mRecipe = r;
    mScene = scene;
    setSelected(false);
	setPos(pos);
}

Package::~Package()
{
    removeAllSteps();

	delete mDrum;
	delete mHandle;
    if( mRecipe )
        delete mRecipe;

    delete mStar;
    delete mQuestion;

}

void Package::setPos(QPointF pos)
{
	QRectF r = mHandle->rect();

    QPointF posHandle = QPointF(pos.x() - r.center().x(), pos.y() - r.height());
    mHandle->setPos( posHandle );
    mStar->setPos(posHandle);
    mQuestion->setPos(posHandle);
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

void Package::setPool(uchar poolIndex)
{
    mPoolIndex = (int)poolIndex;
    removeStep(mPoolIndex);
}

int Package::pool()
{
    return mPoolIndex;
}



float Package::hookHeight()
{
    return 20;// because of svg file
}

void Package::addNextStep(Pool* pool)
{
    Q_ASSERT(pool);
    int poolIndex = pool->index();

    if( mPoolIndex < 0 || poolIndex == mPoolIndex )
        return;

    QPointF pt = pool->pos();

    Step pp;
    pp.mPoolIndex = poolIndex;
    pp.mPt = pt;

    QPainterPath qpp;

    if( mSteps.count() )
    {
        QPointF lastpt = mSteps.last().mPt;
        qpp.moveTo(lastpt);
        QPointF cpt1 = lastpt + QPointF(lastpt.x(), lastpt.y() - PACKAGE_PATH_HIGHT);
        QPointF cpt2 = pt + QPointF(pt.x(), pt.y() - PACKAGE_PATH_HIGHT);
        qpp.cubicTo(cpt1, cpt2, pt);

        QPointF apt = pt + QPointF(pt.x() - PACKAGE_PATH_ARROW_SIZE, pt.y() - PACKAGE_PATH_ARROW_SIZE);
        qpp.moveTo(apt);
        qpp.lineTo(pt);
        apt = pt + QPointF(pt.x() + PACKAGE_PATH_ARROW_SIZE, pt.y() - PACKAGE_PATH_ARROW_SIZE);
        qpp.moveTo(apt);
        qpp.lineTo(pt);

        pp.mArrow = mScene->addPath(qpp);
    }

    mSteps.append(pp);
}

bool Package::removeStep(int poolIndex)
{
    if( poolIndex < 0 )
        return false;

    int i = 0;
    for(QList<Package::Step>::iterator it = mSteps.begin(); it != mSteps.end(); it ++, i ++)
    {
        Step s = *it;
        if( s.mPoolIndex == poolIndex )
        {
            if( s.mArrow )
                delete s.mArrow;
            mSteps.removeAt(i);
            return true;
        }
    }

    return false;
}

void Package::removeAllSteps()
{
    foreach( Step s, mSteps)
    {
        if( s.mArrow )
            delete s.mArrow;
    }

    mSteps.clear();
}

void Package::showSteps(bool is)
{
    foreach( Step s, mSteps)
    {
        if( s.mArrow )
            s.mArrow->setVisible(is);
    }
}

void Package::setSelected(bool is)
{
    mStar->show(is);
}

void Package::setRecipe(Recipe *r, Line* line)
{
    if( mRecipe )
        delete mRecipe;
    mRecipe = r;
    updateRecipe(line);

    mIsWrongStep = false;
    setQuestion(false);
}

bool Package::hasRecipe()
{
    return mRecipe && mRecipe->isValid();
}

bool Package::updateRecipe(Line* line)
{
    bool isBlink = false;

    if( nullptr == recipe() ) {
        isBlink = false;
    } else {
        Recipe::Step s = recipe()->impossibleStep();
        if( s.isValid() && mDrum ) {
            isBlink = true;
        } else {
            isBlink = false;
        }
    }


    if( isBlink ) {
        if( !mDrum->isBlinking() ) {
            mDrum->startBlink(500, 100);
            mHandle->startBlink(500, 100);
        }
    } else {
        if( mDrum->isBlinking() ) {
            mDrum->stopBlink(false);
            mHandle->stopBlink(false);
        }
    }

    if( line && line->pool(mPoolIndex) ) {
        mIsWrongStep = line->pool(mPoolIndex)->operation() != mRecipe->current()->operation(line);
        if( mIsWrongStep && !isQuestion() ) {
            setQuestion(true);
        }else if( !mIsWrongStep && isQuestion() ) {
            setQuestion(false);
        }

        return mIsWrongStep;
    }

    return true;
}

void Package::setQuestion(bool is)
{
    if( !mQuestion) {
        return;
    }

    mQuestion->show(is);

    if( is ) {
        mQuestion->startBlink();
    } else {
        mQuestion->stopBlink(true);
    }
}

bool Package::isQuestion()
{
   return mQuestion->isVisible();
}

