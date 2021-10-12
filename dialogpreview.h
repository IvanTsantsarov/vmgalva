#ifndef DIALOGPREVIEW_H
#define DIALOGPREVIEW_H

#include <QDialog>

namespace Ui {
class DialogPreview;
}

class DialogPreview : public QDialog
{
    Q_OBJECT

public:
    explicit DialogPreview(QWidget *parent = 0);
    explicit DialogPreview(const QString& path, QWidget *parent = 0);
    ~DialogPreview();

    bool preview(const QString& filePath);
    void find(const QString& txt, bool isForward, bool isCaseSensitive, bool isWholeWords);
    void setText(const QString& str);

private slots:
    void on_editFind_editingFinished();

    void on_btnNext_clicked();

    void on_btnPrev_clicked();

    void on_view_cursorPositionChanged();

private:
    Ui::DialogPreview *ui;
};

#endif // DIALOGPREVIEW_H
