#ifndef MANAGER_H
#define MANAGER_H

#include "pool.h"
#include "Controller/Arduino/defines.h"

class Line;
class Package;
class Recipe;

class Manager
{
	enum struct Error
	{
		Ok = 0, // not an error
		NoneStep, // step is type None
		NoFreePool, // no free pool (jam)
		NextPoolFull, // Next pool is full (jam)
		NextPoolLocked, // Next pool is locked (jam)
	};

	Error mError = Error::Ok;

	Line* mLine = nullptr;
	bool mIsOn = false;

    // The schedule of a pool
    class Schedule {

    public:
        // Record of one drum with production (recipe)
        // and interval of downtime in that pool
        class Record {

        public:
            struct TimeInterval {
                QDateTime mStart, mEnd;
                TimeInterval(const QDateTime& start, qint64 secondsDuration) {
                    mStart = start;
                    mEnd = mStart.addSecs(secondsDuration);
                }
                bool isInside(const QDateTime& dt) const {
                    return dt > mStart && dt < mEnd;
                }

                // duration in seconds
                qint64 duration(){ return mStart.secsTo(mEnd); }
            };
        private:
            TimeInterval mInterval;
            Recipe* mRecipe = nullptr;
        public:
            Record(const QDateTime& start, qint64 durationSeconds, Recipe* r) :
                mInterval(start, durationSeconds)
            {
                Q_ASSERT(r);
                mRecipe = r;
            }

            // returns true if this record collides with other record
            bool isCollide(const TimeInterval& interval) const
            {
                return mInterval.isInside(interval.mStart) || mInterval.isInside(interval.mEnd) ||
                        interval.isInside(mInterval.mStart) || interval.isInside(mInterval.mEnd);
            }

            Recipe* recipe(){ return mRecipe; }
        };

    private:
        QList<Record> mRecords;

    public:
        bool isFreeIn(const Record::TimeInterval &interval);
        bool canAdd(const QDateTime& start, int secDuration, Recipe* r);
        bool update();
    };

    QVector<Schedule> mPoolsSchadules;
    int firstFreePool(Schedule::Record::TimeInterval interval, const Pool::Operation op, uint from, bool isForward);
public:
	Manager(Line* line);
	void on(bool is = true);
	void off(bool is = true);
	void update();
	bool addPackage(Recipe* recipe);
	bool setError(Error err, CraneIndex crane = CraneIndex::Invalid, int poolSrc = -1, int poolDst = -1);
	QString getErrorString();
	bool canPass(Recipe* recipe);
};

#endif // MANAGER_H
