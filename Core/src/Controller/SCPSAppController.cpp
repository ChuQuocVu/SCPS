#include <Controller/SCPSAppController.h>
#include <Factory/Creator.h>

SCPSAppController::SCPSAppController(QStackedWidget* stackedScene) : pListSceneSCPS(stackedScene)
{
	pSCPSSceneInit = new SCPSInitScene();
    if (pSCPSSceneInit)
    {
        pStartUpScene = pSCPSSceneInit->InitScene(SCPSScene::StartUpScene);
        pSignUpScene = pSCPSSceneInit->InitScene(SCPSScene::SignUpScene);
    }

    connect(dynamic_cast<SCPSStartUpScene*>(pStartUpScene), &SCPSStartUpScene::StartUpSceneFinished, this, &SCPSAppController::onStartUpSceneFinished);

    if (!pListSceneSCPS->addWidget(pStartUpScene))
    {
        qDebug() << "Add Start Scene Fail";
    }

    if (!pListSceneSCPS->addWidget(pSignUpScene))
    {
        qDebug() << "Add Sign Up Scene Fail";
    }
}

bool SCPSAppController::onInitialize()
{
    bool bRtn = true;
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
    /*pStartUpScene->show();*/
    pListSceneSCPS->setCurrentWidget(pStartUpScene);
}


void SCPSAppController::onStartUpSceneFinished()
{
    pListSceneSCPS->setCurrentWidget(pSignUpScene);
}

void SCPSAppController::onFinalize()
{
    SCPS_FREE_MEMORY(pSCPSSceneInit)
    SCPS_FREE_MEMORY(pStartUpScene)
}
