#ifndef DIALOGMANIFACTURE_H
#define DIALOGMANIFACTURE_H

#include <QDialog>
class Manifacture;

namespace Ui {
class DialogManifacture;
}

class DialogManifacture : public QDialog
{
	Q_OBJECT

	bool mResult;
public:
	explicit DialogManifacture(QWidget *parent = 0);
	~DialogManifacture();

	bool select(bool isNew = true);
	QString name();
	Manifacture* object();
	bool isNew();

private slots:
	void on_buttonBox_accepted();
	void on_checkNew_toggled(bool checked);

	void on_btnRemove_clicked();

private:
	Ui::DialogManifacture *ui;

};

#endif // DIALOGMANIFACTURE_H
