#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->statusbar;
    S1.setMaximumWidth(150);
    S1.setText("length"+QString::number(0)+"      lines"+QString::number(1));
    ui->statusbar->addPermanentWidget(&S1);

    S2.setMaximumWidth(150);
    S2.setText("Ln"+QString::number(0)+"      Col"+QString::number(1));
    ui->statusbar->addPermanentWidget(&S2);

    QLabel *S3= new QLabel(ui->statusbar);
    S3->setText(tr("苏童鼎"));
    ui->statusbar->addPermanentWidget(S3);
}

MainWindow::~MainWindow()
{
    delete ui;
}
