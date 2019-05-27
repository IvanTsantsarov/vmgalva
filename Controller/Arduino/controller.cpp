// #include <malloc.h>

#include "controller.h"
#include "includes.h"
#include "defines.h"
#include "commands.h"
#include "errors.h"
#include "logger.h"
#include "etherport.h"
#include "crane.h"
#include "version.h"

extern "C" char *sbrk(int i); // black magic

Controller gController;

Controller::Controller()
{
	mEther = new EtherPort;

    // create cranes
    for( uint8_t i = 0; i < CRANES_COUNT; i ++)
        mCrane[i] = new Crane(this, i, SIM_CRANE1_X, 0);
}

void Controller::setup(uint8_t* ip)
{
//    gLog.setDebug(true); // trash

    gLog.begin();
    gLog.setup(mEther);


    gLog.printColor(F(
    "======================================================") ,false, Logger::Color::FG_BLUE);

    gLog.printColor(F(
    "___  ___ _____  __  ____   __  __  _____  __  __  __\n"
    "\\  \\/  //     \\|  ||    \\ |  \\/  |/  _  \\|  ||  \\|  |\n"
    " \\    / |  |  ||  ||  |  ||      ||  _  ||  ||      |\n"
    "  \\__/  \\_____/|__||____/ |_|\\/|_|\\_/ \\_/|__||__|\\__|\n"), false, Logger::Color::FG_YELLOW_BR );
    gLog.printColor(F("© Ivan Tsantsarov 1.01.2018"), false, Logger::Color::FG_MAGENTA);
    gLog.printColor(F(
    "======================================================") ,false, Logger::Color::FG_BLUE);

    gLog.printColor( String(F(APP_NAME)) + F(" ") + SD(VERSION_MAJOR) + F(".") + SD(VERSION_MINOR), false, Logger::Color::FG_GREEN);

#ifdef NETWORK_DIRECT_CONNECTION
    gLog.printColor(F("DIRECT connection (Network class A)"), false, Logger::Color::FG_GREEN);
#else
    gLog.printColor(F("ROUTER connection (Network class C)"), false, Logger::Color::FG_GREEN);
#endif
    gLog.printColor(F("Type \"help\" to see available commands..."), false, Logger::Color::FG_MAGENTA);
    gLog.printColor(F(
    "------------------------------------------------------"), false, Logger::Color::FG_BLUE);

    mEther->setup(IS_SERVER, ip);

	mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;

    // init restart counter
    mTimePcSilenceRestart = millis() + PC_SILENCE_TIMEOUT_RESTART;
}

void Controller::commandReady()
{
    uint8_t index = static_cast<uint8_t>(mEther->index());
    Crane* crane = nullptr;

    if (index < CRANES_COUNT)
        crane = mCrane[index];

	// Do not accept commands until handshake
    if (!mIsHello && !mEther->isHello() )	{
        mEther->sendError(Err::WrongHello);
        gLog.error("Wrong Hello!");
        return;
	}

	// gLog.info( String("Cmd=") + (int)mEther->cmd());
	switch(mEther->cmd())
	{
        case Cmd::Alive: break;
        case Cmd::CraneGotoH: crane->H().moveDst(static_cast<float>(mEther->toFloat())); break;
        case Cmd::CraneGotoV: crane->V().moveDst(static_cast<float>(mEther->toFloat())); break;
        case Cmd::CraneMoveH: crane->H().moveDir(static_cast<int>(mEther->toInt()), mIsManualFast); break;
        case Cmd::CraneMoveV: crane->V().moveDir(static_cast<int>(mEther->toInt()), mIsManualFast); break;
        case Cmd::CraneMoveFast: crane->V().slowdown(!mEther->toBool()); break;
        case Cmd::CraneStop: crane->stop(); break;
        case Cmd::CraneStopNow: crane->stopNow(); break;

        case Cmd::Simulation: simEnable(mEther->toBool()); break;
		case Cmd::SimulationSpeed: simSetSpeed(mEther->toFloat()); break;
        case Cmd::CraneSimHA: crane->H().setSimA(mEther->toFloat()); break;
        case Cmd::CraneSimVA: crane->V().setSimA(mEther->toFloat()); break;
        case Cmd::CraneSimHF: crane->H().setSimF(mEther->toFloat()); break;
        case Cmd::CraneSimVF: crane->V().setSimF(mEther->toFloat()); break;

        // Crane params (setup)
        case Cmd::CraneMinH: crane->H().setMin(mEther->toFloat()); break;
        case Cmd::CraneMaxH: crane->H().setMax(mEther->toFloat()); break;
        case Cmd::CraneMinV: crane->V().setMin(mEther->toFloat()); break;
        case Cmd::CraneMaxV: crane->V().setMax(mEther->toFloat()); break;

        case Cmd::CraneSpeedH: crane->H().setSpeed(mEther->toShort()); break;
        case Cmd::CraneSpeedV: crane->V().setSpeed(mEther->toShort()); break;

        case Cmd::CraneAdaptiveH: crane->H().setAdaptive( mEther->toBool(), mEther->toShort(PLC_PC_VALUE_INDEX + 1), mEther->toByte(PLC_PC_VALUE_INDEX + 3), mEther->toByte(PLC_PC_VALUE_INDEX + 4)); break;
        case Cmd::CraneAdaptiveV: crane->V().setAdaptive( mEther->toBool(), mEther->toShort(PLC_PC_VALUE_INDEX + 1), mEther->toByte(PLC_PC_VALUE_INDEX + 3), mEther->toByte(PLC_PC_VALUE_INDEX + 4)); break;

        case Cmd::CraneDistSlowH: crane->H().setDistSlow(static_cast<float>(mEther->toInt())); break;
        case Cmd::CraneDistStopH: crane->H().setDistStop(static_cast<float>(mEther->toInt())); break;
        case Cmd::CraneDistSlowV: crane->V().setDistSlow(static_cast<float>(mEther->toInt())); break;
        case Cmd::CraneDistStopV: crane->V().setDistStop(static_cast<float>(mEther->toInt())); break;
        case Cmd::CraneSetFast: setManualFast(mEther->toBool()); break;

        case Cmd::CraneDrivers:
            crane->setupDrivers( mEther->toByte(2), mEther->toByte(3), mEther->toByte(4), mEther->toByte(5), mEther->toByte(6) );
        break;
        case Cmd::CraneLaserH: crane->H().setupLaser(static_cast<Device::Type>(mEther->toInt())); break;
        case Cmd::CraneLaserV: crane->V().setupLaser(static_cast<Device::Type>(mEther->toInt())); break;
        case Cmd::CraneSwitchesCountH: crane->H().setupSwitches(mEther->toShort()); break;
        case Cmd::CraneSwitchH: crane->H().setupSwitch(mEther->toByte(2), mEther->toByte(3), mEther->toShort(4)); break;
        case Cmd::CraneSwitchesCountV: crane->V().setupSwitches(mEther->toShort()); break;
        case Cmd::CraneSwitchV: crane->V().setupSwitch(mEther->toByte(2), mEther->toByte(3), mEther->toShort(4)); break;
        case Cmd::SetupEnd:  setupEnd(); break;

        // Handshake command
        case Cmd::Hello:
        {
            mIsHello = true;
            mEther->sendHello(); // send back hello
            mEther->client().flush();

            gLog.info( F("Hello command!") );

            for( unsigned char i = 0; i < CRANES_COUNT; i ++)
            {
                mEther->sendFloat(Cmd::CraneH, mCrane[i]->h(), i);
                mEther->sendFloat(Cmd::CraneV, mCrane[i]->v(), i);
            }

            mEther->flush();
            mIsSetupReady = false;
        }
        break;

        // Get commands
        case Cmd::Version:
            mEther->sendVersion(VERSION_MAJOR, VERSION_MINOR);
        break;

        case Cmd::MemFree:
            mEther->sendInt( Cmd::MemFree, memFree() );
        break;

        case Cmd::LaserGet:
            mEther->sendFloat(Cmd::LaserGet, crane->measureH(), index );
        break;

        case Cmd::Restart:
            restart();
        break;

        case Cmd::Pause:
            pause(mEther->toBool());
        break;

		default:
			mEther->sendError(Err::UnknownCommand);
            return;
    }

    mTimePcSilence = millis() + PC_SILENCE_TIMEOUT;
}

void Controller::update()
{
    unsigned long frameMicros = micros();
    mFrameDuration = frameMicros - mFrameMicrosPrev;
    mFrameMicrosPrev = frameMicros;

    // update ethernet first
    if( mEther->isConnected() )
	{
		if( mEther->update() )
			commandReady();

        if( millis() > mTimePlcSilence )
        {
            mEther->sendCmd(Cmd::Alive);
            mTimePlcSilence = millis() + PLC_SILENCE_TIMEOUT;
        }
#ifndef QT_DEBUG

        // restart controller if not connected to PC
        // to initialize network libraries
        // beacause they're shit
        if( mTimePcSilenceRestart && (!mIsHello) && (millis() > mTimePcSilenceRestart) )
        {
            gLog.info("PC silence timeout");
            restart();
            return;
        }


        // timeout available only in release build
        // because drops connection while in breakpoint
        if( mIsHello && millis() > (mTimePcSilence*2) )
        {
            gLog.info("PC silence timeout");
            mIsHello = false;
            mEther->disconnect();
            mEther->hasClient();

            // init restart counter
            mTimePcSilenceRestart = millis() + PC_SILENCE_TIMEOUT_RESTART;
        }

#endif
	}

    processUSB();

    // do not update if setup is not ready
    if( !mIsSetupReady )
        return;

    // update cranes
    float frameSeconds = static_cast<float>(mFrameDuration * 0.000001f);
    for( unsigned char i = 0; i < CRANES_COUNT; i ++)
    {
        mCrane[i]->update(mIsSim, mSimSpeed, frameSeconds);
    }

	if( !mIsHello )
		return;

	if( millis() > mTimeSendInfo )
	{
		for( unsigned char i = 0; i < CRANES_COUNT; i ++)
		{
            // send always position of the crane

            //if( mCrane[i]->isMovingH() )
                mEther->sendFloat(Cmd::CraneH, mCrane[i]->h(), i); // send mm

            //if( mCrane[i]->isMovingV() )
                mEther->sendFloat(Cmd::CraneV, mCrane[i]->v(), i); // send mm

            //if( mCrane[i]->isMovingH() || mCrane[i]->isMovingV() )
				mEther->flush();
		}

		mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;
	}

}

void Controller::simEnable(bool is)
{
    mIsSim = is;
    gLog.debug( SF("Simulation") + SPACE + (mIsSim ? F(" ENABLED!") : F(" DISABLED!")) );

    if( !is)
        return;

    for( int i = 0 ; i < CRANES_COUNT; i ++)
        mCrane[i]->startSimulation();
}

void Controller::simSetSpeed(float speed)
{
    mSimSpeed = speed;
    gLog.debug( SF(Simulation speed=) + speed );
}

long int Controller::memFree()
{
    /*
 *   This is mem free for arduino due
	register char * stack_ptr asm ("sp"); // stack pointer register
	struct mallinfo mi = mallinfo();
 
	char *heapend=sbrk(0);
	return stack_ptr - heapend + mi.fordblks;
*/
#ifndef __PC__
  extern int __heap_start, *__brkval;
  int v;
  return (long int) &v - (__brkval == 0 ? (long int) &__heap_start : (long int) __brkval);
#else
    return 8000000l;
#endif
}

bool Controller::setupEnd()
{
    gLog.println( F("_________________________") );
    gLog.println( F("__________Setup__________") );


    // Output all params to debug console
    for( int ci = 0; ci < CRANES_COUNT; ci ++)
    {
        Crane* c = mCrane[ci];
        if( !c->setupEnd())
        {
            gLog.error( SF(Crane) + SD(c->index()) + F(" setup failed!") );
            return false;
        }

        gLog.println( SF(Crane) + ci);
        gLog.println( SF(  Horizontal:) + c->h() );
        gLog.println(c->H().printParams(4));
        gLog.println( SF(  Vertical:) + c->v() );
        gLog.println(c->V().printParams(4));
    }

    gLog.println( F("_________Setup end_______") );

    mEther->sendPause(mIsPaused);
    mIsSetupReady = true;

    return true;
}


void Controller::simStart()
{
	// send all pools started
    for( uint8_t i = 0; i < 26; i++)
        mEther->sendInt(Cmd::Pool, static_cast<int>(PoolStatus::Start), i);
}


void Controller::restart()
{
    gLog.println( F("Restarting..."));
    delay(200);
#ifndef __PC__
    asm volatile( "jmp 0" );
#endif
}

void Controller::pause(bool is)
{
    mIsPaused = is;
    for( int i = 0; i < CRANES_COUNT; i ++)
        mCrane[i]->pause(is);

    gLog.println( mIsPaused ? F("Paused") : F("Resumed") );
    mEther->sendPause(is);
}


void Controller::setManualFast(bool is)
{
    gLog.debug( SF(Cranes are starting) +
                  (is ? F(" fast") : F(" slow")) );
    mIsManualFast = is;
}


