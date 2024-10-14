
#include "Core/include/Controller/SCPSApplication.h"



int main(int argc, char *argv[])
{
    // QApplication a(argc, argv);
    // MainWindow mainWindow;
    // mainWindow.updateChild(mainWindow.getUi()->test_frame,t,l,b,r);
    // QFile file("D:/1.Project/SCPS/android/assets/images/Main.png");
    // if (!file.exists()) {
    //     qDebug() << "File not found!";
    // }
    // mainWindow.getUi()->test_frame->setStyleSheet(QString("QFrame \
    //     {\
    //         border-image: url(:/images/IMG/Main.png) 0 0 0 0 stretch stretch;\
    //         background-position: center;\
    //         background-repeat: no-repeat; \
    //         background-size: cover;\
    //         border: none;\
    //     }"));
    // mainWindow.show();
    // return a.exec();
    SCPSApplication app(argc, argv);
    return app.runSCPSApplication();
}
