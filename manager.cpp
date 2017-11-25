#include "manager.h"
#include "line.h"
#include "pool.h"
#include "crane.h"
#include "package.h"
#include "manifacture.h"


Manager::Manager(Line* line) :
	mLine (line )
{

}

void Manager::on(bool is)
{
	mIsOn = is;
}

void Manager::off(bool is)
{
	mIsOn = !is;
}

Pool*Manager::firstFreePool(const Pool::Operation op)
{
	for( uint i = 0; i < mLine->poolsCount(); i++)
	{
		Pool* p = mLine->pool(i);
		if( op == p->operation() && p->isEmpty() && !p->isLocked() )
			return p;
	}

	return nullptr;
}

bool Manager::addPackage(const QString& manifacture)
{
	Pool* p = firstFreePool(Pool::Operation::Loading);
	if( !p)
		return false;

	return mLine->addPackage(p->index(), manifacture) >= 0;
}

void Manager::update()
{
	if( !mIsOn )
		return;

	// check for events
	for( uint i = 0; i < mLine->poolsCount(); i ++)
	{
		Pool* pool = mLine->pool(i);
		// switch(p->operation())
		if( pool->isFull() && pool->isStepReady() )
			nextStep(pool->package());
	}
}

bool Manager::nextStep(Package* p)
{
	Manifacture::Step s = p->manifacture()->next();

	// find suitable crane to move the package
	Crane* crane = nullptr;
	for( uchar i = 0; i < CRANES_COUNT; i ++ )
	{
		crane = mLine->crane((CraneIndex)i);
		if( crane->isReachable( mLine->pool(s.pool()) ) && crane->isEmpty() && !crane->isBusy() )
			break;
	}

	if( !crane )
		return false;

	mLine->cranePick((CraneIndex) crane->index(), p->manifacture()->current().pool());
	mLine->craneDrop((CraneIndex) crane->index(), s.pool());
	return true;
}



bool Manager::isHungry()
{
	return true;
}

