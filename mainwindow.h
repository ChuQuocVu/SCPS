#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QScreen>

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
