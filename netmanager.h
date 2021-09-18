#ifndef NETMANAGER_H
#define NETMANAGER_H

#include <QNetworkConfigurationManager>



class NetManager : public QNetworkConfigurationManager
{
public:
    NetManager();
    QNetworkConfiguration configFromNetworkName(const QString& name);
};

#endif // NETMANAGER_H
