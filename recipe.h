#ifndef RECIPE_H
#define RECIPE_H

#include <QVector>
#include <QTime>
#include "pool.h"
#include "settings.h"

class Line;

#define DEFAULT_DRY_SECONDS 5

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
        int mIndex = -2;
		Pool::Operation mOperation;
        uchar mPoolIndex = 0;
        Type mType = Type::Invalid;
        int mSeconds = 0; // downtime
        int mSecondsMax = 0; // maximum downtime
        int mElapsed = 0; // seconds elapsed, if mElapsed > mSeconds then next step should occure
        bool mIsDip = false;
        bool mIsPossible = true;

	public:
        Step( int _index = -1, Step::Type _type = Step::Type::Next, Pool::Operation _op = Pool::Operation::Loading, int poolIndex = 0, int _seconds = 0, bool _isDip = false, int _secondsMax = 0)
		{
            mIndex = _index;
            mType = _type;
            mOperation = _op;
            mPoolIndex = static_cast<uchar>(poolIndex);
            mSeconds = _seconds;
            mSecondsMax = _secondsMax;
            mIsDip = _isDip;
		}

        bool isValid(){ return 0 <= mIndex; }
		void save(QSettings& s, uint index);
        void save(QByteArray& ba);
		static Step load(QSettings& s, uint index);
        void load(QByteArray& ba, int& pos);

        Pool::Operation operation(Line *line) const;
        inline bool isExact() const { return Type::Exact == mType; }
        inline bool isPrev() const { return Type::Prev == mType; }
        inline bool isNext() const { return Type::Next == mType; }
        inline bool isDip() const { return mIsDip; }

        uchar poolIndex() const { return mPoolIndex; }
        Type type() const  { return mType; }

        int seconds()const { return mSeconds; }
        int secondsMax()const { return mSecondsMax; }
        inline bool hasMax(){ return mSecondsMax > mSeconds; }
		uint remaining();
        uint overtime();
        void skip(){ mSeconds = 1; } // NOT ZERO!!! Otherwise the Clock will ignore it
        inline bool finished(){ return !remaining(); }
        QTime toTime(bool isMaxDuration = false);

		bool setElapsed(uint seconds);
        int elapsed() const { return mElapsed; }
        int index(){ return mIndex; }
        void setPoolIndex(uchar poolIdx){ mPoolIndex = poolIdx; }
        void setPossible(bool is){ mIsPossible = is;}
        inline bool possible() const { return mIsPossible;}

        QString info();

	};

private:
	QVector<Step> mSteps;
    int mCurrentStep = -2;
    QString mName;
    uint mDrySeconds = DEFAULT_DRY_SECONDS;

	void calcDuration();
	uint mDuration = 0;
    int mStepPool = -1;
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
    Step *next(int ahead = 0);
    bool update(uint poolIndex);
    void commitStep(uint poolIndex){ mStepPool = static_cast<int>(poolIndex); }
    inline bool isCommitedStep(){ return mStepPool >= 0; }
    bool stepBack();
    bool setCurrentStep(uint index);

    void add(Step step, int before = -1);
    inline uint count() { return mSteps.count(); }
	bool removeAt(uint index);

	Step& at(const uint index);
	Step& operator[](const uint index){ return at(index); }
	Step& last(){ return mSteps.last(); }

	static QStringList files();

	// all in seconds
	uint duration(){ return mDuration; }
	uint elapsed();
    int remaining();

	bool isFinished() { return mCurrentStep >= (mSteps.count() - 1);	}

    static Recipe* createObject(const QString& name);
    void setNextStepPoolIndex(uchar poolIndex);
    uint drySeconds(){ return mDrySeconds; }
    void setDrySeconds(uint secs){ mDrySeconds = secs; }

    Step impossibleStep();
    void clearImpossibles();
};



#endif // MANIFACTURE_H
