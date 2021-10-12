#ifndef OS_H
#define OS_H

#include <QMap>
#include <QSoundEffect>
#include <QString>
#include <QList>
#include <QTimer>
#include <QProcess>

class QProcess;
class QSound;

class Battery : public QObject
{
    Q_OBJECT

    friend class OS;

    bool mIsUpdating = false;
    bool mUpdateFinished = true;

    bool mIsAvailable = false;
    bool mIsCharging = false;
    float mCharge = 0.0f; // 0..1
    QString mName;

    QProcess* mProc = nullptr;

    Battery(const QString& name);

public:

    virtual ~Battery();
    void update();
    void updateFromString(const QString& str);
    bool available() const { return mIsAvailable; }
    float charge() const { return mCharge; }
    QString name() const { return mName; }
    bool isCharging()const { return mIsCharging; }

private slots:
    void updateFromStdOut();
};


class OS : public QObject
{
    Q_OBJECT

	QString mSuPass;

    int mSoundId = 0;
    QMap<int, QSound*> mSound;
    QList<Battery*> mBatteries;

    QTimer mTimerSounds;


public:

	OS();

	void init();
	void setSuPassword(const QString& pass){ mSuPass = pass; }
    bool runShellCmd(QString cmd, bool isRoot = false, QString* out = nullptr, int* exitCode = nullptr , bool isAsync = false);
    QProcess *runProcess(QString cmd);

    void chmod(QString path, QString mode);
	bool shuthdown();
	bool restart();

    bool setupBateries();
    void updateBatteries();
    int batteriesCount();
    Battery *getBattery(const int index = 0);
    float averageBatteryCharge();
    int avalableBatteries();
    int chargingBatteries();

    // return id of the sound, if loops < 0, plays it infinite
    static bool play(const QString& fileName);
    int playSound(const QString& fileName, int loops = 1 );
    // int playSoundLooped(const QString& fileName ){ return playSound(fileName, -1); }
    // void stopSound(int& id);
    // bool isValidSound(int id);
    // bool isSoundPlaying(int id);

    static bool fileExists(const QString& filePath);
    static QByteArray fileReadAll(const QString& filePath);
    static QString fileReadAllString(const QString& filePath);

    QString rootPassword(){ return mSuPass; }

private slots:
    void updateSounds();


};

extern OS gOS;

#endif // OS_H
