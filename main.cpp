#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow mainWindow;
    mainWindow.updateChild(mainWindow.getUi()->test_frame,207,89,550,87);
    QFile file("file:///android/assets/images/Main.png");
    if (!file.exists()) {
        qDebug() << "File not found!";
    }
    mainWindow.getUi()->test_frame->setStyleSheet(QString("QFrame {\
  background-image: url(file:///android/assets/images/Main.png);\
    min-height: 200px;\
max-height: 2000px;\
min-width: 100px;\
max-width: 2000px;\
  background-position: center;\
  background-repeat: no-repeat; /* Không lặp lại hình ảnh */\
  background-size: cover;\
border: none;\
}"));
    mainWindow.show();
    return a.exec();
}
