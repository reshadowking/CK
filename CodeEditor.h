#ifndef CODEEDITOR_H
#define CODEEDITOR_H

#include <QPlainTextEdit>
#include <QWidget>
#include <QPaintEvent>
#include <QResizeEvent>
#include <QFont>
#include <QScrollBar>

// 前向声明 CodeEditor（让 LineNumberArea 能使用其指针）
class CodeEditor;

// 行号绘制区域（仅保留声明，实现移到 CodeEditor.cpp）
class LineNumberArea : public QWidget
{
    Q_OBJECT
public:
    explicit LineNumberArea(CodeEditor *editor); // 只留声明，移走实现
    QSize sizeHint() const override; // 只留声明，移走实现

protected:
    void paintEvent(QPaintEvent *event) override; // 只留声明，移走实现

private:
    CodeEditor *m_editor;
};

// 完整定义 CodeEditor 类（只写 1 遍！新增接口加在 public 里）
class CodeEditor : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit CodeEditor(QWidget *parent = nullptr);

    int lineNumberAreaWidth(); // 计算行号宽度（供 LineNumberArea 调用）
    void lineNumberAreaPaintEvent(QPaintEvent *event); // 绘制行号（供 LineNumberArea 调用）

    // 新增：公共接口声明（控制行号显示/隐藏）—— 只加这一行！
    void showLineNumbers(bool show); // show=true 显示，show=false 隐藏
    // 显式声明使用父类的字体相关函数（避免继承覆盖）
    using QPlainTextEdit::setFont;
    using QPlainTextEdit::font;
    using QPlainTextEdit::setCurrentCharFormat;
protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateLineNumberAreaWidth(int newBlockCount);
    void highlightCurrentLine();
    void updateLineNumberArea(const QRect &rect, int dy);

private:
    LineNumberArea *m_lineNumberArea;
};

#endif // CODEEDITOR_H
