#include <Controller/SCPSAppController.h>
#include <Component/SCPSScene.h>
#include <Common/SCPSResource.h>
#include <Factory/Creator.h>
#include <Interface/WidgetBase.h>
#include <Common/SCPSEnumDeclare.h>
#include <Event/SCPSEventHandler.h>
#include <Timer/SCPSTimer.h>
#include <Common/SCPSLogger.h>

extern SCPSCreator *createSCPSCreator();
extern void destroySCPSCreator();
SCPSAppController* SCPSAppController::m_pInstance = nullptr;

SCPSAppController::SCPSAppController()
{

}

SCPSAppController* SCPSAppController::getInstance()
{
    if (!m_pInstance)
    {
        m_pInstance = new SCPSAppController();
    }
    return m_pInstance;
}

void SCPSAppController::createScenes()
{
    g_pCreator = createSCPSCreator();

    for (const auto pair : g_vecSCPSScene)
    {
        std::string id = pair.second;
        SCPSSceneFactory[pair.first] = [id]()
        {
            return g_pCreator->createComponent(ecWidgetType::Scene, id, nullptr, nullptr);
        };
    }
}

bool SCPSAppController::onInitialize()
{
    if (!SCPSLogger::getInstance()->onInitialize())
    {
        SCPSLOG_ERROR("Failded to init logger");
        return false;
    }

    SCPSLOG_INFO("Runapp");

    bool bRtn = true;
    if (!SCPSEnumDeclare::getInstance()->onInitialize())
    {
        return false;
    }

    if (!SCPSEventHandler::getInstance()->onInitialize())
    {
        LOG_ERROR("Failed to init Event Handler! Exit!");
        return false;
    }

    g_pCreator = createSCPSCreator();

    if (!g_pCreator->createService())
    {
        LOG_ERROR ("Failed to create Service!");
        return false;
    }

    if (!g_pCreator->initService())
    {
        LOG_ERROR ("Failed to init Service!");
        return false;
    }

    if (!(pListSceneSCPS = new QStackedWidget()))
    {
        LOG_ERROR("Failed to create List Stack Scene! Exit!");
        return false;
    }

    createScenes();

    for (const auto &entry : SCPSSceneFactory)
    {
        ecSCPSScene _type = entry.first;
        WidgetBase *_scene = entry.second();

        if (_scene)
        {
            if (_scene->onInitialize(SCPSResource::getInstance()->getCSSPath(_scene->getType(), _scene->getId())))
            {
                pListSceneSCPS->addWidget(_scene->toWidgetInterface());
                m_scenesMap[_type] = _scene;
            }
            else
            {
                qDebug() << "Cannot initialize screen with SceneType:" << static_cast<int>(_type);
                SCPS_FREE_MEMORY(_scene)
            }
        }
    }

    return bRtn;
}

void SCPSAppController::run()
{
    // Start timer for main Loop
    SCPSTimer::getInstance()->m_timer.start(SCPS_MAIN_DELAYTIME);
    // Show List Scene on the Screen
    pListSceneSCPS->show();
    // Set startup scene
    // switchToScene(ecSCPSScene::SCPSStartup);
    // switchToScene(ecSCPSScene::SCPSSignIn);
    /*switchToScene(ecSCPSScene::SCPSSignUp);*/
    //switchToScene(ecSCPSScene::SCPSForgotPassWord);
    // switchToScene(ecSCPSScene::SCPSResetPassWord);
     switchToScene(ecSCPSScene::SCPSHome);
    // switchToScene(ecSCPSScene::SCPSAddNewCar);
    //switchToScene(ecSCPSScene::SCPSMyCar);
    // switchToScene(ecSCPSScene::SCPSBooking);
    //switchToScene(ecSCPSScene::SCPSProfile);
    //switchToScene(ecSCPSScene::SCPSAccountOptions);
    //switchToScene(ecSCPSScene::SCPSPersonalInformation);
    //switchToScene(ecSCPSScene::SCPSEditName);
    //switchToScene(ecSCPSScene::SCPSEditPhoneNumber);
    //switchToScene(ecSCPSScene::SCPSEditPassWord);
    //switchToScene(ecSCPSScene::SCPSSupportAndHelp);
}

void SCPSAppController::switchToScene(const ecSCPSScene &_typeScene)
{
    auto it = m_scenesMap.find(_typeScene);
    if (it != m_scenesMap.end())
    {
        pListSceneSCPS->setCurrentWidget(it->second->toWidgetInterface());
    }
    else
    {
        qDebug() << "Screen does not exist for SceneType:" << static_cast<int>(_typeScene);
    }
}

void SCPSAppController::mainLoop()
{
    onUpdate();
    onRendering();
}

void SCPSAppController::onStartUpSceneFinished()
{

}

void SCPSAppController::onFinalize()
{
    SCPS_FREE_MEMORY(pListSceneSCPS)
}

void SCPSAppController::onUpdate()
{
    SCPSEventHandler::getInstance()->dispatchEvent();
}

void SCPSAppController::onRendering()
{
    // Will be implementd later...
}
