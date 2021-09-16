#include <QFileInfo>

#include "line.h"
#include "task.h"
#include "package.h"
#include "crane.h"
#include "logger.h"
#include "ethernet.h"
#include "pool.h"
#include "recipe.h"
#include "settings.h"
#include "macros.h"
#include "line.h"
#include "Controller/Arduino/device.h"
#include "Controller/Arduino/version.h"


#define LINE_STATE_VERSION 4
#define LINE_STATE_PATH "state.bin"
#define PRODUCTION_RPM 6

#define CRANE_FRONT_COLOR QColor(183, 78, 78)
#define CRANE_BACK_COLOR QColor(78, 78, 183)

Line::Line(uint8_t cranesCount, QGraphicsScene* scene, float width, float height, float minDistPool)
{
    Pool::initOperations();

	mScene = scene;
	mSize = QSize(width, height);
    mParams.mMinDistPool = minDistPool;

    mEth = new EthernetPort();
    mEth->setup();

    mCranes.reserve(cranesCount);
}

Line::~Line()
{
	delete mEth;
}

void Line::simEnable(bool is)
{
    mIsSimulation = is;
    mEth->sendBool(Cmd::Simulation, mIsSimulation, 0 );
}

void Line::simSetSpeed(float k)
{
	mSimSpeed = k;
    mEth->sendFloat(Cmd::SimulationSpeed, k, 0);
}

bool Line::setMode(const Line::Mode m)
{
	if( m == mMode)
		return true;

    for(uchar i = 0; i < mCranes.count(); i ++)
	{
        Crane* c = mCranes[i];
        c->taskCancelAll();
        c->showAreaStart(m == Mode::Manual);
        c->stopNow();
        c->setVisualStatus();
	}

    // unlock all pools
    for(uchar i = 0; i < mPools.count(); i ++)
    {
        for(uchar j = 0; j < mCranes.count(); j ++)
            pool(i)->unlock(mCranes[j]);

        pool(i)->hideAnim();
    }

    mModePrev = mMode;
	mMode = m;
    if( Mode::Manual == mMode )
        mIsReadyForAuto = false;

    return true;
}

void Line::addCrane()
{
    bool index = mCranes.count();
    bool isOdd = index % 2;
    Crane* cp = mCranes.count() ? mCranes.last() : nullptr;
    Crane* c = new Crane( QString("Crane %1").arg(index), isOdd ? CRANE_FRONT_COLOR : CRANE_BACK_COLOR,
                          index, QPointF(50, 0), mScene, this);
    mCranes.append(c);
    if( cp ) {
        c->copyFrom(cp);
    }
}

void Line::removeCrane(uint8_t index)
{
    if( mCranes.count() >= index ) {
        gLog.error(QString(tr("Crane with index %1 not existing!")).arg(index) );
    }


    delete mCranes[index];
    mCranes.remove(index);
}


int Line::addPool(uint op, float distance, float offV)
{
    int minDist = mPools.size() ? mPools.last()->distance() + mParams.mMinDistPool : mParams.mMinDistPool;
	if( distance < minDist )
	{
        gLog.error(QString(tr("Pool should be on minimum distance of") + " %1" + tr("mm")).arg(minDist) );
		return -1;
	}

    Pool* pool = new Pool( mPools.size(), (Pool::Operation)op, QPointF(distance, mSize.height()), mScene, offV );
	mPools.append(pool);

	return mPools.size()-1;
}


bool Line::addPackageCrane(int ci, const QString& recipe, uint initialSeconds)
{
    return addPackageCrane( ci, Recipe::createObject(recipe), initialSeconds);
}

bool Line::addPackageCrane(int ci, Recipe *recipe, uint initialSeconds)
{
    Crane* c = crane(ci);
    if( c->package())
        return false;
    Package* package = new Package(c->pos(), mScene, recipe);
    c->attach(package);
    return true;
}

bool Line::addPackagePool(int poolIndex, const QString& recipe, uint initialSeconds)
{
    return addPackagePool(poolIndex, Recipe::createObject(recipe), initialSeconds );
}

bool Line::addPackagePool(int poolIndex, Recipe* recipe, int initialSeconds )
{
    if( poolIndex >= mPools.size() )
		return false;

	Pool* p = pool(poolIndex);
    if(p->isFull() || p->isLocked() || p->isBlocked())
		return false;

    Package* package = new Package(p->center(), mScene, recipe);
	mPackages.append(package);
	p->dropPackage(package, initialSeconds);

	return true;
}


bool Line::removePackageCrane(int ci)
{
	Crane* c = crane(ci);

	Package* pack = c->package();
    if( !pack) {
        return false;
    }

    gLog.onRemovePackage(pack);
	mPackages.removeOne(pack);
	delete pack;

    return c->detach();
}

bool Line::removePackagePool(int poolIndex)
{
	Package* pack = nullptr;
	Q_ASSERT( pool(poolIndex) );
    pack = pool(poolIndex)->package();

	if( !pack )
		return false;

    gLog.onRemovePackage(pack);
	mPackages.removeOne(pack);
    pool(poolIndex)->pickPackage();
    delete pack;
    return true;
}

bool Line::removePool(int index)
{
    if( !IN_RANGE(index, mPools.size()) ) {
        return false;
    }

	delete mPools[index];
	mPools.removeAt(index);
	return true;
}

bool Line::startPool(const int index, bool isOn)
{
    if( !IN_RANGE(index, mPools.size()) ) {
		return false;
    }

	if( isOn)
		mPools[index]->setRotation(-PRODUCTION_RPM);
	else
		mPools[index]->setRotation(0);

	return true;
}


void Line::deselectAllPools()
{
	foreach (Pool* p, mPools)
		p->markSelected(false);
}


bool Line::selectPool(const int index)
{
    Pool* p = pool(index);
    if( !p)		 {
        return false;
    }
	deselectAllPools();
    p->markSelected();
	return true;
}

int Line::selectedPool()
{
	for( int i = 0; i < mPools.count(); i ++ )
		if( mPools[i]->isSelected())
			return i;

	return -1;
}


bool Line::hoverPool(const int index)
{
    Pool* p = pool(index);
    if( !p) {
        return false;
    }
    p->markSelected();
    return true;
}

Pool* Line::pool(const int index)
{
    if( !IN_RANGE(index, mPools.size()) ) {
        return nullptr;
    }
    return mPools[index];
}

Package*Line::package(const int index)
{
    if( !IN_RANGE(index, mPackages.size()) ) {
        return nullptr;
    }

    return mPackages.at(index);
}

Crane* Line::crane(int index)
{
    if( !IN_RANGE(index, mCranes.size()) ) {
        return nullptr;
    }

    return mCranes[index];
}

Pool *Line::nearbyPool(int ci)
{
    float pos = crane(ci)->pos().x();
    return nearbyPool(pos);
}

Pool *Line::nearbyPool(float pos)
{
    int minDist = mSize.width();
    int index = 0;
    for( int i = 0; i < mPools.count(); i ++)
    {
        int dist = qAbs( static_cast<int>(pos - pool(i)->pos().x()) );
        if( dist < minDist)
        {
            minDist = dist;
            index = i;
        }
    }

    return pool(index);
}

void Line::sendParams()
{
    mEth->sendCmd( Cmd::CranesCount, mCranes.count() );
    mEth->sendInt( Cmd::CraneMinDist, int(mParams.mMinDistCrane), 0 );
    mEth->sendInt( Cmd::CraneMinDistOk, int(mParams.mMinDistCraneOk), 0 );

	// send crane parameters
    for( uchar i = 0; i < mCranes.count(); i ++)
        mCranes[i]->sendParams();

    simSetSpeed(mSimSpeed);
    simEnable(mIsSimulation);
    mEth->sendCmd(Cmd::SetupEnd, 0);
    qDebug() << "Params sent to controller";
}

void Line::commandReady()
{
	uint8_t ci = (uint8_t)mEth->index();
	Crane* c = crane(ci);

    if( nullptr == c) {
        gLog.error("Line::commandReady(): Wrong crane index. Restart controler!");
        return;
    }
	switch(mEth->cmd())
	{
        case Cmd::CraneH:
            c->setVisualX( mEth->toFloat() );
            gLog.ensureVisible(ci);
        break;

        case Cmd::CraneV:
            c->setVisualY( mEth->toFloat() );
            gLog.ensureVisible(ci);
        break;

        case Cmd::CraneArrivedH:
            c->onPathNode(true, gLog.msec());
        break;

        case Cmd::CraneArrivedV:
            c->onPathNode(false, gLog.msec());
        break;

        case Cmd::CraneDriverH:
            c->showDirAnim(true, mEth->toInt());
        break;

        case Cmd::CraneDriverV:
            c->showDirAnim(false, mEth->toInt());
        break;

        case Cmd::CraneLeftCollision:
            crane(mEth->index())->onCollisionLeft(mEth->toBool());
        break;
        case Cmd::CraneRightCollision:
            crane(mEth->index())->onCollisionRight(mEth->toBool());
        break;

        case Cmd::Log:
            // text is comming with specieid size
            mEth->freeBufferInit(mEth->toShort());
        break;

		case Cmd::Error:
			handleError();
		break;


		case Cmd::MemFree:
			gLog.info(QString("Free mem:%1").arg(mEth->toInt()));
		break;

        case Cmd::Pause:
            mIsPaused = mEth->toBool();
            gLog.info(mIsPaused ? "Paused" : "Unpaused");
        break;

        case Cmd::Alive:
            // send back alive command
            mEth->sendAlive();
        break;

        case Cmd::CraneRealH:
        {
            Crane* c = crane(mEth->index());
            Crane::Params p = crane(mEth->index())->params();
            p.mHoriz.mLaser.mDistS = mEth->toFloat();
            p.mHoriz.mLaser.mDistP = pool(selectedPool())->distance();
            c->setParams(p);
            gLog.onRefreshMeasure(c, true);
            gLog.info(QString("Horizontal DistS (real from laser) of crane %1 set to %2").arg(mEth->index()).arg(int(p.mHoriz.mLaser.mDistS)));
        }
        break;

        case Cmd::CraneRealV:
        {
            Crane* c = crane(mEth->index());
            Crane::Params p = crane(mEth->index())->params();
            p.mVert.mLaser.mDistS = mEth->toFloat();
            p.mVert.mLaser.mDistP = pool(selectedPool())->distance();
            c->setParams(p);
            gLog.onRefreshMeasure(c, false);
            gLog.info(QString("Vertical DistS (real from laser) of crane %1 set to %2").arg(mEth->index()).arg(int(p.mHoriz.mLaser.mDistS)));
        }
        break;

        case Cmd::DeviceTest:
        {
            bool isOk = mEth->toBool();
            QString str = QString(tr("Device test %1 !")).arg( isOk ? tr("OK") : tr("FAILED"));
            if( isOk ) {
                gLog.info(str, true);
            }else {
                gLog.error(str, true);
            }
        }
        break;

        case Cmd::SerialSpy: {
            gLog.onSerialSpy();
        }
        break;

		default:
		break;
	}

	mEth->removeCommand();
}

void Line::handleError()
{
    Device::Type dev = mEth->device();
    gLog.error(QString( tr("Error") + ":(%1) %2, " + tr("Dev.") + ": %3, " + tr("SubErr") + ": (%4) %5")
               .arg((uint8_t)mEth->error())
               .arg(errString(mEth->error()))
               .arg(Device::name(dev))
               .arg(mEth->errorSub())
               .arg(Device::subErr(dev, mEth->errorSub())) );
}



bool Line::update()
{
	if( !mEth->isConnected())
        return false;

    // update first commands
    while( mEth->update() )
    {
        if( mEth->freeBuffer() )
        {
            QString plcMsg = QString::fromLatin1(reinterpret_cast<const char*>(mEth->freeBuffer()), mEth->freeBufferLen());
            gLog.ctrl(plcMsg);
        }else
            commandReady();
    }


    // then update cranes
    for( uchar i = 0; i < mCranes.count(); i ++ )
	{
		Crane* c = mCranes[i];
        c->pathUpdate(gLog.msec());


        if( !c->isPath() ) {

            // call taskNext
            Task::Status nextTaskStatus = c->taskNext();

            if( Task::Status::Error == nextTaskStatus && (c->tasksAvailable() || c->currentTask().isValid()) )
			{

                Task t = c->currentTask();

                if( t.pool() )
                    t.pool()->hideAnim();

                gLog.error(QString("%1 " + tr("error") + " %2 " + tr("on task") + " %3 (" + tr("Pool") + " %4)")
						   .arg(c->name())
						   .arg(t.errorString())
						   .arg(t.typeString())
                           .arg(t.pool() ? t.pool()->index() : -1), true);
			}
        }


        // check for current collision
        if( c->isEscaping() || !c->hasCollision() ) {
            // no collision, or there is an escape - continue
            continue;
        }

        Crane* cc = c->craneCollisionLeft() ? c->craneCollisionLeft() : c->craneCollisionRight();

        // it other crane is already escaping from this one
        // proceed with course
        if( cc->isEscaping() && cc->escapeCrane() == c ) {
            continue;
        }

        // escape those whose not busy
        if( !c->isBusy() && cc->isBusy() ) {
            c->escapeFrom(cc, mParams.mMinDistCraneOk);
            continue;
        }else
        if( c->isBusy() && !cc->isBusy() ) {
            cc->escapeFrom(c, mParams.mMinDistCraneOk);
            continue;
        }

        if( isManual() ) {
            // next steps works only in semi and full auto
            continue;
        }

        // both cranes have interuptable tasks, now it's time to make a dessision
        Task thisTask = c->currentTask();
        Task otherTask = cc->currentTask();

        if( !thisTask.isValid() || !otherTask.isValid() ) {
            // should not be here!!
            // TODO: put some notifications here!
            continue;
        }

        // Continue if both crane tasks are not interruptable
        // and show error message
        if( !c->isInteruptable() && !cc->isInteruptable() ) {
            gLog.error(tr("Both cranes collided in not interuptable movement! Change save distance!"));
            continue;
        }

        // retreat those who's is interuptable
        if( cc->isInteruptable() && !c->isInteruptable() ) {
            cc->escapeFrom(c, mParams.mMinDistCraneOk);
            continue;
        }else
        if( c->isInteruptable() && !cc->isInteruptable() ) {
            c->escapeFrom(cc, mParams.mMinDistCraneOk);
            continue;
        }


        // if both cranes are interuptable
        // choose who to retreat by the distance

        // calculate save distance as both half width plus save distance
        float distThis = qAbs(thisTask.pool()->pos().x() - c->pos().x());
        float distOther = qAbs(otherTask.pool()->pos().x() - cc->pos().x());

        // choose who to retreat by the distance
        if( distThis < distOther ) {
            cc->escapeFrom(c, mParams.mMinDistCraneOk);
        }else {
            c->escapeFrom(cc, mParams.mMinDistCraneOk);
        }
	}

    // update pools
    foreach (Pool* p, mPools)
        p->update();


	// manage start rects
    if( Mode::Manual == mMode )
	{
		mIsReadyForAuto = true;
        for(uchar i = 0; i < mCranes.count(); i ++)
		{
			if( !mCranes[i]->checkAreaStart() )
			{
				mCranes[i]->showAreaStart(true);
				mIsReadyForAuto = false;
			}else
            {
				mCranes[i]->showAreaStart(false);
            }
		}
	}



    return true;
}

QPointF Line::cranePos(uint8_t ci)
{
	return crane(ci)->pos();
}


bool Line::isReadyForAuto()
{
	return mIsReadyForAuto;
}

void Line::craneMoveH(uint8_t ci, int dir)
{
	Crane* c = crane(ci);
	c->pathClear();
	mEth->sendInt(Cmd::CraneMoveH, dir, c->index());
}

void Line::craneMoveV(uint8_t ci, int dir)
{
	Crane* c = crane(ci);
	c->pathClear();
    mEth->sendInt(Cmd::CraneMoveV, dir, c->index());
}

void Line::craneChooseBest(uint8_t &ci, Task::Type taskType, Crane **c, int poolIndex)
{
    Crane* bestCrane = bestCraneForTheTask(taskType, poolIndex);
    if( bestCrane && bestCrane->index() != ci ) {
        if( gLog.question(QString(tr("Crane %1 is better then selected crane %2. Do you wont other to do the task?").arg(bestCrane->index()+1).arg(ci+1))) ) {
            *c = bestCrane;
            ci = bestCrane->index();
        }
    }
}

bool Line::craneTaskCheck(Crane* c, int poolIndex)
{
    // perform simple check
    if( !c || !isReadyForAuto() || !pool(poolIndex) )
        return false;

    return true ;
}

bool Line::cranePick(uint8_t ci, int fromPool, uint secDry, bool isWait)
{
    if( isPaused() ) {
        return false;
    }

	Crane* c = crane(ci);
	if( !craneTaskCheck(c, fromPool) )
		return false;


    craneChooseBest(ci, Task::Type::Pick, &c, fromPool);

    if( !c->taskPick(isWait, pool(fromPool), pool(fromPool)->operation() == Pool::Operation::Loading ? 0 : secDry * 1000))
        return false;

    // TODO: check to remove other cranes from the pathway

    pool(fromPool)->showPickAnim();
	return true;
}

bool Line::craneDrop(uint8_t ci, int atPool, bool isWait)
{
    if( isPaused() ) {
        return false;
    }

	Crane* c = crane(ci);
	if( !craneTaskCheck(c, atPool) )
		return false;

    craneChooseBest(ci, Task::Type::Drop, &c, atPool);

    if( !c->taskDrop(isWait, pool(atPool)))
        return false;

    pool(atPool)->showDropAnim();
	return true;
}

bool Line::craneDropick(uint8_t ci, int atPool, uint secDown, uint secDry, bool isWait)
{
    if( isPaused() ) {
        return false;
    }

	Crane* c = crane(ci);
    if( !craneTaskCheck(c, atPool) )
        return false;

    return c->taskDropick(isWait, pool(atPool), secDry * 1000, secDown * 1000);
}

bool Line::craneDropret(uint8_t ci, int atPool, bool isWait)
{
    if( isPaused() ) {
        return false;
    }

	Crane* c = crane(ci);

    if( !craneTaskCheck(c, atPool) )
        return false;

    if( !c->taskDropret(isWait, pool(atPool)))
        return false;

    pool(atPool)->showDropAnim();
	return true;
}

bool Line::craneGoto(uint8_t ci, int atPool)
{
    if( isPaused() ) {
        return false;
    }

	Crane* c = crane(ci);
	if( !craneTaskCheck(c, atPool) )
		return false;
    return c->taskGoto(pool(atPool));
}

void Line::cranesGotoInitial()
{
    for( int i = 0; i < cranesCount(); i ++ ) {

        Crane* c = crane(i);
        Pool* p = nearbyPool((uint8_t)c->index());
        c->gotoInitial(p);
    }
}

bool Line::areCranesInitial()
{
    for( int i = 0; i < cranesCount(); i ++ ) {

        Crane* c = crane(i);
        if( !c->checkAreaStart()) {
            return false;
        }
    }

    return true;
}

void Line::craneCancelCurrentTask(uint8_t ci)
{
	Crane* c = crane(ci);
	c->taskCancelCurrent(mEth);
}

void Line::craneCancelAllTasks(uint8_t ci)
{
    crane(ci)->taskCancelAll();
}


bool Line::cranePool(uint8_t ci, uint pi)
{
	if( !isReadyForAuto() )
		return false;

	Crane* c = crane(ci);
	Pool* p = pool(pi);

	c->taskGoto(p, Pool::Operation::Loading == p->operation() ? 0 : 5000);
    return false;
}

void Line::showInMM(bool is)
{
    for( uchar i = 0; i < mCranes.count(); i ++ )
        mCranes[i]->showInMM(is);
}

bool Line::stateSave()
{
    if( mIsLoadingState )
        return true;

    QByteArray ba;
    quint8 c;

    // add version first
    c = LINE_STATE_VERSION;
    BYTE_ARRAY_APPEND(ba, c);

    c = static_cast<quint8>(cranesCount());
    BYTE_ARRAY_APPEND(ba, c);
    for( quint8 i = 0; i < c; i++ )
        mCranes[i]->save(ba);

    c = static_cast<quint8>(poolsCount());
    BYTE_ARRAY_APPEND(ba, c);
    for( quint8 i = 0; i < c; i++ )
        mPools[i]->save(ba);

    // calculate and append a checksum
    c = 0;
    for( int i = 0; i < ba.count(); i ++)
        c ^= ba[i];
    BYTE_ARRAY_APPEND(ba, c);

    QFile f(LINE_STATE_PATH);
    if( !f.open(QIODevice::WriteOnly))
    {
        gLog.error("Line state save file error opening");
        return false;
    }

    if( f.write(ba) != ba.count() )
    {
        gLog.error("Line state save file error writing");
        return false;
    }

    f.flush();

    return true;
}

bool Line::stateLoad()
{
    QFile f(LINE_STATE_PATH);

    if( !f.exists() )
    {
        gLog.info("Line state load file not existing. Skipping...");
        return true;
    }

    if( !f.open(QIODevice::ReadOnly))
    {
        gLog.error("Line state load file opening");
        return false;
    }

    QFileInfo fi(f);
    QDateTime lastSave = fi.lastModified();
    gLog.info( QString("Line last saved: %1").arg(lastSave.toString()) );
    qint64 secAgo = lastSave.secsTo( QDateTime::currentDateTime() );

    int pos = 0;
    QByteArray ba = f.readAll();
    if( ba.count() != f.size() )
    {
        gLog.error("Line state load file error reading");
        return false;
    }

    int minSz = 2 + mPools.count() * Pool::recordSizeMin() +
                mCranes.count() * Crane::recordSizeMin() +
                static_cast<int>(sizeof(quint8));

    if( ba.count() < minSz )
    {
        gLog.error("Line state load file invalid size");
        return false;
    }

    quint8 c = 0;
    int count = ba.size() - 1;
    for( int i = 0; i < count; i ++)
        c ^= ba[i];

    if( c != static_cast<quint8>(ba[count]) )
    {
        gLog.error("Line state load file invalid checksum");
        return false;
    }

    quint8 version;
    BYTE_ARRAY_READ(ba, version, pos);
    if( LINE_STATE_VERSION != version ) {
        gLog.info("Version changed. Loading state skipped...");
        return true;
    }

    BYTE_ARRAY_READ(ba, c, pos);
    if( c != cranesCount() )
    {
        gLog.error("Line state load file invalid cranes count");
        return false;
    }

    mIsLoadingState = true;
    for( quint8 i = 0; i < c; i++ )
    {
        Recipe* m = mCranes[i]->load(ba, pos);
        if( m )
            addPackageCrane( mCranes[i]->index(), m );
    }

    BYTE_ARRAY_READ(ba, c, pos);
    if( c != poolsCount() )
    {
        gLog.error("Line state load file invalid pools count");
        mIsLoadingState = false;
        return false;
    }

    for( quint8 i = 0; i < c; i++ )
    {
        Recipe* m = mPools[i]->load(ba, pos);
        if( m )
            addPackagePool(i, m, -secAgo);// -1 means - do not restart the clock
    }

    mIsLoadingState = false;
    return true;
}

qint64 Line::secondsBetweenPools(uint pool1, uint pool2)
{
    Crane* c = mCranes[0];
    float distance = c->calculateTimeH(pool(pool1)->distance(), pool(pool2)->distance());
    return qRound(distance);
}

Crane *Line::firstFullCrane()
{
    for( int i = 0; i < cranesCount(); i ++) {
        if( crane(i)->isFull() ) {
            return crane(i);
        }
    }

    return nullptr;
}

void Line::retranslate()
{
    Pool::initOperations();

    for( int i = 0; i < mPools.count(); i ++ ) {
        pool(i)->retranslate();
    }

    for( int i = 0; i < mCranes.count(); i ++ ) {
        crane(i)->retranslate();
    }
}

Crane* Line::bestCraneForTheTask(Task::Type taskType, int poolIndex)
{
    int lastCrane = -1;
    int lastDist = mSize.width();
    Pool* pp = pool(poolIndex);


    for( auto i = 0; i < mCranes.count(); i ++) {
        Crane* c = crane(i);

        if( !c->canReachPool(poolIndex))
            continue;


        // check task compatibily
        if( !Task::isCompatible(taskType, c->isFull())) {
            continue;
        }

        // check task with this crane
        Task t( false, taskType, c, pp, c->isFull() );
        if( !t.check()) {
            continue;
        }

        Task lt = c->lastTask();
        float pos = lt.isValid() && lt.pool() ?
                    lt.pool()->pos().x() :
                    c->pos().x();

        float d = pos - mPools[poolIndex]->pos().x();
        d = d * d;

        if( -1 == lastCrane ) {
            lastCrane = c->index();
            lastDist = d;
            continue;
        }

        Crane* lc = crane(lastCrane);

        if( lc->tasksCount() < c->tasksCount() ) {
            continue;
        }

        if( d < lastDist ) {
            lastCrane = c->index();
            lastDist = d;
        }
    }

    return crane(lastCrane);
}

void Line::onConnected()
{
    sendParams();
    foreach(Crane* c, mCranes) {
        c->onConnected();
    }
}


