#include <SCPSStartUpScene.h>

SCPSStartUpScene::SCPSStartUpScene(QWidget* parent) : SCPSBaseScene(parent)
{
    pFrameStart = new QFrame(this);
    pFrameStart->setObjectName("SCPSLogo");
    fitToScreen();
}

bool SCPSStartUpScene::init()
{
    updateChildStartUp(pFrameStart,t,l,b,r);
    pFrameStart->setStyleSheet(QString("QFrame { \
        border-image: url(:/images/IMG/Main.png) 0 0 0 0 stretch stretch; \
        background-position: center; \
        background-repeat: no-repeat; \
        background-size: cover; \
        border: none; \
    }"));

    return true;
}

void SCPSStartUpScene::updateChildStartUp(QWidget *childWidget,const double & _top, const double & _left, const double & _bottom, const double & _right)
{
    double left_1 = (this->width()  * _left) / W;
    double right_1 = (this->width()  * _right) / W;
    double top_1 = (this->height()  * _top) / H;
    double bottom_1 = (this->height()  * _bottom) / H;
    double childWidth = this->width() - left_1 - right_1;
    double childHeight = this->height() - top_1 - bottom_1;
    childWidget->setGeometry(left_1, top_1, childWidth, childHeight);
}

void SCPSStartUpScene::fitToScreen()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();

    // Set the size of the main window to fit the screen
    resize(screenGeometry.width(), screenGeometry.height());

    // Optionally, move the window to the top-left corner of the screen
    move(0, 0);
}
