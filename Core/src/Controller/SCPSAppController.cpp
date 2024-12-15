#include <Controller/SCPSAppController.h>
#include <Component/SCPSScene.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSResource.h>
#include <Common/SCPSShareData.h>
#include <Factory/Creator.h>
#include <Interface/WidgetBase.h>
#include <Event/SCPSEventHandler.h>
#include <Timer/SCPSTimer.h>
#include <Controller/SCPSCore.h>
#include <Controller/SCPSSceneManager.h>
#include <DataBase/SCPSDBManager.h>
#include <Timer/SCPSTimerMonitor.h>

extern SCPSCreator *createSCPSCreator();
extern void destroySCPSCreator();
SCPSAppController *SCPSAppController::m_pInstance = nullptr;

SCPSAppController::SCPSAppController()
{
}

SCPSAppController *SCPSAppController::getInstance()
{
    if (!m_pInstance)
    {
        m_pInstance = new SCPSAppController();
    }
    return m_pInstance;
}

bool SCPSAppController::onInitialize()
{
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

    g_pCreator->createCore();

    if (g_pCore)
    {
        if (!g_pCore->onInitialize())
        {
            LOG_ERROR("Failed to init Core");
            return false;
        }
    }
    else
    {
        LOG_ERROR("Failed to create Core");
        return false;
    }

    if (!g_pCreator->createService())
    {
        LOG_ERROR("Failed to create Service!");
        return false;
    }

    if (!g_pCreator->initService())
    {
        LOG_ERROR("Failed to init Service!");
        return false;
    }

    if (!SCPSSceneManager::getInstance()->onInitialize())
    {
        LOG_ERROR("Failed to create & Init SceneManager! Exit!");
        return false;
    }

    // Init DataBase
    g_pCreator->createDBManager();
    if (!g_pDBManager->onInitialize())
    {
        LOG_ERROR("Failed to create & Init DataBase Management! Exit!");
        return false;
    }

    // Create and mapping SceneId with Function to create it in g_sceneFactory
    g_pCreator->createScenesFactory();

    // Create and init all scene was mapped in g_sceneFactory
    for (const auto &entry : g_sceneFactory)
    {
        ecSCPSScene _type = entry.first;
        // Create scene
        WidgetBase *_scene = entry.second();

        // Init Scene
        if (_scene)
        {
            if (_scene->onInitialize(SCPSResource::getInstance()->getCSSPath(_scene->getType(), _scene->getId())))
            {
                // Add new Scene into SceneManager
                SCPSSceneManager::getInstance()->addScene(_scene);
            }
            else
            {
                qDebug() << "Cannot initialize screen with SceneType:" << static_cast<int>(_type);
                SCPS_FREE_MEMORY(_scene)
                bRtn = false;
                break;
            }
        }
        else
        {
            std::string msg = "Failed to create scene: " + SCPSEnumDeclare::getInstance()->convertToSceneString(_type);
            LOG_ERROR(msg);
            bRtn = false;
        }
    }

    return bRtn;
}

void SCPSAppController::run()
{
    // Start timer for main Loop
    SCPSTimer::getInstance()->m_timer.start(SCPS_MAIN_DELAYTIME);

    auto moveSceneFunc = [=]()
        {
            SCPSSceneManager::getInstance()->switchToScene(ecSCPSScene::SCPSSignIn);
            SharedData::getInstance()->setCurrentScene(ecSCPSScene::SCPSSignIn);
            SCPSTimerMonitor::getInstance()->destroyTimer(ID_STARTUP_TIMER);
        };

    SCPSTimerMonitor::getInstance()->createTimer(ID_STARTUP_TIMER, 3000, moveSceneFunc);
    SCPSTimerMonitor::getInstance()->startTimer(ID_STARTUP_TIMER);
    ecSCPSScene startUpSceneId = ecSCPSScene::SCPSStartup;
    // Hard code for ParkingSpot
    QList<stParkingSpotInfo> parkingInfo;
    std::vector<stParkingSpotInfo::ecParkingState> temp = { stParkingSpotInfo::ecParkingState::Using,stParkingSpotInfo::ecParkingState::Booking,stParkingSpotInfo::ecParkingState::Available };
    for (int i = 0; i < 3; i++)
    {
        stParkingSpotInfo info;
        info.mParkingSpotID = "A" + std::to_string(i + 1);
        info.mState = temp.at(i);
        info.mPreState = temp.at(i);
        parkingInfo.emplace_back(info);
    }
    SharedData::getInstance()->setParkingSpotInfo(parkingInfo);

    // Show List Scene on the Screen
    ecSCPSScene startUpSceneId = ecSCPSScene::SCPSSignIn;
    SCPSSceneManager::getInstance()->switchToScene(startUpSceneId);
    SharedData::getInstance()->setCurrentScene(startUpSceneId);

    SCPSSceneManager::getInstance()->show();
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

}

void SCPSAppController::onUpdate()
{
    SCPSEventHandler::getInstance()->dispatchEvent();
}

void SCPSAppController::onRendering()
{
    // Update Scene
    SCPSSceneManager::getInstance()->onUpdate();

    // Update Switch Scene
    ecSCPSScene currentScene = SharedData::getInstance()->getCurrentScene();
    SCPSSceneManager::getInstance()->switchToScene(currentScene);
}
