#include <Controller/SCPSAppController.h>

SCPSAppController::SCPSAppController()
{
	pSCPSSceneInit = new SCPSInitScene();
}

bool SCPSAppController::onInitialize()
{
    bool bRtn = true;
    pStartUpScene = pSCPSSceneInit->InitScene(SCPSScene::StartUpScene);
    if (!pStartUpScene)
    {
        qDebug() << "Create Scene Fail";
        bRtn = false;
    }
    else
    {
        if (!pStartUpScene->init())
        {
            qDebug() << "InitScene Fail";
            bRtn = false;
        }
    }

    return bRtn;
}

void SCPSAppController::run()
{
    pStartUpScene->show();
}

void SCPSAppController::onFinalize()
{
    SCPS_FREE_MEMORY(pSCPSSceneInit)
    SCPS_FREE_MEMORY(pStartUpScene)
}
