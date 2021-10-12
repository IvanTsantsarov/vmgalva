#include <QDebug>
#include <QHostAddress>
#include <QNetworkInterface>
#include <QNetworkAccessManager>


#include "ethernet.h"
#include "logger.h"
#include "Controller/Arduino/defines.h"
#include "os.h"


void EthernetPort::resetSilenceTime()
{
    mSilenceTime = gLog.msecReal() + PLC_SILENCE_TIMEOUT;
}

EthernetPort::EthernetPort()
{
    qDebug() << "Network interfaces:";
    QList<QNetworkInterface> ifList = QNetworkInterface::allInterfaces();
    foreach(QNetworkInterface iface, ifList)
    {
        qDebug() << "  " << iface.humanReadableName() << iface.hardwareAddress();

        QList<QNetworkAddressEntry> addrList = iface.addressEntries();
        foreach(QNetworkAddressEntry entry, addrList)
            qDebug() << "    " << entry.ip().toString();
    }

    // QNetworkAccessManager manager(this);
    // QNetworkConfiguration config = manager.activeConfiguration();
    //qDebug() << "Current connection:" << config.name();
}

void EthernetPort::setup()
{
	mSocket = new QTcpSocket();
    /// TODO
/*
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
    */
}

EthernetPort::~EthernetPort()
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

bool EthernetPort::connectToController(bool isConnectLocal)
{
    OS::play("://res/connect.wav");

    mIsLocal = isConnectLocal;

    QString ipStr = isConnectLocal ?
            QString("%1.%2.%3.%4").arg((int)PLCL_IP[0]).arg((int)PLCL_IP[1]).arg((int)PLCL_IP[2]).arg((int)PLCL_IP[3]) :
            QString("%1.%2.%3.%4").arg((int)PLC_IP[0]).arg((int)PLC_IP[1]).arg((int)PLC_IP[2]).arg((int)PLC_IP[3]);

    mAddr = QString("%1@%2").arg(ipStr).arg(ETH_PORT);
    mSocket->connectToHost(QHostAddress(ipStr), ETH_PORT);

    qDebug() << QString("Conecting to controller %1...").arg(mAddr);
    if( mSocket->waitForConnected(300) )
	{
        qDebug() << QString("Conected to controller %1!").arg(mAddr);
        sendHello();

        if( mSocket->waitForReadyRead(500) )
		{
            mIsConnected = isHello();

            qDebug() << QString("Controller %1 answer %2!").arg(mAddr).arg((ushort)cmd());

            if( mIsConnected )
			{
                qDebug() << QString("Controller %1 connected!").arg(mAddr);
                resetSilenceTime();
				return true;
			}else
			{
                qDebug() << QString("Controller %1 wrong answer!").arg(mAddr);
				mSocket->close();
			}
		}
		else
		{
            qDebug() << QString("Controller %1 read timeout!").arg(mAddr);
			mSocket->close();
		}
	}else
        qDebug() << QString("Cannot connect to Controller %1!").arg(mAddr);

    return false;
}

void EthernetPort::close()
{
	if( mSocket )
		mSocket->close();
    mIsConnected = false;

    qDebug() << QString("Socket closed external!");
}


int EthernetPort::available()
{
	Q_ASSERT(mSocket);

    int bytesCount = mSocket->bytesAvailable();
    if( bytesCount )
        resetSilenceTime();
    else
    {

//#ifdef Q_RELEASE
        // timeout available only in release build
        // because drops connection while in breakpoint
        if( gLog.msecReal() > mSilenceTime && isConnected() )
        {
            close();
            qDebug() << "Ether port connection timeout!";
        }
//#endif

    }

    return bytesCount;
}

char EthernetPort::recieveChar()
{
	Q_ASSERT(mSocket);

	char ch = 0;
	mSocket->read(&ch, 1);
	return ch;
}

void EthernetPort::sendBuffer()
{
	Q_ASSERT(mSocket);
	mSocket->write((char*)buffer(), CMD_SIZE);
}

void EthernetPort::flush()
{
	Q_ASSERT(mSocket);
    mSocket->flush();
}

QString EthernetPort::networkName()
{
    // QNetworkAccessManager manager; // qt6
    return "<Unknown network name>"; // qt6
}

QString EthernetPort::networkType()
{
    // QNetworkAccessManager manager; // qt6
//    QNetworkConfiguration config = manager.activeConfiguration(); // qt6
//    return config.bearerTypeName(); // qt6
    return "<Unknown network type>"; // qt6
}
