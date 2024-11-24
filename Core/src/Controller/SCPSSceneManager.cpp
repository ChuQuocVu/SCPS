#include <Controller/SCPSSceneManager.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSLogger.h>
#include <Common/SCPSShareData.h>
#include <Component/SCPSScene.h>

SCPSSceneManager* SCPSSceneManager::m_pInstance = nullptr;

SCPSSceneManager* SCPSSceneManager::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new SCPSSceneManager();
	}

	return m_pInstance;
}

SCPSSceneManager::SCPSSceneManager() :
	m_currentScene(ecSCPSScene::None),
	m_sceneMap(std::unordered_map<ecSCPSScene, WidgetBase *>())
{

}

bool SCPSSceneManager::onInitialize()
{
	m_pSceneMonitor = new QStackedWidget();
	if (!m_pSceneMonitor)
	{
		LOG_ERROR("Cannot create SceneMonitor!");
		return false;
	}

	return true;
}

void SCPSSceneManager::onFinalize()
{

}

std::unordered_map<ecSCPSScene, WidgetBase*> SCPSSceneManager::getSceneMap()
{
	return m_sceneMap;
}

WidgetBase* SCPSSceneManager::getScene(const ecSCPSScene& _sceneId)
{
	WidgetBase* pScene = nullptr;
	if (m_sceneMap[_sceneId])
	{
		pScene = m_sceneMap[_sceneId];
	}
	else
	{
		std::string msg = "Cannot find Scene with type: " + SCPSEnumDeclare::getInstance()->convertToSceneString(_sceneId) + " in SceneMap!";
		LOG_WARNING(msg);
	}

	return pScene;
}

void SCPSSceneManager::addScene(WidgetBase* _pScene)
{
	SCPSScene* pScene = dynamic_cast<SCPSScene*>(_pScene);
	
	// Add new Scene into SceneMonitor
	m_pSceneMonitor->addWidget(pScene);
	// Add new Scene mapping into SceneMap
	m_sceneMap.emplace(pScene->getSceneId(), pScene);
}

bool SCPSSceneManager::startScene(const ecSCPSScene& _sceneId)
{
	return true;
}

void SCPSSceneManager::endScene(const ecSCPSScene& _sceneId)
{

}

void SCPSSceneManager::displayScene(const ecSCPSScene& _sceneId)
{
	if (m_pSceneMonitor)
	{
		QWidget* pScene = m_sceneMap[_sceneId]->toWidgetInterface();
		m_pSceneMonitor->setCurrentWidget(pScene);
	}
	else
	{
		LOG_ERROR("SceneMonitor is NULL or Invalid");
	}
}

void SCPSSceneManager::switchToScene(const ecSCPSScene& _sceneId)
{
	if (m_currentScene != _sceneId)
	{
		// End previous Scene
		this->endScene(m_currentScene);

		// Start current scene
		if (this->startScene(_sceneId))
		{
			// Display current Scene
			this->displayScene(_sceneId);
			m_currentScene = _sceneId;
		}
		else
		{
			std::string msg = "Failed to start Scene: " + SCPSEnumDeclare::getInstance()->convertToSceneString(_sceneId);
			LOG_ERROR(msg);
		}
	}
}

void SCPSSceneManager::show()
{
	m_pSceneMonitor->show();
}