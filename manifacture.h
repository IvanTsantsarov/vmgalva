#ifndef MANIFACTURE_H
#define MANIFACTURE_H

#include <QVector>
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
			None = 0,
			Exact,
			NextFree,
			PrevFree
		};
	private:

		Type mType;
		Pool::Operation mOperation;
		uchar mPool;
		uint mSeconds;
	public:
		Step( Type type = Type::None, Pool::Operation op = Pool::Operation::None, uchar pool = 0, uint seconds = 0)
		{
			mType = type;
			mOperation = op;
			mPool = pool;
			mSeconds = seconds;
		}

		void save(QSettings& s, uint index);
		static Step load(QSettings& s, uint index);

		bool isValid(){ return mType != Type::None; }
		uint seconds(){ return mSeconds; }
		Type type(){ return mType; }
		uchar pool(){ return mPool; }
		Pool::Operation operation(){ return mOperation; }
	};

private:
	QVector<Step> mSteps;
	int mCurrentStep = -1;
	QString mName;
public:
	Manifacture();
	bool load(const QString& name);
	bool save();
	void create(const QString& name){ mSteps.clear(); mName = name; }

	QString name(){ return mName; }
	bool isValid(){ return !mName.isEmpty() && mSteps.count() > 0; }

	Step current();
	bool makeStep();
	void add(Step step)	{ mSteps.append(step); }
	uint count() { return mSteps.count(); }
	bool removeLast();


	static QStringList files();
};

#endif // MANIFACTURE_H
