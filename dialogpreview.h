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

    bool open(const QString& filePath);

private slots:
    void on_editFind_editingFinished();

private:
    Ui::DialogPreview *ui;
};

#endif // DIALOGPREVIEW_H
