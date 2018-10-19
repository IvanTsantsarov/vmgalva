#ifndef DIALOGNAME_H
#define DIALOGNAME_H

#include <QDialog>

namespace Ui {
class DialogName;
}

class DialogName : public QDialog
{
    Q_OBJECT

    bool mIsOK = false;
public:
    explicit DialogName(const QString& caption, QWidget *parent = nullptr);
    ~DialogName();

    QString str();
    bool run(){ exec(); return mIsOK; }
    bool isOk(){ return mIsOK; }

private slots:

    void on_btnOk_clicked();

    void on_btnCancel_clicked();

private:
    Ui::DialogName *ui;
};

#endif // DIALOGNAME_H
