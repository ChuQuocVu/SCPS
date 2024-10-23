#include <Controller/SCPSAppController.h>
#include<Component/SCPSScene.h>
#include<Common/SCPSResource.h>
#include <Factory/Creator.h>
#include<Interface/WidgetBase.h>
#include<Common/SCPSEnumDeclare.h>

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

   

}

bool SCPSAppController::onInitialize()
{
    bool bRtn = true;
    if (!SCPSEnumDeclare::getInstance()->onInitialize())
    {
        return false;
    }

    g_pCreator = createSCPSCreator();
    pStartUpScene = g_pCreator->createComponent(ecWidgetType::Scene, "scene-startup", nullptr, nullptr);

    if (!pStartUpScene)
    {
        qDebug() << "Create Scene Fail";
        bRtn = false;
    }
    else
    {
        std::string id = pStartUpScene->getId();
        ecWidgetType type = pStartUpScene->getType();
        std::string s = SCPSResource::getInstance()->getCSSPath(type,id);
        if (!pStartUpScene->onInitialize(s))
        {
            qDebug() << "InitScene Fail";
            bRtn = false;
        }
        pListSceneSCPS->addWidget(pStartUpScene->toWidgetInterface());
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
