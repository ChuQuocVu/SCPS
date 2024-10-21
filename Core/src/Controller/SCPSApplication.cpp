#include <Controller/SCPSApplication.h>
#include <Factory/Creator.h>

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

    g_pCreator = createSCPSCreator();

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
