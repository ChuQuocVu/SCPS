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
    double left_1 = (this->width()  * _left) / W;
    double right_1 = (this->width()  * _right) / W;
    double top_1 = (this->height()  * _top) / H;
    double bottom_1 = (this->height()  * _bottom) / H;
    double childWidth = this->width() - left_1 - right_1;
    double childHeight = this->height() - top_1 - bottom_1;
    childWidget->setGeometry(left_1, top_1, childWidth, childHeight);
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

