#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "aboutdialog.h"
#include "searchdialog.h"
#include "repalcedialog.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QFileInfo>
#include <QFontDialog>
#include <QColorDialog>
#include <QTextCharFormat>
#include <QSettings>






MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , isUntitled(true)
{
    ui->setupUi(this);

    // 初始化
    ui->Textedit->setLineWrapMode(QPlainTextEdit::NoWrap);  // 默认不自动换行
    ui->actionNEXT->setCheckable(true);
    ui->actionSEELL->setCheckable(true);
    ui->actionGJ->setCheckable(true);
    ui->actionZT->setCheckable(true);
    ui->actionGJ->setChecked(true);
    ui->actionZT->setChecked(true);

    // 连接信号槽
    connect(ui->Textedit->document(), &QTextDocument::modificationChanged,
            this, &MainWindow::documentWasModified);

    // 读取窗口大小设置
    QSettings settings("SuTongding", "XiaoJiuNotepad");
    resize(settings.value("windowSize", QSize(800, 600)).toSize());
    move(settings.value("windowPos", QPoint(100, 100)).toPoint());

    // 初始化窗口标题
    setWindowTitle(tr("小九文本编辑器 - 未命名文档"));

    // ---------------------- 新增：初始化底部状态条 ----------------------
    statusBar()->setSizeGripEnabled(false); // 隐藏右下角调整大小控件

    // 创建状态条标签
    m_lengthLabel = new QLabel("length: 0", this);    // 字符长度（初始为 0）
    m_linesLabel = new QLabel("lines: 1", this);      // 行数（初始为 1 行）
    m_cursorPosLabel = new QLabel("Ln: 1  Col: 1", this); // 光标位置（初始在第 1 行第 1 列）
    m_nameLabel = new QLabel("苏童鼎", this);         // 姓名（可修改为你的名字）

    // 添加标签到状态条：addWidget 从左到右排列，addPermanentWidget 固定在右侧
    statusBar()->addWidget(m_lengthLabel);
    statusBar()->addWidget(new QLabel(" | ", this)); // 分隔符（可选）
    statusBar()->addWidget(m_linesLabel);
    statusBar()->addWidget(new QLabel(" | ", this)); // 分隔符（可选）
    statusBar()->addWidget(m_cursorPosLabel);
    statusBar()->addPermanentWidget(m_nameLabel);

    // ---------------------- 新增：连接信号更新状态 ----------------------
    // 文本变化时更新（字符长度、行数）
    connect(ui->Textedit, &QPlainTextEdit::textChanged, this, &MainWindow::updateStatusBar);
    // 光标移动时更新（光标位置）
    connect(ui->Textedit, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateStatusBar);
}

MainWindow::~MainWindow()
{
    // 保存窗口大小设置
    QSettings settings("SuTongding", "XiaoJiuNotepad");
    settings.setValue("windowSize", size());
    settings.setValue("windowPos", pos());

    delete ui;
}

// ---------------------- 新增：实现状态条更新函数 ----------------------
void MainWindow::updateStatusBar()
{
    // 1. 更新字符长度（含空格、换行符）
    int charCount = ui->Textedit->toPlainText().length();
    m_lengthLabel->setText(QString("length: %1").arg(charCount));

    // 2. 更新总行数（文本块数量 = 行数）
    int lineCount = ui->Textedit->document()->blockCount();
    m_linesLabel->setText(QString("lines: %1").arg(lineCount));

    // 3. 更新光标位置（行号、列号从 1 开始）
    QTextCursor cursor = ui->Textedit->textCursor();
    int currentLine = cursor.blockNumber() + 1; // 文本块编号从 0 开始，+1 转为实际行号
    int currentCol = cursor.columnNumber() + 1;  // 列编号从 0 开始，+1 转为实际列号
    m_cursorPosLabel->setText(QString("Ln: %1  Col: %2").arg(currentLine).arg(currentCol));
}


// 新建文档
void MainWindow::on_actionNew_triggered()
{
    if (maybeSave()) {
        isUntitled = true;
        currentFile.clear();
        ui->Textedit->clear();
        setWindowTitle(tr("小九文本编辑器 - 未命名文档"));
    }
}

// 打开文档
void MainWindow::on_actionOP_triggered()
{
    if (maybeSave()) {
        QString fileName = QFileDialog::getOpenFileName(this, tr("打开文件"),
                                                        QString(),
                                                        tr("文本文件 (*.txt);;所有文件 (*.*)"));
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QFile::ReadOnly | QFile::Text)) {
                QTextStream in(&file);
                ui->Textedit->setPlainText(in.readAll());
                file.close();
                setCurrentFile(fileName);
            } else {
                QMessageBox::warning(this, tr("警告"),
                                     tr("无法打开文件 %1:\n%2.")
                                         .arg(fileName)
                                         .arg(file.errorString()));
            }
        }
    }
}

// 保存文档
void MainWindow::on_actionSAVE_triggered()
{
    if (isUntitled) {
        on_actionOTSAVE_triggered();
    } else {
        saveFile(currentFile);
    }
}

// 另存为
void MainWindow::on_actionOTSAVE_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("另存为"),
                                                    currentFile,
                                                    tr("文本文件 (*.txt);;所有文件 (*.*)"));
    if (!fileName.isEmpty()) {
        saveFile(fileName);
    }
}

// 退出
void MainWindow::on_actionEXIT_triggered()
{
    if (maybeSave()) {
        qApp->quit();
    }
}

// 撤销
void MainWindow::on_actionFH_triggered()
{
    ui->Textedit->undo();
}

// 恢复
void MainWindow::on_actionRE_triggered()
{
    ui->Textedit->redo();
}

// 剪切
void MainWindow::on_actionCUTT_triggered()
{
    ui->Textedit->cut();
}

// 复制
void MainWindow::on_actionCOPY_triggered()
{
    ui->Textedit->copy();
}

// 粘贴
void MainWindow::on_actionPA_triggered()
{
    ui->Textedit->paste();
}

// 全选
void MainWindow::on_actionCALL_triggered()
{
    ui->Textedit->selectAll();
}

// 查找
void MainWindow::on_actionFIND_triggered()
{
    SearchDialog *dialog = new SearchDialog(this, ui->Textedit);
    dialog->setWindowTitle(tr("查找"));
    dialog->exec();
    delete dialog;  // 避免内存泄漏
}

// 替换
void MainWindow::on_actionTH_triggered()
{
    RepalceDialog *dialog = new RepalceDialog(this, ui->Textedit);
    dialog->setWindowTitle(tr("替换"));
    dialog->exec();
    delete dialog;  // 避免内存泄漏
}

// 自动换行
void MainWindow::on_actionNEXT_triggered()
{
    if (ui->actionNEXT->isChecked()) {
        ui->Textedit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    } else {
        ui->Textedit->setLineWrapMode(QPlainTextEdit::NoWrap);
    }
}

// 显示行号（最终正确版本：调用 CodeEditor 公共接口）
void MainWindow::on_actionSEELL_triggered()
{
    if (ui->actionSEELL->isChecked()) {
        // 显示行号：调用我们新增的公共接口（内部会处理 setViewportMargins）
        ui->Textedit->showLineNumbers(true);
    } else {
        // 隐藏行号：调用公共接口
        ui->Textedit->showLineNumbers(false);
    }
}


void MainWindow::on_actionWColor_triggered()
{
    // 获取当前文本颜色（兼容 Qt 所有版本）
    QColor currentColor = ui->Textedit->currentCharFormat().foreground().color();
    if (!currentColor.isValid()) {
        currentColor = Qt::black;  // 默认黑色
    }

    QColor color = QColorDialog::getColor(currentColor, this, tr("选择字体颜色"));
    if (color.isValid()) {
        QTextCharFormat format;
        format.setForeground(QBrush(color));
        ui->Textedit->mergeCurrentCharFormat(format);  // 应用到选中文字或后续输入
    }
}


void MainWindow::on_actionBACKColor_triggered()
{
    // 获取当前背景颜色（兼容 Qt 所有版本）
    QColor currentColor = ui->Textedit->currentCharFormat().background().color();
    if (!currentColor.isValid()) {
        currentColor = Qt::white;  // 默认白色
    }

    QColor color = QColorDialog::getColor(currentColor, this, tr("选择字体背景色"));
    if (color.isValid()) {
        QTextCharFormat format;
        format.setBackground(QBrush(color));
        format.clearForeground();  // 保持字体颜色不变
        ui->Textedit->mergeCurrentCharFormat(format);  // 应用到选中文字或后续输入
    }
}

// 编辑器背景色
void MainWindow::on_actionBJBackColor_triggered()
{
    // 获取当前编辑器背景色
    QColor currentColor = ui->Textedit->palette().base().color();
    QColor color = QColorDialog::getColor(currentColor, this, tr("选择编辑器背景色"));
    if (color.isValid()) {
        QPalette palette = ui->Textedit->palette();
        palette.setColor(QPalette::Base, color);
        palette.setColor(QPalette::Text, color.lightness() < 128 ? Qt::white : Qt::black);  // 自动调整文字颜色对比度
        ui->Textedit->setPalette(palette);
    }
}

// 显示/隐藏工具栏
void MainWindow::on_actionGJ_triggered()
{
    ui->toolBar->setVisible(ui->actionGJ->isChecked());
}

// 显示/隐藏状态栏
void MainWindow::on_actionZT_triggered()
{
    statusBar()->setVisible(ui->actionZT->isChecked());
}

// 关于
void MainWindow::on_actionABout_triggered()
{
    AboutDialog dialog(this);
    dialog.setWindowTitle(tr("关于小九文本编辑器"));
    dialog.exec();
}

// 文档修改监测
void MainWindow::documentWasModified()
{
    setWindowModified(ui->Textedit->document()->isModified());
    QString windowTitle = strippedName(currentFile);
    if (windowTitle.isEmpty()) {
        windowTitle = tr("未命名文档");
    }
    if (ui->Textedit->document()->isModified()) {
        windowTitle += tr(" [已修改]");
    }
    setWindowTitle(windowTitle + tr(" - 小九文本编辑器"));
}

// 保存提示
bool MainWindow::maybeSave()
{
    if (ui->Textedit->document()->isModified()) {
        QString docName = isUntitled ? tr("未命名文档") : strippedName(currentFile);
        QMessageBox::StandardButton ret;
        ret = QMessageBox::warning(this, tr("警告"),
                                   tr("文档 \"%1\" 已被修改。\n是否保存更改？")
                                       .arg(docName),
                                   QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (ret == QMessageBox::Save)
            return saveFile(currentFile);
        else if (ret == QMessageBox::Cancel)
            return false;
    }
    return true;
}

// 保存文件（优化编码支持）
bool MainWindow::saveFile(const QString &fileName)
{
    QFile file(fileName);
    if (file.open(QFile::WriteOnly | QFile::Text | QFile::Truncate)) {
        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8); // 替代 setCodec("UTF-8")
        out << ui->Textedit->toPlainText();
        file.close();
        setCurrentFile(fileName);
        return true;
    } else {
        QMessageBox::warning(this, tr("警告"),
                             tr("无法保存文件 %1:\n%2.")
                                 .arg(fileName)
                                 .arg(file.errorString()));
        return false;
    }
}

// 设置当前文件
void MainWindow::setCurrentFile(const QString &fileName)
{
    currentFile = QFileInfo(fileName).canonicalFilePath();
    isUntitled = false;
    ui->Textedit->document()->setModified(false);
    setWindowModified(false);
    setWindowTitle(strippedName(currentFile) + tr(" - 小九文本编辑器"));
}

// 获取文件名（去掉路径）
QString MainWindow::strippedName(const QString &fullFileName)
{
    if (fullFileName.isEmpty()) {
        return tr("未命名文档");
    }
    return QFileInfo(fullFileName).fileName();
}

void MainWindow::on_actionWS_triggered()
{
    bool ok;
    QFont font = QFontDialog::getFont(&ok, ui->Textedit->font(), this, tr("选择字体"));
    if (ok) {
        ui->Textedit->setFont(font);
        QTextCharFormat format;
        format.setFont(font);
        ui->Textedit->mergeCurrentCharFormat(format);
    }
}

