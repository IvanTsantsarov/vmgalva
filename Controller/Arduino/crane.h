#ifndef CRANE_H
#define CRANE_H

#include "etherport.h"
#include "defines.h"

class LaserH;
class LaserV;

class Crane
{
	class Dim
	{
		float mP = 0.0f, mDP = 0.0f, mMax = 0.0f, mMin = 0.0f;
		int mDir = 0; // -1, 0, 1
		bool mIsManual = false;
		float mV = SIM_CRANE_V;

	public:
		Dim(float p = 0.0f){ mP = p; }
        float get(){ return mP; }
        void set(float pos){ mP = pos;}

		bool isManual(){ return mIsManual; }

        void move(float p);

        void move(int dir);

		bool stop();

		inline bool isMoving(){ return (0 != mDir); }

		// returns true if destination is reached
        bool update();

        void simulate(float k);

		void setMin(float m){ mMin = m; }
		void setMax(float m){ mMax = m; }
    };

    uint8_t mIndex;
	Dim mH, mV;

	LaserV* mLaserV = nullptr;
	LaserH* mLaserH = nullptr;

    EtherPort* mEther = nullptr;


public:

    Crane(EtherPort* ether, uint8_t index, float h, float v);

	void setup();

	void setMinH(float h){ mH.setMin(h); }
	void setMaxH(float h){ mH.setMax(h); }
	void setMinV(float v){ mV.setMin(v); }
	void setMaxV(float v){ mV.setMax(v); }

    uint8_t index(){ return mIndex; }
    float h() { return mH.get(); }
    float v() { return mV.get(); }

	// manual movement [-1, 0, 1]. Zero is stop
	void moveH(int dir){ mH.move(dir); }
	void moveV(int dir){ mV.move(dir); }

	void gotoH(float h)	{ mH.move(h); }
	void gotoV(float v)	{ mV.move(v); }
	void stop(EtherPort* ether);

	bool isMovingH(){ return mH.isMoving(); }
	bool isMovingV(){ return mV.isMoving(); }

	bool isMoving(){ return mH.isMoving() && mV.isMoving(); }

    void update(bool isSimulation, float simSpeed = 0.0f);

    LaserV* laserV(){ return mLaserV; }
	LaserH* laserH(){ return mLaserH; }
};

#endif // CRANE_H
