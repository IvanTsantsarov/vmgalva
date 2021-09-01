#ifndef TESTUNIT_H
#define TESTUNIT_H

#include <QObject>

#define TEST_UNIT 1
#pragma message("*** TEST UNIT INCLUDED ***")

class TestUnit : public QObject
{
    Q_OBJECT
public:
    explicit TestUnit(QObject *parent = nullptr){ Q_UNUSED(parent); }

    static QString powerDevices();
    static QString battery();

signals:

public slots:
};

inline
QString TestUnit::powerDevices()
{
    QString str = "/org/freedesktop/UPower/devices/line_power_ADP1\n/org/freedesktop/UPower/devices/battery_BAT0";

    return str;
}

inline
QString TestUnit::battery()
{
    QString str =
    "native-path:          BAT0\n\
    vendor:               Hewlett-Packard\n\
    model:                Primary\n\
    serial:               00663 2013/06/21\n\
    power supply:         yes\n\
    updated:              16.12.2018 (нд) 17:31:19 EET (24 seconds ago)\n\
    has history:          yes\n\
    has statistics:       yes\n\
    battery\n\
      present:             yes\n\
      rechargeable:        yes\n\
      state:               discharging\n\
      warning-level:       none\n\
      energy:              38,0212 Wh\n\
      energy-empty:        0 Wh\n\
      energy-full:         43,2752 Wh\n\
      energy-full-design:  43,2752 Wh\n\
      energy-rate:         7,7404 W\n\
      voltage:             15,524 V\n\
      time to empty:       4,9 hours\n\
      percentage:          87%\n\
      capacity:            100%\n\
      technology:          lithium-ion\n\
      icon-name:          'battery-full-symbolic'\n\
    History (charge):\n\
      1544974279  87,000  discharging\n\
    History (rate):\n\
      1544974279  7,740   discharging\n\
      1544974235  9,768   discharging\n\
      1544974213  7,755   discharging\n\
      1544974210  14,001  discharging";
    return  str;
}


#endif // TESTUNIT_H
