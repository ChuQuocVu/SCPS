#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>

class WidgetBase;
class SCPS_API SCPSSceneManager
{
public:
	virtual ~SCPSSceneManager() = default;
	static SCPSSceneManager* getInstance();
	virtual bool onInitialize();
	virtual void onUpdate();
	virtual void onFinalize();

	std::unordered_map<ecSCPSScene, WidgetBase*> getSceneMap(); // Get SceneMap
	WidgetBase* getScene(const ecSCPSScene&);					// Get Scene by SceneId
	virtual void addScene(WidgetBase*);							// Add Scene into SceneMap
	virtual void pushSceneToStack(const ecSCPSScene&);			// Handle whenever move to new scene
	virtual bool startScene(const ecSCPSScene&);				// Start init all things Scene need before display
	virtual void endScene(const ecSCPSScene&);					// End process of previous Scene before switch to new Scene
	virtual void displayScene(const ecSCPSScene&);				// Display new Scene onto Window
	virtual void switchToScene(const ecSCPSScene&);				// Switch to new Scene
	virtual void show();										// Start to show SceneMonitor
	virtual void pushCurrentSceneToStack(const ecSCPSScene&);
	virtual ecSCPSScene getTopSceneStack();						// Get top scene in stack
	virtual void clearSceneStack(const ecSCPSScene& _sceneId = ecSCPSScene::None); // Clear all scene in SceneStack

private:
	SCPSSceneManager();
	static SCPSSceneManager* m_pInstance;

private:
    QStackedWidget* m_pSceneMonitor;
    ecSCPSScene m_currentScene;
    std::unordered_map<ecSCPSScene, WidgetBase *> m_sceneMap;
	std::stack<ecSCPSScene> m_sceneStack;
};