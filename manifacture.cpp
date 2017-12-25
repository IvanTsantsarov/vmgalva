#include <QDir>
#include <QStandardPaths>

#include "manifacture.h"


Manifacture::Manifacture()
{

}



void Manifacture::Step::save(QSettings& s, uint index)
{
	s.setValue(QString("%1/type").arg(index), (int)mType);
	s.setValue(QString("%1/op").arg(index), (int)mOperation);
	s.setValue(QString("%1/pool").arg(index), (int)mPool);
	s.setValue(QString("%1/sec").arg(index), (int)mSeconds);
}

bool Manifacture::save()
{
	if( mName.isEmpty())
		return false;

	if( 1 > mSteps.count() )
		return false;

	QSettings s(SETTINGS_MANIF_PATH, mName);
	s.setValue("count", mSteps.count());

	for( uint i = 0; i < (uint)mSteps.count(); i ++ )
		mSteps[i].save(s, i);

	calcDuration();
	return true;
}



Manifacture::Step Manifacture::Step::load(QSettings& s, uint index)
{
	Step step(
		(Step::Type)s.value(QString("%1/type").arg(index)).toInt(),
		(Pool::Operation)s.value(QString("%1/op").arg(index)).toInt(),
		(uchar)s.value(QString("%1/pool").arg(index)).toInt(),
		(uint)s.value(QString("%1/sec").arg(index)).toInt() );

	return step;
}

uint Manifacture::Step::remaining()
{
	int rem = (int)mSeconds - (int)mElapsed;
	return rem < 0 ? 0 : (uint)rem;
}

QTime Manifacture::Step::toTime()
{
	QTime t(0, 0, 0);
	return t.addSecs(mSeconds);
}

// returns true if step elapsed and productoin is ready to move to another step
bool Manifacture::Step::setElapsed(uint seconds)
{
	mElapsed = seconds;
	return mElapsed >= mSeconds;
}

bool Manifacture::load(const QString& name)
{
	mName = name;

	QSettings s(SETTINGS_MANIF_PATH, name);
	uint count = s.value("count").toInt();
	if( !count)
		return false;

	mSteps.clear();
	mSteps.reserve(count);

	for( uint i = 0; i < count; i ++ )
		mSteps.append(Step::load(s, i));

	calcDuration();
	mCurrentStep = -1;
	return true;
}

Manifacture::Step* Manifacture::current()
{
	if( mCurrentStep < 0 || mSteps.count() <= mCurrentStep )
		return nullptr;
	return &mSteps[mCurrentStep];
}

Manifacture::Step Manifacture::next()
{
	int step = mCurrentStep+1;
	if( mSteps.count() <= step)
		return Step();
	return mSteps[step];
}


bool Manifacture::makeStep()
{
	if( (mSteps.count() < 1) || (mSteps.count() <= mCurrentStep) )
		return false;

	mCurrentStep ++;

	if( mSteps.count() <= mCurrentStep )
		return false;

	return true;
}

void Manifacture::add(Manifacture::Step step, int before)
{
	if( before < 0)
		mSteps.append(step);
	else
		mSteps.insert(before, step);
}

bool Manifacture::removeAt(uint index)
{
	if( (uint) mSteps.count() <= index)
		return false;
	mSteps.removeAt(index);
	return true;
}

Manifacture::Step& Manifacture::at(const uint index)
{
	Q_ASSERT(index < (uint)mSteps.count());
	return mSteps[index];
}

QStringList Manifacture::files()
{
	QString path = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
	path.append("/").append(SETTINGS_MANIF_DIR);

	QDir dir(path);

	QStringList filter;
	filter.append("*.*");
	QFileInfoList list = dir.entryInfoList(filter, QDir::Files|QDir::NoDot|QDir::NoDotDot);
	QStringList result;
	foreach (QFileInfo fi, list)
		result.append(fi.baseName());

	return result;
}

uint Manifacture::elapsed()
{
	Q_ASSERT(mCurrentStep >= 0);
	uint seconds = 0;
	for( uint i = 0; i <= (uint)mCurrentStep; i++ )
		seconds += mSteps[i].elapsed();
	return seconds;
}




void Manifacture::calcDuration()
{
	mDuration = 0;
	foreach (Step step, mSteps)
		mDuration += step.seconds();
}

