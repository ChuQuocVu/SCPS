#pragma once

#include <pch.h>
#include "SCPSAppController.h" 

class SCPS_API SCPSApplication : public QApplication
{
public:
	SCPSApplication(int& argc, char** argv);
	int runSCPSApplication();
	~SCPSApplication();
private:
	SCPSAppController* pAppController;
	QStackedWidget* pListScene;
};