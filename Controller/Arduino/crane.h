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
		float p(){ return mP; }

		bool isManual(){ return mIsManual; }

		void move(float p)
		{
			mDP = p;
			mDir =  p > mP ? 1 : -1;
			mIsManual = false;
		}

		void move(int dir)
		{
			mDir = 0;
			if( dir )
				mDir = dir > 0 ? 1 : -1;
			mIsManual = true;
		}

		bool stop();

		inline bool isMoving(){ return (0 != mDir); }

		// returns true if destination is reached
		bool update()
		{
			if( mIsManual )
				return false;

			if( mDir > 0)
			{
				if( mP >= mDP )
				{
					stop();
					return true;
				}
			}
			else
			if( mDir < 0)
			{
				if( mP <= mDP )
				{
					stop();
					return true;
				}
			}

			return false;
		}

		void simulate(float k)
		{
			if( !mDir )
				return;

			if( mDir > 0)
			{
				if( mP < mMax )
					mP += mV * k;
			}else
			{
				if( mP > mMin )
					mP -= mV * k;
			}
		}

		void setMin(float m){ mMin = m; }
		void setMax(float m){ mMax = m; }
	};

	char mIndex = -1;
	Dim mH, mV;

	LaserV* mLaserV = nullptr;
	LaserH* mLaserH = nullptr;

public:

	Crane(char index, float h, float v);

	void setup();

	void setMinH(float h){ mH.setMin(h); }
	void setMaxH(float h){ mH.setMax(h); }
	void setMinV(float v){ mV.setMin(v); }
	void setMaxV(float v){ mV.setMax(v); }

	char index(){ return mIndex; }
	float h() { return mH.p(); }
	float v() { return mV.p(); }

	// manual movement [-1, 0, 1]. Zero is stop
	void moveH(int dir){ mH.move(dir); }
	void moveV(int dir){ mV.move(dir); }

	void gotoH(float h)	{ mH.move(h); }
	void gotoV(float v)	{ mV.move(v); }
	void stop(EtherPort* ether);

	bool isMovingH(){ return mH.isMoving(); }
	bool isMovingV(){ return mV.isMoving(); }

	bool isMoving(){ return mH.isMoving() && mV.isMoving(); }

	void update(EtherPort* ether);

	void simulate(float k)
	{
		mH.simulate(k);
		mV.simulate(k);
	}

	LaserV* laserV(){ return mLaserV; }
	LaserH* laserH(){ return mLaserH; }
};

#endif // CRANE_H
