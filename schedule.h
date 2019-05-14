#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <QList>
#include <QDateTime>

template< class T>
class Schedule {
public:
    // Record of one drum with production (recipe)
    // and interval of downtime in that pool
    class Record {
        QDateTime mStart, mEnd;
        T* mT = nullptr;
    public:
        Record() { }
        Record(const QDateTime& start, qint64 durationSeconds, T* t)
        {
            Q_ASSERT(t);
            mT = t;
            mStart = start;
            mEnd = mStart.addSecs(durationSeconds);
        }
        inline bool isValid(){ return nullptr != mT; }

        inline QDateTime start(){ return mStart; }
        inline QDateTime end(){ return mStart; }
        // duration in seconds
        qint64 duration(){ return mStart.secsTo(mEnd); }
        inline T* data(){ return mT; }

        bool isInside(const QDateTime& dt) const {
            return dt > mStart && dt < mEnd;
        }

        // returns true if this record collides with other record
        bool isCollide(const Record& r) const
        {
            return isInside(r.mStart) || isInside(r.mEnd) ||
                    r.isInside(mStart) || r.isInside(mEnd);
        }

        bool isBefore(const Record& r) const { return r.mEnd < mStart; }
        bool isAfter(const Record& r) const { return r.mStart > mEnd; }
    };

    typedef QList<Record> RecordList;
private:

    RecordList mRecords;

public:
    void clear(){ mRecords.clear(); }

    // Add record if pool is free in that interval
    bool addRecord(const Record &r)
    {
        // test for collision
        foreach(const Record& ir, mRecords) {
            if( r.isCollide(r) )
                return false;
        }

        // test for insert before
        for( typename RecordList::iterator it = mRecords.begin(); it != mRecords.end(); it ++ ) {
            if( it->isBefore(r) ) {
                mRecords.insert(it, r);
                return true;
            }
        }

        // append
        mRecords.append(r);
        return true;
    }

    Record* record(const QDateTime& dt)
    {
        // test for collision
        foreach(const Record& ir, mRecords) {
            if( ir.isInside(dt) )
                return false;
        }
    }
};


#endif // SCHEDULE_H
