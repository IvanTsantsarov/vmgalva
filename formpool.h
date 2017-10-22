#ifndef FORMPOOL_H
#define FORMPOOL_H

#include <QWidget>

namespace Ui {
class FormPool;
}

class FormPool : public QWidget
{
	Q_OBJECT

public:
	explicit FormPool(QWidget *parent = 0);
	~FormPool();

private:
	Ui::FormPool *ui;
};

#endif // FORMPOOL_H
