#include <QFile>
#include <QDir>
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

    QFileInfo fi(filePath);
    setWindowTitle(fi.baseName().remove("line_"));

    QString str = QString::fromLatin1( f.readAll() );
    ui->view->setText(str);
    return true;
}

void DialogPreview::find(const QString &txt, bool isForward, bool isCaseSensitive, bool isWholeWords)
{
    if( txt.isEmpty() )
        return;

    QTextDocument::FindFlags flags = 0;

    if( !isForward  ) {
        flags |= QTextDocument::FindBackward;
    }

    if( isCaseSensitive ) {
        flags |= QTextDocument::FindCaseSensitively;
    }

    if( isWholeWords ) {
        flags |= QTextDocument::FindCaseSensitively;
    }


    ui->view->find( txt, flags );
}

void DialogPreview::setText(const QString &str)
{
    ui->view->clear();
    ui->view->setText(str);
}

void DialogPreview::on_editFind_editingFinished()
{
    find(ui->editFind->text(), true, ui->checkCase->isChecked(), ui->checkWhole->isChecked() );
}

void DialogPreview::on_btnNext_clicked()
{
    find(ui->editFind->text(), true, ui->checkCase->isChecked(), ui->checkWhole->isChecked() );
}

void DialogPreview::on_btnPrev_clicked()
{
    find(ui->editFind->text(), false, ui->checkCase->isChecked(), ui->checkWhole->isChecked() );
}

void DialogPreview::on_view_cursorPositionChanged()
{
    QTextEdit *edit = ui->view;
    Q_ASSERT(edit);
    QTextCursor cursor = edit->textCursor();
    cursor.movePosition(QTextCursor::StartOfLine);

    int lines = 1;
    while(cursor.movePosition(QTextCursor::Up)) {
        lines++;
    }
    ui->labelCursor->setText(QString::number(lines));
}
