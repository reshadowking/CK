#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QFontDialog>
#include <QColorDialog>
#include <QTextCursor>
#include <QSettings>
#include <QLabel> // 包含 QLabel 头文件（状态条标签用）
#include "CodeEditor.h"
#include "aboutdialog.h"
#include "searchdialog.h"
#include "repalcedialog.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // 仅声明 1 次构造函数和析构函数
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 文件操作
    void on_actionNew_triggered();
    void on_actionOP_triggered();
    void on_actionSAVE_triggered();
    void on_actionOTSAVE_triggered();
    void on_actionEXIT_triggered();

    // 编辑操作
    void on_actionFH_triggered();
    void on_actionRE_triggered();
    void on_actionCUTT_triggered();
    void on_actionCOPY_triggered();
    void on_actionPA_triggered();
    void on_actionCALL_triggered();

    // 查找替换
    void on_actionFIND_triggered();
    void on_actionTH_triggered();

    // 格式设置（修正函数名拼写错误：on_actioWS → on_actionWS）
    void on_actionNEXT_triggered();
    void on_actionSEELL_triggered();
    void on_actionWS_triggered(); // 修正拼写！
    void on_actionWColor_triggered();
    void on_actionBACKColor_triggered();
    void on_actionBJBackColor_triggered();

    // 查看设置
    void on_actionGJ_triggered();
    void on_actionZT_triggered();

    // 帮助
    void on_actionABout_triggered();

    // 文档变化监测
    void documentWasModified();

    // 状态条更新（仅声明 1 次）
    void updateStatusBar();



private:
    // 仅定义 1 次核心成员变量
    Ui::MainWindow *ui;
    QString currentFile;  // 当前打开的文件路径
    bool isUntitled;      // 是否为未命名文档

    // 自定义编辑器（如果用 UI 提升，可删除此变量，直接用 ui->Textedit）
    // CodeEditor *m_codeEditor;

    // 状态条标签（仅定义 1 次，补充完整分号）
    QLabel *m_lengthLabel;   // 字符长度
    QLabel *m_linesLabel;    // 总行数
    QLabel *m_cursorPosLabel;// 光标位置（Ln/Col）
    QLabel *m_nameLabel;     // 姓名（补充分号！）

    // 辅助函数声明
    bool maybeSave();     // 保存提示
    bool saveFile(const QString &fileName);  // 保存文件
    void setCurrentFile(const QString &fileName);  // 设置当前文件
    QString strippedName(const QString &fullFileName);  // 获取文件名
};

#endif // MAINWINDOW_H
