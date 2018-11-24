#include <QCoreApplication>
#include "Arduino/simulator.h"
#include "Arduino/controller.h"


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

    delete gSim;

    printf("Bye!\n");

	// return a.exec();
}
