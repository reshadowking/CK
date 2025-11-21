#ifndef SEARCHDIALOG_H
#define SEARCHDIALOG_H

#include <QDialog>
#include <QPlainTextEdit>

namespace Ui {
class SearchDialog;
}

class SearchDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SearchDialog(QWidget *parent = nullptr, QPlainTextEdit *editor = nullptr);
    ~SearchDialog();

private slots:
    void on_serchbut_clicked();
    void on_QXbtn_clicked();

private:
    Ui::SearchDialog *ui;
    QPlainTextEdit *textEditor;
    bool findText(const QString &text, bool caseSensitive, bool forward);
};

#endif // SEARCHDIALOG_H
