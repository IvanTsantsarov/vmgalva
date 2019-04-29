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
	private:
		Pool::Operation mOperation;

        // Pool index when value <= 0, else
        // -3: invalid, -2: previous free pool, -1: next free pool
        int mPool = -3;
        uint mSeconds; // downtime
		uint mElapsed; // seconds elapsed, if mElapsed > mSeconds then next step should occure
	public:
        Step( Pool::Operation op = Pool::Operation::None, int pool = -3, uint seconds = 0)
		{
			mOperation = op;
			mPool = pool;
			mSeconds = seconds;
		}

        bool isValid(){ return -3 < mPool; }
		void save(QSettings& s, uint index);
        void save(QByteArray& ba);
		static Step load(QSettings& s, uint index);
        void load(QByteArray& ba, int& pos);

		Pool::Operation operation(){ return mOperation; }
        bool isExact(){ return 0 <= mPool; }
        bool isPrev(){ return -2 == mPool ; }
        bool isNext(){ return -1 == mPool ; }

        uchar pool();
        int poolRaw(){ return mPool; }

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
