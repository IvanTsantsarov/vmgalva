#include <QFile>
#include "dialogpreview.h"
#include "ui_dialogpreview.h"

DialogPreview::DialogPreview(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogPreview)
{
    ui->setupUi(this);
}

DialogPreview::DialogPreview(const QString& path, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogPreview)
{
    ui->setupUi(this);
    open(path);
}

DialogPreview::~DialogPreview()
{
    delete ui;
}

bool DialogPreview::open(const QString &filePath)
{
    QFile f(filePath);
    if( !f.open(QFile::ReadOnly)) {
        return false;
    }

    setWindowTitle(filePath);

    QString str = QString::fromLatin1( f.readAll() );
    ui->view->setText(str);
    return true;
}

void DialogPreview::on_editFind_editingFinished()
{

}
