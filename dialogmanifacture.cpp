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
	ui->btnRemove->setVisible(!checked);

	if( checked )
	{
		ui->combo->clearEditText();
		ui->combo->setFocus();
	}
	else
		ui->combo->setCurrentIndex(0);
}

void DialogManifacture::on_btnRemove_clicked()
{
	if( QMessageBox::Ok != QMessageBox::question(this, "Въпрос:",
												 QString("Изтриване на избраното производство %1?").arg(ui->combo->currentText()),
												 "Потвърждавам", "Отказ" )) return;

	if( Settings::remove( QString(SETTINGS_MANIF_DIR) + "/" + ui->combo->currentText()) )
		QMessageBox::information(this, "Готово", "Производството е изтрито успешно!");
	else
		QMessageBox::critical(this, "Грешка", "Производството не може да бъде изтрито!");
}
