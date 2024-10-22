#include <Controller/SCPSAppController.h>
#include<Component/SCPSScene.h>
#include<Common/SCPSResource.h>
#include <Factory/Creator.h>
#include<Interface/WidgetBase.h>

extern SCPSCreator* createSCPSCreator();
extern void destroySCPSCreator();

SCPSAppController::SCPSAppController(QStackedWidget* stackedScene) :
    pListSceneSCPS(stackedScene)
{
    //	pSCPSSceneInit = new SCPSInitScene();
    //    if (pSCPSSceneInit)
    //    {
    //        pStartUpScene = pSCPSSceneInit->InitScene(SCPSScene::StartUpScene);
    //        pSignUpScene = pSCPSSceneInit->InitScene(SCPSScene::SignUpScene);
    //    }

    //    connect(dynamic_cast<SCPSStartUpScene*>(pStartUpScene), &SCPSStartUpScene::StartUpSceneFinished, this, &SCPSAppController::onStartUpSceneFinished);

    //    if (!pListSceneSCPS->addWidget(pStartUpScene))
    //    {
    //        qDebug() << "Add Start Scene Fail";
    //    }

    //    if (!pListSceneSCPS->addWidget(pSignUpScene))
    //    {
    //        qDebug() << "Add Sign Up Scene Fail";
    //    }

    g_pCreator = createSCPSCreator();
    pStartUpScene = g_pCreator->createComponent(ecWidgetType::Scene, "scene-startup", nullptr, nullptr);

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
        if (!pStartUpScene->onInitialize(SCPSResource::getInstance()->getCSSPath(pStartUpScene->getType(), pStartUpScene->getId())));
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
    pListSceneSCPS->setCurrentWidget(pStartUpScene->toWidgetInterface());
}


void SCPSAppController::onStartUpSceneFinished()
{
    pListSceneSCPS->setCurrentWidget(pStartUpScene->toWidgetInterface());
}

void SCPSAppController::onFinalize()
{
    SCPS_FREE_MEMORY(pStartUpScene)
}
