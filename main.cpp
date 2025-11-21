#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("小九文本编辑器");
    a.setOrganizationName("苏童鼎");
    a.setApplicationVersion("1.0");

    MainWindow w;
    w.setWindowTitle("小九文本编辑器 - 未命名文档");
    w.show();

    return a.exec();
}
