#include <Controller/SCPSAppController.h>

SCPSAppController::SCPSAppController()
{
	pSCPSSceneInit = new SCPSInitScene();
}

bool SCPSAppController::Init()
{
	return true;
}

void SCPSAppController::run()
{
    showSCPSStartUpScene();
}

void SCPSAppController::showSCPSStartUpScene()
{
	SCPSBaseScene* pStartUpScene = pSCPSSceneInit->InitScene(SCPSScene::StartUpScene);
	if (!pStartUpScene)
	{
		qDebug() << "InitScene Fail";
	}
	else
	{
		pStartUpScene->init();
        pStartUpScene->show();
	}
}
