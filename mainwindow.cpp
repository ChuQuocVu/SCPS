#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    fitToScreen();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateChild(QWidget *childWidget,const double & _top, const double & _left, const double & _bottom, const double & _right)
{
    double childWidth = this->width() - _left - _right;
    double childHeight = this->height() - _top - _bottom;
    childWidget->setGeometry(_left, _top, childWidth, childHeight);
}

Ui::MainWindow* MainWindow::getUi(){
    return ui;
}

void MainWindow::fitToScreen()
{
    // Get the screen size
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();

    // Set the size of the main window to fit the screen
    resize(screenGeometry.width(), screenGeometry.height());

    // Optionally, move the window to the top-left corner of the screen
    move(0, 0);
}

