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
	bool runShellCmd(QString cmd, bool isRoot = false, QString* out = nullptr);
	void chmod(QString path, QString mode);
	bool shuthdown();
	bool restart();

};

extern OS gOS;

#endif // OS_H
