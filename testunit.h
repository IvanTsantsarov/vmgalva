#ifndef TESTUNIT_H
#define TESTUNIT_H

#include <QObject>

#define TEST_UNIT 1
#pragma message("*** TEST UNIT INCLUDED ***")

class TestUnit : public QObject
{
    Q_OBJECT
public:
    explicit TestUnit(QObject *parent = nullptr);

    static QString powerDevices();
    static QString battery();

signals:

public slots:
};

#endif // TESTUNIT_H
