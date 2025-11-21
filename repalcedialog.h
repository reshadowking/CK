#ifndef REPALCEDIALOG_H
#define REPALCEDIALOG_H

#include <QDialog>
#include <QPlainTextEdit>

namespace Ui {
class RepalceDialog;
}

class RepalceDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RepalceDialog(QWidget *parent = nullptr, QPlainTextEdit *editor = nullptr);
    ~RepalceDialog();

private slots:
    void on_btnFindNext_clicked();
    void on_btnReplace_clicked();
    void on_btnReplaceAll_clicked();
    void on_QXbtn_clicked();

private:
    Ui::RepalceDialog *ui;
    QPlainTextEdit *textEditor;
    bool findText(const QString &text, bool caseSensitive, bool forward);
};

#endif // REPALCEDIALOG_H
