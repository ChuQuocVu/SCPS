#pragma once 

#include<pch.h>
#include<SCPSScene/SCPSInitScene.h>

class SCPS_API SCPSAppController
{
public:
	SCPSAppController();
    ~SCPSAppController() = default;
    bool onInitialize();
	void run();
    void onFinalize();

	void showSCPSStartUpScene();
private:
	SCPSInitScene* pSCPSSceneInit;
    SCPSBaseScene* pStartUpScene;
};
