#include "repalcedialog.h"
#include "ui_repalcedialog.h"
#include <QMessageBox>
RepalceDialog::RepalceDialog(QWidget *parent, QPlainTextEdit *editor) :
    QDialog(parent),
    ui(new Ui::RepalceDialog),
    textEditor(editor)
{
    ui->setupUi(this);
    ui->rbdown->setChecked(true);
    ui->lineEditFind->setFocus();
}

RepalceDialog::~RepalceDialog()
{
    delete ui;
}

// 查找下一个
void RepalceDialog::on_btnFindNext_clicked()
{
    QString text = ui->lineEditFind->text();
    if (text.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请输入查找内容！"));
        return;
    }

    bool caseSensitive = ui->checkBox->isChecked();
    bool forward = ui->rbdown->isChecked();

    if (!findText(text, caseSensitive, forward)) {
        QMessageBox::information(this, tr("提示"), tr("未找到 '%1'").arg(text));
    }
}

// 替换
void RepalceDialog::on_btnReplace_clicked()
{
    QString findText = ui->lineEditFind->text();
    QString replaceText = ui->lineEditReplace->text();

    if (findText.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请输入查找内容！"));
        return;
    }

    QTextCursor cursor = textEditor->textCursor();
    if (cursor.selectedText() == findText ||
        (ui->checkBox->isChecked() && cursor.selectedText().compare(findText, Qt::CaseSensitive) == 0) ||
        (!ui->checkBox->isChecked() && cursor.selectedText().compare(findText, Qt::CaseInsensitive) == 0)) {
        cursor.insertText(replaceText);
        // 替换后继续查找下一个
        on_btnFindNext_clicked();
    } else {
        // 没有选中匹配的文本，先查找
        on_btnFindNext_clicked();
    }
}

// 全部替换
void RepalceDialog::on_btnReplaceAll_clicked()
{
    QString findText = ui->lineEditFind->text();
    QString replaceText = ui->lineEditReplace->text();

    if (findText.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请输入查找内容！"));
        return;
    }

    bool caseSensitive = ui->checkBox->isChecked();
    QTextDocument::FindFlags flags;
    if (caseSensitive)
        flags |= QTextDocument::FindCaseSensitively;

    int count = 0;
    textEditor->moveCursor(QTextCursor::Start);

    while (true) {
        QTextCursor cursor = textEditor->document()->find(findText, textEditor->textCursor(), flags);
        if (cursor.isNull())
            break;

        textEditor->setTextCursor(cursor);
        cursor.insertText(replaceText);
        count++;
    }

    QMessageBox::information(this, tr("提示"), tr("共替换了 %1 处匹配内容").arg(count));
}

// 取消
void RepalceDialog::on_QXbtn_clicked()
{
    close();
}

// 查找文本实现
bool RepalceDialog::findText(const QString &text, bool caseSensitive, bool forward)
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
