#include <QDir>

#include "manifacture.h"
#include "macros.h"

#define MANIF_NAME_LEN 20

Manifacture::Manifacture()
{

}



void Manifacture::Step::save(QSettings& s, uint index)
{
    s.setValue(QString("%1/type").arg(index), static_cast<int>(mType) );
    s.setValue(QString("%1/op").arg(index), static_cast<int>(mOperation) );
    s.setValue(QString("%1/pool").arg(index), static_cast<int>(mPool) );
    s.setValue(QString("%1/sec").arg(index), static_cast<int>(mSeconds) );
}

void Manifacture::Step::save(QByteArray& ba)
{
    BYTE_ARRAY_APPEND(ba, mType);
    BYTE_ARRAY_APPEND(ba, mOperation);
    BYTE_ARRAY_APPEND(ba, mPool);
    BYTE_ARRAY_APPEND(ba, mSeconds);
    BYTE_ARRAY_APPEND(ba, mElapsed);
}


void Manifacture::Step::load(QByteArray &ba, int& pos)
{
    BYTE_ARRAY_READ(ba, mType, pos);
    BYTE_ARRAY_READ(ba, mOperation, pos);
    BYTE_ARRAY_READ(ba, mPool, pos);
    BYTE_ARRAY_READ(ba, mSeconds, pos);
    BYTE_ARRAY_READ(ba, mElapsed, pos);
}


bool Manifacture::save()
{
	if( mName.isEmpty())
		return false;

	if( 1 > mSteps.count() )
		return false;

    ManifSettings(s, mName);
	s.setValue("count", mSteps.count());

    for( int i = 0; i < mSteps.count(); i ++ ) {
        mSteps[i].save(s, static_cast<uint>(i) );
    }

	calcDuration();
    return true;
}

void Manifacture::save(QByteArray& ba)
{
    BYTE_ARRAY_APPEND(ba, mDuration);
    BYTE_ARRAY_APPEND(ba, mCurrentStep);

    QByteArray utf8 = mName.toUtf8();
    int sz = utf8.size();
    BYTE_ARRAY_APPEND(ba, sz);
    if( sz )
        ba += utf8;

    int c = mSteps.count();
    BYTE_ARRAY_APPEND(ba, c);

    for( int i = 0; i < c; i ++ )
      mSteps[i].save(ba);
}

void Manifacture::load(QByteArray &ba, int& pos)
{
    BYTE_ARRAY_READ(ba, mDuration, pos);
    BYTE_ARRAY_READ(ba, mCurrentStep, pos);

    int sz;
    BYTE_ARRAY_READ(ba, sz, pos);
    if( sz )
    {
        QByteArray utf8 = ba.mid(pos, sz);
        mName = QString::fromUtf8(utf8);
        pos += utf8.count();
    }

    int c;
    BYTE_ARRAY_READ(ba, c, pos);
    for( int i = 0; i < c; i ++ )
    {
        Step s;
        s.load(ba, pos);
        mSteps.append(s);
    }
}



Manifacture::Step Manifacture::Step::load(QSettings& s, uint index)
{
	Step step(
        static_cast<Step::Type>(s.value(QString("%1/type").arg(index)).toInt()),
        static_cast<Pool::Operation>(s.value(QString("%1/op").arg(index)).toInt()),
        static_cast<uchar>(s.value(QString("%1/pool").arg(index)).toInt()),
        static_cast<uint>(s.value(QString("%1/sec").arg(index)).toInt()));

	return step;
}

uint Manifacture::Step::remaining()
{
    int rem = static_cast<int>(mSeconds) - static_cast<int>(mElapsed);
    return rem < 0 ? 0 : static_cast<uint>(rem);
}

QTime Manifacture::Step::toTime()
{
	QTime t(0, 0, 0);
    return t.addSecs( static_cast<int>(mSeconds) );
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

    ManifSettings(s, name);
    uint count = s.value("count").toUInt();
	if( !count)
		return false;

	mSteps.clear();
    mSteps.reserve(static_cast<int>(count) );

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
    if( static_cast<uint>(mSteps.count()) <= index)
		return false;
    mSteps.removeAt( static_cast<int>(index) );
	return true;
}

Manifacture::Step& Manifacture::at(const uint index)
{
    Q_ASSERT(index < static_cast<uint>(mSteps.count()) );
    return mSteps[static_cast<int>(index)];
}

QStringList Manifacture::files()
{
    QDir dir(ManifSettingsPath);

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
    int seconds = 0;
    for( int i = 0; i <= mCurrentStep; i++ )
		seconds += mSteps[i].elapsed();
    return static_cast<uint>(seconds);
}

Manifacture *Manifacture::createObject(const QString &name)
{
    Manifacture* manifactureObject = new Manifacture();
    manifactureObject->load(name);
    if( !manifactureObject->isValid() )
    {
        delete manifactureObject;
        return nullptr;
    }

    return manifactureObject;
}

void Manifacture::calcDuration()
{
	mDuration = 0;
	foreach (Step step, mSteps)
		mDuration += step.seconds();
}

