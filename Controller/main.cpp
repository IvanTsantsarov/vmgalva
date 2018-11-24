#include <QCoreApplication>
#include "Arduino/simulator.h"
#include "Arduino/controller.h"
#include "Arduino/logger.h"


int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    gSim = new Simulator;
    gSim->setup();

    while(!a.closingDown() && !gController.isExit())
	{
		a.processEvents();
        gSim->update();
	}

    gLog.printColor("Bye!\n", false, Logger::Color::FG_MAGENTA);

    delete gSim;
}
