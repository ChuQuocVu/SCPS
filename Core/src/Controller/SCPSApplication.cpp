#include <Controller/SCPSApplication.h>

SCPSApplication::SCPSApplication(int& argc, char** argv) : QApplication(argc, argv)
{
    pAppController = new SCPSAppController();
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

    pAppController->run();

    nRtn = exec();

    pAppController->onFinalize();

    return rRtn;
}
