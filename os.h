#ifndef OS_H
#define OS_H

#include <QString>
#include <QList>
#include <QTimer>

class OS : public QObject
{
    Q_OBJECT

	QString mSuPass;

public:

    class Battery
    {
        friend class OS;

        bool mIsAvailable = false;
        float mCharge = 0.0f;
        QString mName;

        Battery(const QString& name){ mName = name; }
    public:

        bool available(){ return mIsAvailable; }
        float charge() { return mCharge; }
        QString name(){ return mName; }
    };


	OS();

	void init();
	void setSuPassword(const QString& pass){ mSuPass = pass; }
	bool runShellCmd(QString cmd, bool isRoot = false, QString* out = nullptr);
	void chmod(QString path, QString mode);
	bool shuthdown();
	bool restart();

    bool setupBateries();
    void updateBatteries();
    int batteriesCount();
    const Battery getBattery(const int index = 0);

private:
    QList<Battery> mBatteries;

private slots:



};

extern OS gOS;

#endif // OS_H
