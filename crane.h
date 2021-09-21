#ifndef Crane_H
#define Crane_H

#include <QRectF>
#include <QPointF>
#include <QColor>
#include "controlelement.h"
#include "task.h"
#include "packageholder.h"
#include "Controller/Arduino/device.h"
#include "Controller/Arduino/defines.h"
#include "Controller/Arduino/commands.h"
#include "Controller/Arduino/scom.h"

class Pool;
class Package;
class Ethernet;
class Package;
class SceneMarker;
class Svg;
class QGraphicsScene;
class Arrow;
class Label;
class EthernetPort;
class Line;
class DirAnim;
class QSettings;
class QGraphicsLineItem;
class QGraphicsEllipseItem;
class QGraphicsSimpleTextItem;
class QGraphicsTextItem;

class Crane : public ControlElement,  public PackageHolder
{
public:


    struct Params
	{
		// area of operation of the crane
		QRectF mArea;

		// vertical distance of the crane when loaded, emty and when it's dropping package
        float mLoadV = 0.0f, mSqueezV = 0.0f, mEmptyV = 0.0f, mDropV = 0.0f;

		// horisontal approach of the crane's tool (hook) when picking or droping the package
		float mApprH = 0.0f;
        float mWidth = 0.0f;

		uchar mPoolMin = 0, mPoolMax = 0;

        struct SwitchParams
        {
            float mPos = -1.0f;
            uint8_t mPin = 255;
            bool mIsNormalOn = false;
        };


        struct Dimension
        {
            // Smooth = true: lasers
            // Smooth = false: t-switches
            bool mIsSmoothMeasure = false; //
            QList<SwitchParams*> mSwitches;
            bool mIsAdaptive = false;
            uint mAdaptiveDist = 0;
            uint mAdaptiveError = 0;
            uint mAdaptiveStep = 0;
            uint mDistSlow = 0;
            uint mDistStop = 0;

            SerialType mSerialType;
            uint8_t mSerialIndex = 0;
            SerialBaudrate mSerialBaudrate = SerialBaudrate::_9600;
            uint8_t mSerialRX = 0, mSerialTX = 0;

            struct Laser {
                bool mIsPrimary = true;
                bool mIsOposite = false;
                float mDistP = 0.0f; // primary laser distance to common pool (from pool distance)
                float mDistS = 0.0f; // secondary laser distance to common pool (measured while calibrating second laser)
                float mCorrection = 0.0f; // distance correction (by hand)
            };
            Laser mLaser;

            float mSlowV = 0.0f; // used for real calculation mm/second
            float mFastV = 0.0f; // used for real calculation mm/second

            // simulation parameters
            float mSimA = 0.0f;
            float mSimF = 0.0f;
            float mSimV = 0.0f; // mm/second

            void clearSwitches()
            {
                foreach( SwitchParams* swp, mSwitches)
                    delete swp;

                mSwitches.clear();
            }
            void removeSwitch(uint index)
            {
                Q_ASSERT(index < uint(mSwitches.count()) );
                delete mSwitches[index];
                mSwitches.removeAt(index);
            }

            Device::Type mDevice = Device::Type::None;

            void send(EthernetPort* eth, uint8_t index, Cmd cmdCraneLaser, Cmd cmdSwitchesCount, Cmd cmdSwitch,
                       Cmd cmdDistSlow, Cmd cmdDistStop, Cmd cmdAdaptive, Cmd cmdSpeed, Cmd cmdSimA, Cmd cmdSimF );

            void save(QSettings* s, const QString& section );
            void load(QSettings* s, const QString& section );

            float calculateTime(float pos1, float pos2);
        };

        QRectF areaStart();

        Dimension mHoriz, mVert;
        uint8_t mPinDriverMinusH, mPinDriverPlusH, mPinDriverMinusV, mPinDriverPlusV, mPinDriverSlow;
	};

    struct PathNode
    {
        float pos;
        bool isH; // is horizontal or vertical
        uint msec = 0; // delay after arriving
        uint when = 0; // when to lieve this position
        Pool* pool = nullptr; // pool pointer must be specified if package must be picked/dropped
        bool isPick = false; // pick or drop from specified pool
        bool isInterruptable = false; // crane can be interupted during this movement, and the path can be changed here
        bool isEscape = false; // crane is escaping from horisontal collision witj other crane
        QGraphicsLineItem* line = nullptr; // pointer to visual line
        TASK_ID taskId = TASK_ID_NONE;
    };

    typedef std::list<PathNode> Path;

private:
	Params mParams;

    Path mPath;
    Path::iterator mPathIt;

	QPointF mMarkerPos;

	Label* mVisualStatus = nullptr;
    QGraphicsEllipseItem* mVisualProgress = nullptr;
    Label* mVisualProgressTxt = nullptr;

    Svg* mEscape = nullptr;
    Svg* mWaitTask = nullptr;

	Arrow* mVisualArrowH = nullptr;
	Arrow* mVisualArrowV = nullptr;

    DirAnim* mDirAnimH = nullptr;
    DirAnim* mDirAnimV = nullptr;
    void updateDirAnimPos();

    Line* mLine = nullptr;

	// crane's tool position
	QPointF mPosition;

	Svg *mCrane = nullptr, *mCraneHook = nullptr;
    Svg *mWaitLeft = nullptr, *mWaitRight = nullptr;

    void updateVisuals();
    bool nextNode();
	bool mIsPathFinished = true;


	QGraphicsScene* mScene = nullptr;

	QPointF mLastGotoPt;


	// Tasks
    typedef std::list<Task> TaskList;
    TaskList mTasks;
    TaskList::iterator mTasksIt;
	Task mTaskLast;

    bool taskNew(bool isWait, Task::Type t, Pool* p, uint msec1 = 0, uint msec2 = 0);

    bool mAreaStartBlink = true;
    uint mAreaStartBlinkTime = 0;
    uint mAreaStartBlinkDuration = 0;
    QGraphicsRectItem* mAreaStart = nullptr;
    QGraphicsSimpleTextItem* mAreaStartText = nullptr;
	QGraphicsSimpleTextItem* mNameText = nullptr;

	QGraphicsRectItem* mArea = nullptr;

	QString mName;
	QColor mColor;

	Task mCurrentTask;

    QString formatDistance(float dist);

    void decidePickDrop(bool isStartingNode);

    bool mShowInMM = false;

    bool mIsCollisionLeft = false; // with crane with smaller coordinates (index() - 1)
    bool mIsCollisionRight = false; // with crane with bigger coordinates (index() + 1)
    Crane* mCraneEscape = nullptr;
    uint64_t mCraneEscapeTaskId = 0;

    void updateEscape();
    void clearEscape();

public:

    Crane(const QString& name, QColor color, uchar index, QPointF pos, QGraphicsScene* scene, Line* line);
    ~Crane();
	QString name(){ return mName; }
	Params params(){ return mParams; }
	Task currentTask(){ return mCurrentTask; }
    Task lastTask(){ return mTaskLast;}
	void updateAreaStart();
    void showAreaStart(bool is, bool isBlinking = false);
	bool checkAreaStart();

    Crane* craneCollisionLeft();
    Crane* craneCollisionRight();

    void setParams(const Crane::Params& p);
	void showArea(bool isShow = true);
    void sendParams();

	// attach package of production to crane's hook
	bool attach(Package* p);
	bool detach();
	Package* package(){ return mPackage; }

	// returns current position of the crane's tool
	QPointF pos() { return mPosition;}
	QPointF posHook();
	QRectF rect();

    inline float width(){ return mParams.mWidth;}
    float len(); // crane length


	// update visual position of the crane
	// comming from the controller
	void setVisualX(float x);
	void setVisualY(float y);

	// Path functions
	void pathClear();
    void pathGotoH(TASK_ID task_id, float p, bool isInterruptable = false, uint msec = 0); // add to path a horizontal node, msec is delay on this node
    void pathEscapeH(float p); // escape on horizontal dimention
    void pathGotoV(TASK_ID task_id, float p, Pool* pool = nullptr, bool isPick = false, uint msec = 0); // add to path a vertical node, msec is delay on this node


    inline bool isPath(){ return mPath.size() > 0; }
    inline bool isPathEnd(){ return mPath.end() == mPathIt; }
    inline bool isPathOk(){ return isPath() && !isPathEnd(); }
    bool onPathNode(bool isH, uint msec);
    void pathUpdate(ulong msec);
    bool updateWaitingTask(bool& waitingFinished);


    TASK_ID pathCurrentNodeTaskId();

	void setVisualStatus(const QString& text = QString());

    void setVisualProgress(float pr, const QString& txt); // 0..1

	bool tasksAvailable();
    bool tasksCount();
	QVector<Task> tasksAll();

	// Tasks
	Task::Status taskNext();
    void taskCancelCurrent(bool isWarning = true);
    void taskCancelAll();

    bool taskPick(bool isWait,Pool* p, uint msec);
    bool taskDrop(bool isWait,Pool* p);
    bool taskDropick(bool isWait, Pool* p, uint msecDry, uint msecDown){ return taskNew(isWait, Task::Type::Dropick, p, msecDry, msecDown); }
    bool taskDropret(bool isWait, Pool* p){ return taskNew(isWait, Task::Type::Dropret, p); }
    bool taskGoto(Pool* p, uint msecDry = 0){ return taskNew(false, Task::Type::Goto, p, msecDry); }

    bool isFullAtLastTask();

    bool isReachable(Pool* p);
    bool isOutOfArea(Pool* p);
    bool isBusy() { return isPath() && !isWaiting();  }
    bool isEscaping() { return nullptr != mCraneEscape; } //return mPath.size() ? mPathIt->isEscape : false;
    bool isWaiting();
    bool isInteruptable() { return mPath.size() ? mPathIt->isInterruptable : true; }

    void showDirAnim(bool isHoriz, int dir);
    void blinkAreaStart(uint msec = 0);

    void showInMM(bool is = true);

    void goFast(bool is = true);
    void setFast(bool is = true);
    void stop();
    void stopNow();


    bool isFullAfterAllTasks();

    float calculateTimeH(float pos1, float pos2);
    float calculateTimeV(float pos1, float pos2);

    float calculateTime(const Path& path);

    inline uint8_t craneIndex(){ return static_cast<uint8_t>(index()); }

    void save(QByteArray &ba);
    Recipe *load(QByteArray& ba, int& pos);

    void gotoInitial(Pool* nearbyPool);

    void copyFrom(Crane* c);

    bool canReachPool(const int poolIndex){ return poolIndex >= mParams.mPoolMin && poolIndex <= mParams.mPoolMax; }

    void onCollisionRight(bool is);
    void onCollisionLeft(bool is);

    bool hasCollision(){
        return mIsCollisionLeft || mIsCollisionRight;
    }

    float calculateSaveDistance(Crane* fromCrane, float craneMinDist);
    bool escapeFrom(Crane *c, float minDistOk);
    inline Crane * escapeCrane(){ return mCraneEscape; }

    void retranslate() { }

    void onConnected();

    void saveSettings(QSettings& s);
    void loadSettings(QSettings& s);
};

#endif // Crane_H
