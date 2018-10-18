#ifndef CRANE_H
#define CRANE_H

#include "etherport.h"
#include "defines.h"

class Laser;
class SensorProximity;
class Relay;
class TSwitch;

#define CRANE_RELAYS_COUNT 5

#define CRANE_OPERATION_HORIZ_TIMEOUT 2000
#define CRANE_OPERATION_VERT_TIMEOUT 20000

class Crane
{
private:
	class Dim
	{
        float mP = 0.0f, mPSim = 0.0f, mDP = 0.0f, mDPSlow = 0.0f;
        float mMin = 0.0f, mMax = 0.0f;
        float mDistSlow = 0.0f, mDistStop = 0.0f;


		int mDir = 0; // -1, 0, 1
        int mSwitchIndex = -1;
        uint16_t mSwitchSetupIndex = 0;
        bool mIsDestination = false;
		float mV = SIM_CRANE_V;
        uint8_t mCraneIndex = 0;

        uint16_t mSwitchesCount = 0;
        TSwitch** mSwitches = nullptr;

        Relay* mDriverDirMin = nullptr;
        Relay* mDriverDirPlus = nullptr;
        Relay* mDriverDirSlow = nullptr;
        Laser* mLaser = nullptr;
        EtherPort *mEther = nullptr;

        void updateDriver();
        bool mPositionKnown = false;
        bool mIsPaused = false;
        bool mIsHoriz;

        void notifyForDriverChange(Relay* r, bool isOn);

        bool updateLaser();
        bool updateSwitches();
        bool updateDestination();

	public:
        Dim(EtherPort* ether, uint8_t craneIndex, bool isHoriz, float p = 0.0f )
            : mP(p), mCraneIndex(craneIndex), mEther(ether), mIsHoriz(isHoriz) { }

        // setup inverted pin relays
        void setupDriver(uint8_t relayDirMin, uint8_t relayDirPlus, uint8_t relayDirSlow);

        // setup with t-switches
        void setupSwitches(uint16_t count);

        // setup individual t-switch
        void setupSwitch(uint8_t inputPin, bool normalOn, float value);

        //setup with a laser
        bool setupLaser(Device::Type type);

        // called when setup is ended
        void setupEnd();

        float get(){ return mP; }
        void set(float pos){ mP = pos;}

        bool isManual(){ return mIsDestination; }

        bool moveDst(float p, bool isSimulation);
        bool moveDir(int dir, bool isFast = false);

        void slowdown(bool is = true);
        bool isSlowdown();


		bool stop();
        void pause(bool is);
        bool isPaused(){ return mIsPaused; }

		inline bool isMoving(){ return (0 != mDir); }

		// returns true if destination is reached
        bool update(bool isSimulation, float simSpeed);
        void goFast(bool is = true);

        void simulate(float k);

		void setMin(float m){ mMin = m; }
		void setMax(float m){ mMax = m; }
        void setDistSlow(float d);
        void setDistStop(float d);
        int dir(){ return mDir; }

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

        void startSimulation(){ mPSim = mP; }
    };

    uint8_t mIndex;
    Dim mH, mV;

    EtherPort* mEther = nullptr;
    bool mIsManualFast = false;

public:

    Crane(EtherPort* ether, uint8_t index, float h, float v );

    void setupDrivers(uint8_t relayMinH, uint8_t relayPlusH,
               uint8_t relayMinV, uint8_t relayPlusV, uint8_t relaySlow)
    {
        mH.setupDriver(relayMinH, relayPlusH, relaySlow);
        mV.setupDriver(relayMinV, relayPlusV, relaySlow);
    }

    void setupEnd()
    {
        mH.setupEnd();
        mV.setupEnd();
    }

    uint8_t index(){ return mIndex; }

    float h() { return mH.get(); }
    float v() { return mV.get(); }
    Dim& H(){ return mH;}
    Dim& V(){ return mV;}

	// manual movement [-1, 0, 1]. Zero is stop
    void stop();
    void pause(bool is);

	bool isMoving(){ return mH.isMoving() && mV.isMoving(); }

    void update(bool isSimulation, float simSpeed = 0.0f);

    float measureH();

    void startSimulation();
    void setManualFast(bool is){ mIsManualFast = is; }
};

#endif // CRANE_H
