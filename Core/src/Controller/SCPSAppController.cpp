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
    registerScenes();
}

void SCPSAppController::registerScenes()
{
    g_pCreator = createSCPSCreator();

    for (const auto& [type, id] : mSCPSSceneList)
    {
        SCPSSceneFactory[type] = [id]() 
        {
            return g_pCreator->createComponent(ecWidgetType::Scene, id, nullptr, nullptr);
        };
    }

}

bool SCPSAppController::onInitialize()
{
    bool bRtn = true;
    if (!SCPSEnumDeclare::getInstance()->onInitialize())
    {
        return false;
    }

    /*g_pCreator = createSCPSCreator();
    pStartUpScene = g_pCreator->createComponent(ecWidgetType::Scene, "scene-startup", nullptr, nullptr);*/

    /*if (!pStartUpScene)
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
    }*/

    for (const auto& entry : SCPSSceneFactory) {
        SCPSSceneList _type = entry.first;
        WidgetBase* _scene = entry.second();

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
    /*pStartUpScene->show();*/
    /*pListSceneSCPS->setCurrentWidget(pStartUpScene->toWidgetInterface());*/
    switchToScene(SCPSSceneList::SCPSStartup);
}

void SCPSAppController::switchToScene(const SCPSSceneList& _typeScene)
{
    auto it = m_scenesMap.find(_typeScene);
    if (it != m_scenesMap.end()) {
        pListSceneSCPS->setCurrentWidget(it->second->toWidgetInterface());
    }
    else {
        qDebug() << "Screen does not exist for SceneType:" << static_cast<int>(_typeScene);
    }
}


void SCPSAppController::onStartUpSceneFinished()
{
    pListSceneSCPS->setCurrentWidget(pStartUpScene->toWidgetInterface());
}

void SCPSAppController::onFinalize()
{
    SCPS_FREE_MEMORY(pStartUpScene)
}
