#ifndef DIALOGROOTPASS_H
#define DIALOGROOTPASS_H

#include <QDialog>

namespace Ui {
class DialogRootPass;
}

class DialogRootPass : public QDialog
{
	Q_OBJECT

public:
	explicit DialogRootPass(QWidget *parent = 0);
	~DialogRootPass();
	QString ask();

private:
	Ui::DialogRootPass *ui;

	bool match();
	QString pass();
};

#endif // DIALOGROOTPASS_H
