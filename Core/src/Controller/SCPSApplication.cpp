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
	pAppController->run();
	return exec();
}