#include "netmanager.h"
#include "mainwindow.h"

NetManager::NetManager()
{
    QObject::connect( this, SIGNAL(updateCompleted()), gMainWindow, SLOT(onWifiScanFinished()) );

    QObject::connect( this, SIGNAL(onlineStateChanged(bool)), gMainWindow, SLOT(onlineStateChanged(bool)) );
}
