#include <QCoreApplication>
#include "Arduino/simulator.h"


int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    gSim = new Simulator;
    gSim->setup();

    while(!a.closingDown())
	{
		a.processEvents();
        gSim->update();
	}

    delete gSim;

	printf("Bye!");

	// return a.exec();
}
