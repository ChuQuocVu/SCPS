#include <Controller/SCPSApplication.h>
#include <Factory/Creator.h>
#include <Timer/SCPSTimer.h>

SCPSApplication::SCPSApplication(int& argc, char** argv) : QApplication(argc, argv)
{

}

SCPSApplication::~SCPSApplication()
{

}

int SCPSApplication::runSCPSApplication()
{
    int nRtn = EXIT_SUCCESS;

    g_pCreator = createSCPSCreator();
    QTimer& timer = SCPSTimer::getInstance()->m_timer;

    SCPSAppController* pAppController = SCPSAppController::getInstance();
    /*pAppController = new SCPSAppController();*/
    if (!pAppController->onInitialize())
    {
        return EXIT_FAILURE;
    }

    QObject::connect(&timer, &QTimer::timeout, pAppController, &SCPSAppController::mainLoop);
    pAppController->run();

    nRtn = exec();

    pAppController->onFinalize();

    return nRtn;
}
