#pragma once

#include <pch.h>
#include <Common/SCPSDef.h>

class SCPSScene;
class WidgetBase;
class SCPS_API SCPSAppController : public QObject
{
    Q_OBJECT
public:
    static SCPSAppController* getInstance();
    ~SCPSAppController() = default;
    bool onInitialize();
    void run();
    void onFinalize();
    void switchToScene(const SCPSSceneList &);
    void mainLoop();

public slots:
    void onStartUpSceneFinished();
    void handleLogoClick();

protected:
    void onUpdate();
    void onRendering();

private:
    SCPSAppController();
    static SCPSAppController* m_pInstance;
    QStackedWidget *pListSceneSCPS;
    std::unordered_map<SCPSSceneList, WidgetBase *> m_scenesMap;
    std::unordered_map<SCPSSceneList, std::function<WidgetBase *()>> SCPSSceneFactory;
    void createScenes();
};
