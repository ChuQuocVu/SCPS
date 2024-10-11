#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow mainWindow;
    mainWindow.updateChild(mainWindow.getUi()->test_frame,207,89,500,87);
    QFile file("D:/1.Project/SCPS/android/assets/images/Main.png");
    if (!file.exists()) {
        qDebug() << "File not found!";
    }
    mainWindow.getUi()->test_frame->setStyleSheet(QString("QFrame \
        {\
            background-image: url(:/images/IMG/Main.png);\
            background-position: center;\
            background-repeat: no-repeat; \
            background-size: cover;\
            border: none;\
        }"));
    mainWindow.show();
    return a.exec();
}
