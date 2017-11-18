#ifndef OS_H
#define OS_H

#include <QString>

class OS
{
	QString mSuPass;
public:
	OS();

	void init();
	void setSuPassword(const QString& pass){ mSuPass = pass; }
	bool runRootShellCmd(QString cmd);
	void chmod(QString path, QString mode);
};

extern OS gOS;

#endif // OS_H
