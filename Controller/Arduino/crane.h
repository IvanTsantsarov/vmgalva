#ifndef CRANE_H
#define CRANE_H

#include "serialport.h"
#include "defines.h"

class Crane
{
	class Dim
	{
		float mP, mDP, mMax, mMin;
		int mDir; // -1, 0, 1
		bool mIsManual = false;

#ifdef SIMULATION
		int mV;
#endif

	public:
		Dim(float min, float max, float v){ mP = mDP = mMin = min; mMax = max; mDir = 0; mV = v; }

		float p(){ return mP; }

		void move(float p)
		{
			mDP = p;
			mDir =  p > mP ? 1 : -1;
			mIsManual = false;
		}

		void move(char dir)
		{
			mDir = 0;
			if( dir )
				mDir = dir > 0 ? 1 : -1;
			mIsManual = true;
		}

		void stop()
		{
			mDP = mP;
			mDir = 0;
		}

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

		void simulate()
		{
			if( !mDir )
				return;

			if( mDir > 0)
			{
				mP += mV;
				if( mP > mMax ) mP = mMax;
			}else
			{
				mP -= mV;
				if( mP > mMin ) mP = mMin;
			}
		}
	};

	Dim mH, mV;

public:
	Crane() :
		mH(CRANE_MIN_H, CRANE_MAX_H, SIM_CRANE_VH),
		mV(CRANE_MIN_V, CRANE_MAX_V, SIM_CRANE_VV) { }

	float h() { return mH.p(); }
	float v() { return mV.p(); }

	// manual movement [-1, 0, 1]. Zero is stop
	void moveH(char dir){ mH.move(dir); }
	void moveV(char dir){ mV.move(dir); }

	void gotoH(float h)	{ mH.move(h); }
	void gotoV(float v)	{ mV.move(v); }
	void stop()
	{
		mH.stop();
		mV.stop();
	}

	bool isMovingH(){ return mH.isMoving(); }
	bool isMovingV(){ return mV.isMoving(); }

	bool isMoving(){ return mH.isMoving() && mV.isMoving(); }


	void update(SerialPort* serial);

#ifdef SIMULATION
	void simulate()
	{
		mH.simulate();
		mV.simulate();
	}
#endif
};

#endif // CRANE_H
