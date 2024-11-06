#include<Common/SCPSShareData.h>
#include<Common/SCPSEnumDeclare.h>

SharedData* SharedData::m_Instance = nullptr;

SharedData* SharedData::getInstance()
{
    if (!m_Instance)
    {
        m_Instance = new SharedData();
    }

    return m_Instance;
}

ecSCPSScene SharedData::getCurrentScene()
{
    return m_currentScene;
}

void SharedData::setCurrentScene(const ecSCPSScene & _currentScene)
{
    if (_currentScene != m_currentScene)
    {
        std::string msg = "Changed current Scene to: " + SCPSEnumDeclare::getInstance()->convertToSceneString(_currentScene);
        LOG_INFO(msg);
        m_currentScene = _currentScene;
    }
}
