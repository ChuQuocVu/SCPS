#pragma once

#include <pch.h>
#include <Common/SCPSDef.h>

class SCPSScene;
class WidgetBase;
class SCPS_API SCPSAppController : public QObject
{
    Q_OBJECT
public:
    static SCPSAppController *getInstance();
    ~SCPSAppController() = default;
    bool onInitialize();
    void run();
    void onFinalize();
    void switchToScene(const ecSCPSScene &);
    void mainLoop();

public slots:
    void onStartUpSceneFinished();

protected:
    void onUpdate();
    void onRendering();

private:
    SCPSAppController();
    static SCPSAppController *m_pInstance;
    QStackedWidget *pListSceneSCPS;
    WidgetBase *pStartUpScene;
    ecSCPSScene m_currentScene{ecSCPSScene::None};
    std::unordered_map<ecSCPSScene, WidgetBase *> m_scenesMap;
    std::unordered_map<ecSCPSScene, std::function<WidgetBase *()>> SCPSSceneFactory;
    void createScenes();
};
