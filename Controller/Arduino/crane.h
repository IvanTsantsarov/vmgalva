#ifndef CRANE_H
#define CRANE_H

#include "etherport.h"
#include "defines.h"

class Laser;
class SensorProximity;
class Relay;
class TSwitch;

#define CRANE_RELAYS_COUNT 5
#define CRANE_TSWITCHES_COUNT 3

#define CRANE_OPERATION_HORIZ_TIMEOUT 2000
#define CRANE_OPERATION_VERT_TIMEOUT 20000

class Crane
{
public:
    enum struct TSwPos
    {
        None = -1,
        Min = 0,
        Mid,
        Max
    };
private:
	class Dim
	{
        float mP = 0.0f, mDP = 0.0f, mMax = 0.0f, mMid = 0.0f, mMin = 0.0f;
		int mDir = 0; // -1, 0, 1
        TSwPos mTSw = TSwPos::None;
		bool mIsManual = false;
		float mV = SIM_CRANE_V;

        TSwitch* mTSwitches[CRANE_TSWITCHES_COUNT] = {nullptr};

        Relay* mRelayDirMin = nullptr;
        Relay* mRelayDirPlus = nullptr;
        Relay* mRelayDirSlow = nullptr;

        void decideRelays();

	public:
        Dim( float p = 0.0f ) : mP(p) {}

        void setup(uint8_t pinDirMin, uint8_t pinDirPlus, uint8_t pinDirSlow);
        void setupTSw(uint8_t pinTSwMin, uint8_t pinTSwMid, uint8_t pinTSwMax);

        float get(){ return mP; }
        void set(float pos){ mP = pos;}

		bool isManual(){ return mIsManual; }

        bool move(float p);

        bool move(int dir);

        bool move(TSwPos tsw);

        void slowdown();

		bool stop();

		inline bool isMoving(){ return (0 != mDir); }

		// returns true if destination is reached
        bool update();
        void goFast(bool is = true);

        void simulate(float k);

		void setMin(float m){ mMin = m; }
        void setMid(float m){ mMid = m; }
		void setMax(float m){ mMax = m; }
        int dir(){ return mDir; }
    };

    uint8_t mIndex;
	Dim mH, mV;

    Laser* mLaserV = nullptr;
    Laser* mLaserH = nullptr;

    EtherPort* mEther = nullptr;

    enum struct Operation
    {
        None = 0,
        GotoH,
        GotoV,
        GotoVSW, // goto vertical switch
        MoveH,
        MoveV
    };

    Operation mOper = Operation::None;
    bool mOperStarted = false;
    unsigned long mOperTimeout = 0;
    int mOperDir = 0;
    float mOperDst = 0.0f;



public:

    Crane(EtherPort* ether, uint8_t index, float h, float v );

    void setup(uint8_t pinLeft, uint8_t pinRight,
               uint8_t pinUp, uint8_t pinDown, uint8_t pinSlow);


	void setMinH(float h){ mH.setMin(h); }
	void setMaxH(float h){ mH.setMax(h); }
	void setMinV(float v){ mV.setMin(v); }
	void setMaxV(float v){ mV.setMax(v); }
    void setMidV(float v){ mV.setMid(v); }

    void setupTSw(uint8_t inputUp, uint8_t inputMid, uint8_t inputDown);


    uint8_t index(){ return mIndex; }
    float h() { return mH.get(); }
    float v() { return mV.get(); }

	// manual movement [-1, 0, 1]. Zero is stop
    void moveH(int dir);
    void moveV(int dir);

    void gotoH(float h);
    void gotoV(float v);
    void gotoVSwitch(TSwPos sp);
    void stop();

	bool isMovingH(){ return mH.isMoving(); }
	bool isMovingV(){ return mV.isMoving(); }

	bool isMoving(){ return mH.isMoving() && mV.isMoving(); }

    void update(bool isSimulation, float simSpeed = 0.0f);

    Laser* laserV(){ return mLaserV; }
    Laser* laserH(){ return mLaserH; }

    float measureH();
};

#endif // CRANE_H
