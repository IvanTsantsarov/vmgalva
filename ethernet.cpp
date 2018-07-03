#include <QThread>
#include <QDebug>
#include <QHostAddress>

#include "ethernet.h"
#include "Controller/Arduino/defines.h"
 #include "os.h"


Ethernet::Ethernet()
{
}

void Ethernet::run()
{
	mSocket = new QTcpSocket();

	while( !connectToController())
	{
		msleep(500); // wait a second
	}

	while(!mIsQuit)
		update();
}

Ethernet::~Ethernet()
{
	mIsQuit = true;
	if( mSocket)
	{
		qDebug() << "Closing Ethernet port...";
		mSocket->close();
		mSocket->deleteLater();
		mSocket = nullptr;
	}
}

bool Ethernet::connectToController()
{
	QString ipStr = QString("%1.%2.%3.%4").arg((int)CON_IP[0]).arg((int)CON_IP[1]).arg((int)CON_IP[2]).arg((int)CON_IP[3]);
	QString addr = QString("%1@%2").arg(ipStr).arg(ETH_PORT);
	mSocket->connectToHost(QHostAddress(ipStr), ETH_PORT);

	qDebug() << QString("Conecting to controller %1...").arg(addr);
	if( mSocket->waitForConnected(2000) )
	{
		qDebug() << QString("Conected to controller %1!").arg(addr);
		sendHello();

		if( mSocket->waitForReadyRead(500) )
		{
			update();
			if( isError() )
			{
				qDebug() << QString("Controller %1 error %2!").arg(addr).arg((ushort)error());
				mSocket->close();
				return false;
			}

			mIsOK = isHello();

			qDebug() << QString("Controller %1 answer %2!").arg(addr).arg((ushort)cmd());

			if( mIsOK )
			{
				qDebug() << QString("Controller %1 FINDED!").arg(addr);
				return true;
			}else
			{
				qDebug() << QString("Controller %1 wrong answer!").arg(addr);
				mSocket->close();
			}
		}
		else
		{
			qDebug() << QString("Controller %1 read timeout!").arg(addr);
			mSocket->close();
		}
	}else
		qDebug() << QString("Cannot connect to Controller %1!").arg(addr);

	return false;
}

void Ethernet::close()
{
	if( mSocket )
		mSocket->close();
	mIsOK = false;
}


int Ethernet::available()
{
	Q_ASSERT(mSocket);
	return mSocket->bytesAvailable();
}

char Ethernet::recieveChar()
{
	Q_ASSERT(mSocket);

	char ch = 0;
	mSocket->read(&ch, 1);
	return ch;
}

void Ethernet::sendBuffer()
{
	Q_ASSERT(mSocket);
	mSocket->write(mBuffer, CMD_SIZE);
}

void Ethernet::flush()
{
	Q_ASSERT(mSocket);
	mSocket->flush();
}
