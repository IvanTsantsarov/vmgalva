#include <QCoreApplication>
#include <QHostAddress>
#include "Arduino/simulator.h"
#include "Arduino/controller.h"
#include "Arduino/logger.h"

uint8_t gIP[4] = {0};

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    if( argc > 1) {
        QHostAddress addr(QString::fromLatin1(argv[1]));
        QByteArray str = QString("Program argument IP:%1\n").arg(addr.toString()).toLatin1();
        printf("%s", str.data());

        quint32 addr32 = addr.toIPv4Address();
        gIP[0] = (addr32 >> 24) & 0xFF;
        gIP[1] = (addr32 >> 16) & 0xFF;
        gIP[2] = (addr32 >> 8) & 0xFF;
        gIP[3] = addr32 & 0xFF;
    }else {
        printf("No program arguments\n");
    }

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
