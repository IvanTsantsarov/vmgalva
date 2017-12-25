#include <QPushButton>
#include <QMessageBox>

#include "manifacture.h"
#include "dialogmanifacture.h"
#include "ui_dialogmanifacture.h"


DialogManifacture::DialogManifacture(QWidget *parent) :
	QDialog(parent),
	ui(new Ui::DialogManifacture)
{
	ui->setupUi(this);

	ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Отказ");
	ui->buttonBox->button(QDialogButtonBox::Open)->setText("Избери");
}

DialogManifacture::~DialogManifacture()
{
	delete ui;
}

bool DialogManifacture::select(bool isNew )
{
	ui->checkNew->setVisible(isNew);

	mResult = false;
	QStringList all = Manifacture::files();

	int currentIndex = ui->combo->currentIndex();

	ui->combo->clear();
	foreach(QString file, all)
		ui->combo->addItem(file);

	if( currentIndex < 0 )
		currentIndex = 0;

	ui->combo->setCurrentIndex(currentIndex);

	setWindowTitle("Изберете производство");
	exec();
	return mResult;
}

QString DialogManifacture::name()
{
	return ui->combo->currentText();
}

Manifacture*DialogManifacture::object()
{
	Manifacture* m = new Manifacture;
	m->load(name());
	return m;
}

bool DialogManifacture::isNew()
{
	return ui->checkNew->isChecked();
}

void DialogManifacture::on_buttonBox_accepted()
{
	mResult = true;
}

void DialogManifacture::on_checkNew_toggled(bool checked)
{
	ui->combo->setEditable(checked);
	if( checked )
	{
		ui->combo->clearEditText();
		ui->combo->setFocus();
	}
	else
		ui->combo->setCurrentIndex(0);
}
