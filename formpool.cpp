#include "formpool.h"
#include "ui_formpool.h"
#include "pool.h"

FormPool::FormPool(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::FormPool)
{
	ui->setupUi(this);

	for( int i = (int)Pool::None; i < (int)Pool::Last; i ++)
		ui->comboType->addItem( Pool::typeString((Pool::Type)i) );
}

FormPool::~FormPool()
{
	delete ui;
}
