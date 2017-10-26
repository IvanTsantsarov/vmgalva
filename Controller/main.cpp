#include <QCoreApplication>
#include "Arduino/simulator.h"

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);

	gSim.setup();

	while(1)
	{
		a.processEvents();
		gSim.update();
	}

	printf("Bye!");

	// return a.exec();
}
