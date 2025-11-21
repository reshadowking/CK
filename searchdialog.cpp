#include "searchdialog.h"
#include "ui_searchdialog.h"
#include <QMessageBox>

SearchDialog::SearchDialog(QWidget *parent, QPlainTextEdit *editor) :
    QDialog(parent),
    ui(new Ui::SearchDialog),
    textEditor(editor)
{
    ui->setupUi(this);
    ui->rbdown->setChecked(true);  // 默认向下查找
    ui->lineEditFind->setFocus();  // 焦点设置到查找框
}

SearchDialog::~SearchDialog()
{
    delete ui;
}

// 查找下一个
void SearchDialog::on_serchbut_clicked()
{
    QString text = ui->lineEditFind->text();
    if (text.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请输入查找内容！"));
        return;
    }

    bool caseSensitive = ui->DXbtn->isChecked();
    bool forward = ui->rbdown->isChecked();

    if (!findText(text, caseSensitive, forward)) {
        QMessageBox::information(this, tr("提示"), tr("未找到 '%1'").arg(text));
    }
}

// 取消
void SearchDialog::on_QXbtn_clicked()
{
    close();
}

// 查找文本实现
bool SearchDialog::findText(const QString &text, bool caseSensitive, bool forward)
{
    QTextDocument::FindFlags flags;
    if (caseSensitive)
        flags |= QTextDocument::FindCaseSensitively;
    if (!forward)
        flags |= QTextDocument::FindBackward;

    QTextCursor cursor = textEditor->document()->find(text, textEditor->textCursor(), flags);
    if (!cursor.isNull()) {
        textEditor->setTextCursor(cursor);
        return true;
    } else {
        // 到达文档末尾/开头，回到开头/末尾继续查找
        QTextCursor newCursor = textEditor->textCursor();
        if (forward) {
            newCursor.movePosition(QTextCursor::Start);
        } else {
            newCursor.movePosition(QTextCursor::End);
        }
        textEditor->setTextCursor(newCursor);
        cursor = textEditor->document()->find(text, newCursor, flags);
        if (!cursor.isNull()) {
            textEditor->setTextCursor(cursor);
            return true;
        }
    }
    return false;
}
