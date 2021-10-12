#include "netmanager.h"
#include "mainwindow.h"

// qt6 obsolete

/*
NetManager::NetManager()
{
    QObject::connect( this, SIGNAL(updateCompleted()), gMainWindow, SLOT(onWifiScanFinished()) );
    QObject::connect( this, SIGNAL(onlineStateChanged(bool)), gMainWindow, SLOT(onlineStateChanged(bool)) );
}

QNetworkConfiguration NetManager::configFromNetworkName(const QString &name)
{
    QList<QNetworkConfiguration> netList = allConfigurations();

    foreach(QNetworkConfiguration cfg, netList) {
        if( cfg.name() == name) {
            return cfg;
        }
    }

    return QNetworkConfiguration();
}
*/
