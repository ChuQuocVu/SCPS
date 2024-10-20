#include <Controller/SCPSApplication.h>

SCPSApplication::SCPSApplication(int& argc, char** argv) : QApplication(argc, argv)
{
    pListScene = new QStackedWidget();
    pAppController = new SCPSAppController(pListScene);
}

SCPSApplication::~SCPSApplication()
{

}

int SCPSApplication::runSCPSApplication()
{
    int nRtn = EXIT_SUCCESS;

    if (!pAppController->onInitialize())
    {
        return EXIT_FAILURE;
    }
    pListScene->show();
    pAppController->run();

    nRtn = exec();

    pAppController->onFinalize();

    return nRtn;
}
