#ifndef FORMSCHEDULES_H
#define FORMSCHEDULES_H

#include <QWidget>

namespace Ui {
class FormSchedules;
}

class FormSchedules : public QWidget
{
    Q_OBJECT

public:
    explicit FormSchedules(QWidget *parent = nullptr);
    ~FormSchedules();

private:
    Ui::FormSchedules *ui;
};

#endif // FORMSCHEDULES_H
