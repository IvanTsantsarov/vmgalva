
#include <QPushButton>
#include "ui_dialogrootpass.h"

#include "dialogrootpass.h"


DialogRootPass::DialogRootPass(QWidget *parent) :
	QDialog(parent),
	ui(new Ui::DialogRootPass)
{
	ui->setupUi(this);
	ui->edit1->setEchoMode(QLineEdit::PasswordEchoOnEdit);
	ui->edit2->setEchoMode(QLineEdit::PasswordEchoOnEdit);

    setWindowTitle( tr("Enter super user password:") );
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText( tr("Done!") );
}

DialogRootPass::~DialogRootPass()
{
	delete ui;
}

bool DialogRootPass::match()
{
	return ui->edit1->text() == ui->edit2->text();
}

QString DialogRootPass::pass()
{
	return ui->edit1->text();
}

QString DialogRootPass::ask()
{
	while(ui->edit1->text().isEmpty() || ui->edit1->text().isEmpty() || !match())
		exec();

	return pass();
}
