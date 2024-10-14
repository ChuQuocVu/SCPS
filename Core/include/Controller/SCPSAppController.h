#pragma once 

#include<pch.h>
#include<SCPSScene/SCPSInitScene.h>

class SCPS_API SCPSAppController
{
public:
	SCPSAppController();
    ~SCPSAppController() = default;
	void run();
	void showSCPSStartUpScene();
private:
	bool Init();
	SCPSInitScene* pSCPSSceneInit;
};
