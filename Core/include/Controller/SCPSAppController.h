#pragma once

#include<pch.h>
#include<Common/SCPSDef.h>

class SCPSScene;
class WidgetBase;
class SCPS_API SCPSAppController : public QObject
{
	Q_OBJECT
public:
	SCPSAppController(QStackedWidget* stackedWidget);
    ~SCPSAppController() = default;
    bool onInitialize();
	void run();
    void onFinalize();
	void switchToScene(const SCPSSceneList&);
public slots:
	void onStartUpSceneFinished();
private:
	QStackedWidget* pListSceneSCPS;
    WidgetBase* pStartUpScene;
	std::unordered_map<SCPSSceneList, WidgetBase*> m_scenesMap;
	std::unordered_map<SCPSSceneList, std::function<WidgetBase* ()>> SCPSSceneFactory;
	void registerScenes();
};
