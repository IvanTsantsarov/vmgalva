#ifndef RECIPE_H
#define RECIPE_H

#include <QVector>
#include <QTime>
#include "pool.h"
#include "settings.h"

class Recipe
{
public:
	class Step
	{
	public:
        enum struct Type {
            Invalid = -1,
            Prev = 0,
            Exact,
            Next,
        };

	private:
		Pool::Operation mOperation;
        uchar mPoolIndex = 0;
        Type mType = Type::Invalid;
        uint mSeconds; // downtime
		uint mElapsed; // seconds elapsed, if mElapsed > mSeconds then next step should occure
	public:
        Step( Step::Type type = Step::Type::Next, Pool::Operation op = Pool::Operation::Loading, uint poolIndex = 0, uint seconds = 0)
		{
            mType = type;
			mOperation = op;
            mPoolIndex = poolIndex;
			mSeconds = seconds;
		}

        bool isValid(){ return -3 < mPoolIndex; }
		void save(QSettings& s, uint index);
        void save(QByteArray& ba);
		static Step load(QSettings& s, uint index);
        void load(QByteArray& ba, int& pos);

		Pool::Operation operation(){ return mOperation; }
        bool isExact(){ return Type::Exact == mType; }
        bool isPrev(){ return Type::Prev == mType; }
        bool isNext(){ return Type::Next == mType; }

        uchar poolIndex() { return mPoolIndex; }
        Type type() { return mType; }

		uint seconds(){ return mSeconds; }
		uint remaining();
		QTime toTime();
		bool setElapsed(uint seconds);
		uint elapsed(){ return mElapsed; }
	};


private:
	QVector<Step> mSteps;
	int mCurrentStep = -1;
	QString mName;

	void calcDuration();
	uint mDuration = 0;
public:
	Recipe();
	bool load(const QString& name);
    void load(QByteArray& ba, int &pos);
	bool save();
    void save(QByteArray &ba);
	void create(const QString& name){ mSteps.clear(); mName = name; }
    void clear(){ mSteps.clear(); }
    void clearName(){ mName.clear(); }

	QString name(){ return mName; }
	bool isValid(){ return !mName.isEmpty() && mSteps.count() > 0; }

    Step* current();
    Step next();
    bool makeStep();

    void add(Step step, int before = -1);
	uint count() { return mSteps.count(); }
	bool removeAt(uint index);

	Step& at(const uint index);
	Step& operator[](const uint index){ return at(index); }
	Step& last(){ return mSteps.last(); }

	static QStringList files();

	// all in seconds
	uint duration(){ return mDuration; }
	uint elapsed();
	uint remaining(){ return duration() - elapsed(); }

	bool isFinished() { return mCurrentStep >= (mSteps.count() - 1);	}

    static Recipe* createObject(const QString& name);
};

#endif // MANIFACTURE_H
