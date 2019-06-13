#include <QPushButton>
#include <QRegExpValidator>
#include "dialogpin.h"
#include "ui_dialogpin.h"


DialogPin::DialogPin(QString title, QString requiredPin, QWidget *parent) :
	QDialog(parent),
	ui(new Ui::DialogPin)
{
	ui->setupUi(this);
	mRequiredPin = requiredPin;

	setWindowTitle(title);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setText(tr("Enter"));
	ui->buttonBox->button(QDialogButtonBox::Cancel)->setVisible(false);
	ui->lineEdit->setMaxLength(4);
	ui->lineEdit->setEchoMode(QLineEdit::Password);

	QRegExp re("[0-9][0-9][0-9][0-9]");
	mValidator = new QRegExpValidator(re, this);
	ui->lineEdit->setValidator(mValidator);
}

DialogPin::~DialogPin()
{
	delete ui;
	delete mValidator;
}

bool DialogPin::check()
{
	exec();
	return ui->lineEdit->text() == mRequiredPin;
}
