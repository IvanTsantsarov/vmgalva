#ifndef CRANE_H
#define CRANE_H

#include "etherport.h"
#include "defines.h"

class Laser;
class SensorProximity;
class Relay;
class TSwitch;
class Controller;
class EtherPort;

#define CRANE_RELAYS_COUNT 5

#define CRANE_OPERATION_HORIZ_TIMEOUT 2000
#define CRANE_OPERATION_VERT_TIMEOUT 20000

class Crane
{
private:
	class Dim
	{
        float mP = 0.0f;
        float mPPrev = 0.0f;
        float mDP = 0.0f;
        float mDPReal = 0.0f;
        float mDPSlow = 0.0f;
        float mMin = 0.0f, mMax = 0.0f;
        float mDistSlow = 0.0f, mDistStop = 0.0f;
        float mAdaptDist = 0.0f, mAdaptError = 0.0f, mAdaptStep = 0.0f;
        bool mIsAdapt = false;  // to adapt or not to adapt to specified position
        bool mIsAdaptCurrent = false; // currently in process of adaptation
        bool mIsCalm = false; // not moving
        bool mIsWaitingForLaser = false;
        float mSpeed = 1.0f; // in mm/second

        // Simulation parameters
        float mSimP = 0.0f; // position
        float mSimV = 0.0f; // velocity
        float mSimA = 0.0f; // acceleration
        float mSimF = 0.0f; // friction


		int mDir = 0; // -1, 0, 1
        int mDirPrev = 0; // -1, 0, 1
        uint16_t mSwitchSetupIndex = 0;
        bool mIsDestination = false;
		float mV = SIM_CRANE_V;

        uint16_t mSwitchesCount = 0;
        TSwitch** mSwitches = nullptr;

        Crane* mCrane = nullptr;
        Relay* mDriverDirMin = nullptr;
        Relay* mDriverDirPlus = nullptr;
        Relay* mDriverDirSlow = nullptr;
        Laser* mLaser = nullptr;

        void updateDriver();
        void stopDriver();
        bool mPositionKnown = false;
        bool mIsPaused = false;
        bool mIsWaiting = false;
        bool mIsHoriz;

        void driverChange(Relay* r, bool isOn);

        bool updateLaser();
        bool updateSwitches(bool isRead);
        bool updateDestination();
        bool updateAdapt();

        void dbg(String msg0, String msg1 = String() );
        void dbg(String msg0, int i );
        void dbg(String msg0, float f );
        String dbgStr();

	public:
        Dim(Crane* crane, bool isHoriz, float p = 0.0f);

        // setup inverted pin relays
        void setupDriver(uint8_t relayDirMin, uint8_t relayDirPlus, uint8_t relayDirSlow);

        // setup with t-switches
        void setupSwitches(uint16_t count);

        // setup individual t-switch
        void setupSwitch(uint8_t inputPin, bool normalOn, float value);

        //setup with a laser
        bool setupLaser(Device::Type type, SerialType serialType, SerialBaudrate serialBaudrate,
                        uint8_t serialIndex, uint8_t rx, uint8_t tx);

        // called when setup is ended
        bool setupEnd();

        inline float get(){ return mP; }
        void set(float p, bool fromSwitch);

        bool hasDestination(){ return mIsDestination; }

        bool moveDst(float p);
        bool moveDir(int dir, bool isFast = false);

        void slowdown(bool is = true);
        bool isSlowdown();


		bool stop();
        bool stopNow();

        void pause(bool is);
        bool isPaused(){ return mIsPaused; }

        void wait(bool is);
        bool isWaiting(){ return mIsWaiting; }

		inline bool isMoving(){ return (0 != mDir); }

		// returns true if destination is reached
        bool update(float simSpeed, float frameSeconds);
        void goFast(bool is = true);

        void simulate(float simStep);

		void setMin(float m){ mMin = m; }
		void setMax(float m){ mMax = m; }
        void setDistSlow(float d);
        void setDistStop(float d);
        void setAdaptive(bool is, uint16_t dist, uint8_t err, uint8_t step);
        void setSpeed(uint16_t mmSec){ mSpeed = static_cast<float>(mmSec); }
        void setSimA(float simA);
        void setSimF(float simF);

        int dir(){ return mDir; }
        inline float destination(){ return mDP; }

        float getMax(){ return mMax; }
        float getMin(){ return mMin; }


        Laser* laser(){ return mLaser; }
        float measure();

        uint16_t switchesCount(){ return mSwitchesCount; }
        int16_t relay(int8_t r);
        TSwitch* sw(uint16_t index);
        TSwitch* swFirst();
        TSwitch* swLast();

        String printParams(int spaces = 0);

        void startSimulation();

        bool isAdaptive(){ return mIsAdapt; }
        float adaptDist(){ return mAdaptDist; }
        float adaptError(){ return mAdaptError; }
        float adaptStep(){ return mAdaptStep; }
        void setSoftwareSerial(bool is, uint8_t rx, uint8_t tx);
    };


    Controller* mPlc = nullptr;
    bool mIsSimulation = false;
    uint8_t mIndex;
    Dim mH, mV;
    float mWidth = 0.0f;

public:

    Crane(Controller* plc, uint8_t index, float h, float v );

    void setWidth(float w){ mWidth = w;}
    inline float width(){ return mWidth; }

    void setupDrivers(uint8_t relayMinH, uint8_t relayPlusH,
               uint8_t relayMinV, uint8_t relayPlusV, uint8_t relaySlow)
    {
        mH.setupDriver(relayMinH, relayPlusH, relaySlow);
        mV.setupDriver(relayMinV, relayPlusV, relaySlow);
    }

    bool setupEnd();

    inline uint8_t index(){ return mIndex; }

    inline float h() { return mH.get(); }
    inline float v() { return mV.get(); }
    inline Dim& H(){ return mH;}
    inline Dim& V(){ return mV;}

	// manual movement [-1, 0, 1]. Zero is stop
    void stop();
    void stopNow();

    void pause(bool is);

    void wait(bool is) { mH.wait(is); }
    bool isWaiting(){ return mH.isWaiting(); }
	bool isMoving(){ return mH.isMoving() && mV.isMoving(); }

    void enableSimulation(bool is);
    inline bool isSimulation(){ return mIsSimulation; }

    void update(float simSpeed, float frameSeconds);

    float measureH();

    float left() { return mH.get(); }
    float right() { return mH.get() + mWidth; }

    void emergencyStop();
    EtherPort* eth();

    bool checkCollision(Crane* other, float minDistance, float minDistanceOk);
};

#endif // CRANE_H


