#ifndef CRANE_H
#define CRANE_H

#include "serialport.h"
#include "defines.h"

class Crane
{
	class Dim
	{
		float mP = 0.0f, mDP = 0.0f, mMax = 0.0f, mMin = 0.0f;
		int mDir = 0; // -1, 0, 1
		bool mIsManual = false;

#ifdef SIMULATION
		float mV = SIM_CRANE_V;
#endif

	public:
		float p(){ return mP; }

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
				if( mP < mMin ) mP = mMin;
			}
		}

		void setMin(float m){ mMin = m; }
		void setMax(float m){ mMax = m; }
	};

	Dim mH, mV;

public:

	void setMinH(float h){ mH.setMin(h); }
	void setMaxH(float h){ mH.setMax(h); }
	void setMinV(float v){ mV.setMin(v); }
	void setMaxV(float v){ mV.setMax(v); }

	float h() { return mH.p(); }
	float v() { return mV.p(); }

	// manual movement [-1, 0, 1]. Zero is stop
	void moveH(int dir){ mH.move(dir); }
	void moveV(int dir){ mV.move(dir); }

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
