#ifndef DIALOGPIN_H
#define DIALOGPIN_H

#include <QDialog>

class  QRegularExpressionValidator;

namespace Ui {
class DialogPin;
}

class DialogPin : public QDialog
{
	Q_OBJECT

	QString mRequiredPin;
    QRegularExpressionValidator* mValidator = nullptr;
public:
	explicit DialogPin(QString title, QString requiredPin, QWidget *parent);
	~DialogPin();
	bool check(); // -1 - cancel, 0 - wrong pin, 1 - pin ok

private:
	Ui::DialogPin *ui;
};

#endif // DIALOGPIN_H
