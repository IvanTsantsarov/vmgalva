#ifndef DIALOGPOOLTIME_H
#define DIALOGPOOLTIME_H

#include <QDialog>

namespace Ui {
class DialogPoolTime;
}

class DialogPoolTime : public QDialog
{
	Q_OBJECT

public:
	explicit DialogPoolTime(uint poolIndex, QWidget *parent = 0);
	~DialogPoolTime();
	uint sec();

private:
	Ui::DialogPoolTime *ui;
	QTime time();

};

#endif // DIALOGPOOLTIME_H
