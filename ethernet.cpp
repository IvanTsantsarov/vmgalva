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

	connect(mSocket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error),
		  [=](QAbstractSocket::SocketError socketError)
	{
		switch( socketError )
		{
			case QAbstractSocket::ConnectionRefusedError: qDebug() << "Socket error:ConnectionRefusedError"; break;
			case QAbstractSocket::RemoteHostClosedError: qDebug() << "Socket error:RemoteHostClosedError"; break;
			case QAbstractSocket::HostNotFoundError: qDebug() << "Socket error:HostNotFoundError"; break;
			case QAbstractSocket::SocketAccessError: qDebug() << "Socket error:SocketAccessError"; break;
			case QAbstractSocket::SocketResourceError: qDebug() << "Socket error:SocketResourceError"; break;
			case QAbstractSocket::SocketTimeoutError: qDebug() << "Socket error:SocketTimeoutError"; break;
			case QAbstractSocket::DatagramTooLargeError: qDebug() << "Socket error:DatagramTooLargeError"; break;
			case QAbstractSocket::NetworkError: qDebug() << "Socket error:NetworkError";break;
			case QAbstractSocket::AddressInUseError: qDebug() << "Socket error:AddressInUseError"; break;
			case QAbstractSocket::SocketAddressNotAvailableError: qDebug() << "Socket error:SocketAddressNotAvailableError"; break;
			case QAbstractSocket::UnsupportedSocketOperationError: qDebug() << "Socket error:UnsupportedSocketOperationError"; break;
			case QAbstractSocket::UnfinishedSocketOperationError: qDebug() << "Socket error:UnfinishedSocketOperationError"; break;
			case QAbstractSocket::ProxyAuthenticationRequiredError: qDebug() << "Socket error:ProxyAuthenticationRequiredError"; break;
			case QAbstractSocket::SslHandshakeFailedError: qDebug() << "Socket error:SslHandshakeFailedError"; break;
			case QAbstractSocket::ProxyConnectionRefusedError: qDebug() << "Socket error:ProxyConnectionRefusedError"; break;
			case QAbstractSocket::ProxyConnectionClosedError: qDebug() << "Socket error:ProxyConnectionClosedError"; break;
			case QAbstractSocket::ProxyConnectionTimeoutError: qDebug() << "Socket error:ProxyConnectionTimeoutError"; break;
			case QAbstractSocket::ProxyNotFoundError: qDebug() << "Socket error:ProxyNotFoundError"; break;
			case QAbstractSocket::ProxyProtocolError: qDebug() << "Socket error:ProxyProtocolError"; break;
			case QAbstractSocket::OperationError: qDebug() << "Socket error:OperationError"; break;
			case QAbstractSocket::SslInternalError: qDebug() << "Socket error:SslInternalError"; break;
			case QAbstractSocket::SslInvalidUserDataError: qDebug() << "Socket error:SslInvalidUserDataError"; break;
			case QAbstractSocket::TemporaryError: qDebug() << "Socket error:TemporaryError"; break;
			case QAbstractSocket::UnknownSocketError: qDebug() << "Socket error:UnknownSocketError"; break;
		}
	});


	connect(mSocket, QOverload<QAbstractSocket::SocketState>::of(&QAbstractSocket::stateChanged),
		  [=](QAbstractSocket::SocketState socketState)
	{
		switch(socketState)
		{
			case QAbstractSocket::UnconnectedState: qDebug() << "QAbstractSocket::UnconnectedState"; break;
			case QAbstractSocket::HostLookupState: qDebug() << "QAbstractSocket::HostLookupState"; break;
			case QAbstractSocket::ConnectingState: qDebug() << "QAbstractSocket::ConnectingState"; break;
			case QAbstractSocket::ConnectedState: qDebug() << "QAbstractSocket::ConnectedState"; break;
			case QAbstractSocket::BoundState: qDebug() << "QAbstractSocket::BoundState"; break;
			case QAbstractSocket::ListeningState: qDebug() << "QAbstractSocket::ListeningState"; break;
			case QAbstractSocket::ClosingState: qDebug() << "QAbstractSocket::ClosingState"; break;
		};
	});


	while( !connectToController())
	{
		msleep(1000); // wait a second
	}

	while(!mIsQuit)
		update();
}

Ethernet::~Ethernet()
{
	mIsQuit = true;
	if( mSocket)
	{
		// disconnect( this, SLOT(onSocketError(QAbstractSocket::SocketError)) );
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
	if( mSocket->waitForConnected(20000) )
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
