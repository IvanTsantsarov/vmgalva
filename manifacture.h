#ifndef MANIFACTURE_H
#define MANIFACTURE_H

#include <QVector>
#include <QTime>
#include "pool.h"
#include "settings.h"

class Manifacture
{
public:
	class Step
	{
	public:
		enum struct Type
		{
			None = 0,	// non valid step
			Exact,		// exact pool index
			NextFree,	// next free pool in the line from specified type
			PrevFree    // previous free pool in the line from specified type
		};
	private:

		Type mType;
		Pool::Operation mOperation;
		uchar mPool; // in the pool index
		uint mSeconds; // downtime
		uint mElapsed; // seconds elapsed, if mElapsed > mSeconds then next step should occure
	public:
		Step( Type type = Type::None, Pool::Operation op = Pool::Operation::None, uchar pool = 0, uint seconds = 0)
		{
			mType = type;
			mOperation = op;
			mPool = pool;
			mSeconds = seconds;
		}

		void save(QSettings& s, uint index);
        void save(QByteArray& ba);
		static Step load(QSettings& s, uint index);
        void load(QByteArray& ba, int& pos);

		bool isValid(){ return mType != Type::None; }

		Type type(){ return mType; }
		Pool::Operation operation(){ return mOperation; }
		uchar pool(){ return mPool; }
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
	Manifacture();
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

    static Manifacture* createObject(const QString& name);
};

#endif // MANIFACTURE_H
