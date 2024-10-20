#include <SCPSStartUpScene.h>

SCPSStartUpScene::SCPSStartUpScene(QWidget* parent) : SCPSBaseScene(parent)
{
    pFrameLogoStart = new QFrame(this);
    pFrameLogoStart->setObjectName("SCPSLogo");
    fitToScreen();
    pFrameNameLogo = new QFrame(this);
    pNameApp = new QLabel(this);
    int fontId = QFontDatabase::addApplicationFont(":/Fonts/Assets/Fonts/Roboto/Roboto-Bold.ttf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (!fontFamilies.isEmpty()) {
        robotoFont = fontFamilies.at(0);
    }

    QTimer::singleShot(3000, this, &SCPSStartUpScene::onTimerStartupScene);
}

bool SCPSStartUpScene::init()
{
    updateChildStartUp(pFrameLogoStart,t,l,b,r);
    pFrameLogoStart->setStyleSheet(QString("QFrame { \
        border-image: url(:/Start_Screen/Assest/Images/Start_Screen/Main.png) 0 0 0 0 stretch stretch; \
        background-position: center; \
        background-repeat: no-repeat; \
        background-size: cover; \
        border: none; \
    }"));

    updateChildStartUp(pFrameNameLogo,406,100,362,100);
    // pFrameNameLogo->setFixedSize(175,43);
    pFrameNameLogo->setStyleSheet(QString("QFrame { \
        border-image: url(:/Start_Screen/Assest/Images/Start_Screen/SCPS.png) 0 0 0 0 stretch stretch; \
        background-position: center; \
        background-repeat: no-repeat; \
        background-size: contain; \
        border: none; \
    }"));

    robotoFont.setPointSize(20);
    pNameApp->setFont(robotoFont);
    pNameApp->adjustSize();
    pNameApp->setText("Smart Car Parking System");
    pNameApp->setAlignment(Qt::AlignCenter);
    updateChildStartUp(pNameApp,464,77,325,70);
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

void SCPSStartUpScene::onTimerStartupScene()
{
    emit StartUpSceneFinished();
}
