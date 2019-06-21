#include <QDir>

#include "recipe.h"
#include "macros.h"
#include "line.h"

#define MANIF_NAME_LEN 20

Recipe::Recipe()
{

}


Recipe::Step Recipe::Step::load(QSettings& s, uint index)
{
    Step step(
        static_cast<int>(index),
        static_cast<Step::Type>(s.value(QString("%1/type").arg(index)).toInt()),
        static_cast<Pool::Operation>(s.value(QString("%1/op").arg(index)).toInt()),
        s.value(QString("%1/pool").arg(index)).toInt(),
        static_cast<uint>(s.value(QString("%1/sec").arg(index)).toInt()),
        s.value(QString("%1/is_dip").arg(index)).toBool(),
        static_cast<uint>(s.value(QString("%1/secm").arg(index)).toInt()) );

    return step;
}


void Recipe::Step::save(QSettings& s, uint index)
{
    s.setValue(QString("%1/type").arg(index), static_cast<int>(mType) );
    s.setValue(QString("%1/op").arg(index), static_cast<int>(mOperation) );
    s.setValue(QString("%1/pool").arg(index), mPoolIndex );
    s.setValue(QString("%1/sec").arg(index), static_cast<int>(mSeconds) );
    s.setValue(QString("%1/secm").arg(index), static_cast<int>(mSecondsMax) );
    s.setValue(QString("%1/is_dip").arg(index), mIsDip );
}

void Recipe::Step::save(QByteArray& ba)
{
    BYTE_ARRAY_APPEND(ba, mOperation);
    BYTE_ARRAY_APPEND(ba, mType);
    BYTE_ARRAY_APPEND(ba, mPoolIndex);
    BYTE_ARRAY_APPEND(ba, mSeconds);
    BYTE_ARRAY_APPEND(ba, mSecondsMax);
    BYTE_ARRAY_APPEND(ba, mElapsed);
    BYTE_ARRAY_APPEND(ba, mIsDip);
}


void Recipe::Step::load(QByteArray &ba, int& pos)
{
    BYTE_ARRAY_READ(ba, mOperation, pos);
    BYTE_ARRAY_READ(ba, mType, pos);
    BYTE_ARRAY_READ(ba, mPoolIndex, pos);
    BYTE_ARRAY_READ(ba, mSeconds, pos);
    BYTE_ARRAY_READ(ba, mSecondsMax, pos);
    BYTE_ARRAY_READ(ba, mElapsed, pos);
    BYTE_ARRAY_READ(ba, mIsDip, pos);
}

Pool::Operation Recipe::Step::operation(Line* line) const
{
    if( nullptr == line || !isExact()) {
        return mOperation;
    }

    return line->pool(mPoolIndex)->operation();
}

void Recipe::save(QByteArray& ba)
{
    BYTE_ARRAY_APPEND(ba, mDuration);
    BYTE_ARRAY_APPEND(ba, mCurrentStep);
    BYTE_ARRAY_APPEND(ba, mDrySeconds);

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
void Recipe::load(QByteArray &ba, int& pos)
{
    BYTE_ARRAY_READ(ba, mDuration, pos);
    BYTE_ARRAY_READ(ba, mCurrentStep, pos);
    BYTE_ARRAY_READ(ba, mDrySeconds, pos);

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
        Step s(i);
        s.load(ba, pos);
        mSteps.append(s);
    }
}

bool Recipe::save()
{
    if( mName.isEmpty())
        return false;

    if( 1 > mSteps.count() )
        return false;

    RecipesSettings(s, mName);
    s.setValue("count", mSteps.count());
    s.setValue("dry_sec", mDrySeconds );

    for( int i = 0; i < mSteps.count(); i ++ ) {
        mSteps[i].save(s, static_cast<uint>(i) );
    }

    calcDuration();
    return true;
}


bool Recipe::load(const QString& name)
{
    mName = name;

    RecipesSettings(s, name);
    mDrySeconds = s.value("dry_sec").toUInt();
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




uint Recipe::Step::remaining()
{
    int rem = static_cast<int>(mSeconds) - static_cast<int>(mElapsed);
    return rem < 0 ? 0 : static_cast<uint>(rem);
}

uint Recipe::Step::overtime()
{
    int rem = static_cast<int>(mSeconds) - static_cast<int>(mElapsed);
    if( rem < 0) {
         return static_cast<uint>(-rem);
    }
    return 0;
}

QTime Recipe::Step::toTime(bool isMaxDuration)
{
	QTime t(0, 0, 0);
    return t.addSecs( static_cast<int>(isMaxDuration ? mSecondsMax : mSeconds) );
}

// returns true if step elapsed and productoin is ready to move to another step
bool Recipe::Step::setElapsed(uint seconds)
{
	mElapsed = seconds;
    return mElapsed >= mSeconds;
}

Recipe::Step* Recipe::current()
{
    if( mCurrentStep < 0 || mSteps.count() <= mCurrentStep )
        return nullptr;
    return &mSteps[mCurrentStep];
}

Recipe::Step* Recipe::next(int ahead)
{
    int stepIndex = mCurrentStep + 1 + ahead;
    Q_ASSERT( 0 <= stepIndex );

    if( mSteps.count() <= stepIndex)
        return nullptr;
    return &mSteps[stepIndex];
}

void Recipe::setNextStepPoolIndex(uchar poolIndex)
{
    int step = mCurrentStep + 1;
    if( !IN_RANGE(step, mSteps.count())) {
        return;
    }

    mSteps[step].setPoolIndex(poolIndex);
}

Recipe::Step Recipe::impossibleStep()
{
    if( !isValid() ) {
        return Step();
    }

    for(int i = mCurrentStep >= 0 ? mCurrentStep : 0; i < mSteps.count(); i ++) {
        if( !mSteps[i].possible() ) {
            return mSteps[i];
        }
    }

    return Step();
}

void Recipe::clearImpossibles()
{
    for( int i = 0; i < count(); i ++ ) {
        mSteps[i].setPossible(true);
    }
}

QString Recipe::Step::info()
{
    if( !isValid() ) {
        return "<?>";
    }
    return QString( "%1 %2" ).arg(index() + 1).arg( Pool::opDesc(mOperation).name() );
}


bool Recipe::update(uint poolIndex)
{
    if( (mSteps.count() < 1) || (mSteps.count() <= mCurrentStep) )
        return false;

    if( mStepPool < 0 || static_cast<uint>(mStepPool) != poolIndex ) {
        return false;
    }

    mStepPool = -1;

    mCurrentStep ++;

    if( mSteps.count() <= mCurrentStep )
        return false;

    return true;
}

bool Recipe::stepBack()
{
    if( mCurrentStep >= 0 ) {
        mCurrentStep --;
    } else {
        return false;
    }

    return true;
}

bool Recipe::setCurrentStep(int index)
{
    if( index < 0 || index >= count() ) {
        return false;
    }

    mCurrentStep = index;
    return true;
}

void Recipe::add(Recipe::Step step, int before)
{
	if( before < 0)
		mSteps.append(step);
	else
		mSteps.insert(before, step);
}

bool Recipe::removeAt(uint index)
{
    if( static_cast<uint>(mSteps.count()) <= index)
		return false;
    mSteps.removeAt( static_cast<int>(index) );
	return true;
}

Recipe::Step& Recipe::at(const uint index)
{
    Q_ASSERT(index < static_cast<uint>(mSteps.count()) );
    return mSteps[static_cast<int>(index)];
}

QStringList Recipe::files()
{
    QDir dir(RecipesSettingsPath);

	QStringList filter;
	filter.append("*.*");
	QFileInfoList list = dir.entryInfoList(filter, QDir::Files|QDir::NoDot|QDir::NoDotDot);
	QStringList result;
	foreach (QFileInfo fi, list)
		result.append(fi.baseName());

	return result;
}

uint Recipe::elapsed()
{
    if( mCurrentStep < 0) {
        return 0;
    }

    int seconds = 0;
    for( int i = 0; i <= mCurrentStep; i++ )
		seconds += mSteps[i].elapsed();
    return static_cast<uint>(seconds);
}

int Recipe::remaining()
{
    if( mCurrentStep < 0) {
        return duration();
    }

    int sec = 0;
    for( int i = mCurrentStep; i < mSteps.count() ; i++ )
        sec += mSteps[i].remaining();

    if( sec < 0) {
        sec = 0;
    }
    return static_cast<uint>(sec);
}


Recipe *Recipe::createObject(const QString &name)
{
    Recipe* manifactureObject = new Recipe();
    manifactureObject->load(name);
    if( !manifactureObject->isValid() )
    {
        delete manifactureObject;
        return nullptr;
    }

    return manifactureObject;
}

void Recipe::calcDuration()
{
	mDuration = 0;
	foreach (Step step, mSteps)
        mDuration += step.seconds();
}
