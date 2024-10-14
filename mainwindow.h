#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QScreen>
const double W = 375;
const double H= 812;
const double t= 207;
const double l= 89;
const double b= 411;
const double r= 87;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void updateChild(QWidget *childWidget,const double&,const double&,const double&,const double&);
    Ui::MainWindow* getUi();
    void fitToScreen();


private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
