#ifndef FORMSIMPLE_H
#define FORMSIMPLE_H

#include <QWidget>

namespace Ui {
class FormSimple;
}

class QRadioButton;
class QPushButton;

class FormSimple : public QWidget
{
	Q_OBJECT

	void setRadioIcons(QRadioButton* radio, const QString& imageOn, const QString& imageOff);
	void setButtonIcons(QPushButton* btn, const QString& imageUp, const QString& imageDown = QString() );
public:
	explicit FormSimple(QWidget *parent = 0);
	~FormSimple();

private slots:
    void on_btnStop_clicked();

private:
	Ui::FormSimple *ui;
};

#endif // FORMSIMPLE_H
