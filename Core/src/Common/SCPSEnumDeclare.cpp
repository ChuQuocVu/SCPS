#include<Common/SCPSEnumDeclare.h>

SCPSEnumDeclare* SCPSEnumDeclare::m_pInstance = nullptr;

SCPSEnumDeclare::SCPSEnumDeclare()
{

}

SCPSEnumDeclare* SCPSEnumDeclare::getInstance()
{
    if (!m_pInstance)
    {
        m_pInstance = new SCPSEnumDeclare();
    }
    return m_pInstance;
}

bool SCPSEnumDeclare::onInitialize()
{
//    if (!initializeSceneId())
//    {
//        MODBUSLOG_ERROR ("Failed to init SceneId's map!");
//        return false;
//    }

//    if (!initializeMethodId())
//    {
//        MODBUSLOG_ERROR ("Failed to init MethodId's map!");
//        return false;
//    }

    if (!initializeWidgetType())
    {
        qDebug() << "Failed to init ComponentType's map!";
        return false;
    }

    return true;
}

//bool SCPSEnumDeclare::initializeMethodId()
//{
//    for (int i = (int)ecMethodId::None; i <= (int)ecMethodId::MAX; i++)
//    {
//        ecMethodId methodId = static_cast<ecMethodId>(i);
//        switch (methodId)
//        {
//        case ecMethodId::None:
//            m_mapMethodId.emplace("ecMethodId_None", methodId);
//            m_mapMethodString.emplace(methodId, "ecMethodId_None");
//            break;
//        case ecMethodId::System_Quit:
//            m_mapMethodId.emplace("ecMethodId_System_Quit", methodId);
//            m_mapMethodString.emplace(methodId, "ecMethodId_System_Quit");
//            break;
//        case ecMethodId::Read_VoltAmpeValue:
//            m_mapMethodId.emplace("ecMethodId_Read_VoltAmpeValue", methodId);
//            m_mapMethodString.emplace(methodId, "ecMethodId_Read_VoltAmpeValue");
//            break;
//        case ecMethodId::Read_RegisterAddress:
//            m_mapMethodId.emplace("ecMethodId_Read_RegisterAddress", methodId);
//            m_mapMethodString.emplace(methodId, "ecMethodId_Read_RegisterAddress");
//            break;
//        case ecMethodId::Read_RegisterName:
//            m_mapMethodId.emplace("ecMethodId_Read_RegisterName", methodId);
//            m_mapMethodString.emplace(methodId, "ecMethodId_Read_RegisterName");
//            break;
//        default:
//            m_mapMethodId.emplace("ecMethodId_MAX", methodId);
//            m_mapMethodString.emplace(methodId, "ecMethodId_MAX");
//            break;
//        }
//    }

//    return true;
//}

//bool SCPSEnumDeclare::initializeSceneId()
//{
//    for (int i = (int)ecSceneId::None; i < (int)ecSceneId::MAX; i++)
//    {
//        ecSceneId sceneId = static_cast<ecSceneId>(i);
//        switch (sceneId)
//        {
//        case ecSceneId::None:
//            m_mapSceneId.emplace("SceneId_None", sceneId);
//            m_mapSceneString.emplace(sceneId, "SceneId_None");
//            break;
//        case ecSceneId::Window_Main:
//            m_mapSceneId.emplace("SceneId_Window_Main", sceneId);
//            m_mapSceneString.emplace(sceneId, "SceneId_Window_Main");
//            break;
//        case ecSceneId::Window_TCP:
//            m_mapSceneId.emplace("SceneId_Window_TCP", sceneId);
//            m_mapSceneString.emplace(sceneId, "SceneId_Window_TCP");
//            break;
//        case ecSceneId::Window_Serial:
//            m_mapSceneId.emplace("SceneId_Window_Serial", sceneId);
//            m_mapSceneString.emplace(sceneId, "SceneId_Window_Serial");
//            break;
//        default:
//            m_mapSceneId.emplace("SceneId_MAX", sceneId);
//            m_mapSceneString.emplace(sceneId, "SceneId_MAX");
//            break;
//        }
//    }
//    return true;
//}

bool SCPSEnumDeclare::initializeComponentType()
{
    for (int i = (int)ecWidgetType::None; i < (int)ecWidgetType::MAX; i++)
    {
        ecWidgetType type = static_cast<ecWidgetType>(i);
        switch (type)
        {
        case ecWidgetType::None:
            m_mapWidgetTypeString.emplace(type, "None");
            m_mapWidgetType.emplace("None", type);
            break;
        case ecWidgetType::Button:
            m_mapWidgetTypeString.emplace(type, "Button");
            m_mapWidgetType.emplace("Button", type);
            break;
        case ecWidgetType::Label:
            m_mapWidgetTypeString.emplace(type, "Label");
            m_mapWidgetType.emplace("Label", type);
            break;
//        case ecWidgetType::TextField:
//            m_mapWidgetTypeString.emplace(type, "TextField");
//            m_mapWidgetType.emplace("TextField", type);
//            break;
        case ecWidgetType::Frame:
            m_mapWidgetTypeString.emplace(type, "Frame");
            m_mapWidgetType.emplace("Frame", type);
            break;
        case ecWidgetType::Scene:
            m_mapWidgetTypeString.emplace(type, "Scene");
            m_mapWidgetType.emplace("Scene", type);
            break;
        case ecWidgetType::List:
            m_mapWidgetTypeString.emplace(type, "List");
            m_mapWidgetType.emplace("List", type);
            break;
        case ecWidgetType::MAX:
            m_mapWidgetTypeString.emplace(type, "MAX");
            m_mapWidgetType.emplace("MAX", type);
            break;
        default:
            break;
        }
    }
    return true;
}

//std::string SCPSEnumDeclare::convertToSceneString(const ecSceneId& _sceneId)
//{
//    auto iter = m_mapSceneString.find(_sceneId);

//    if (m_mapSceneString.end() != iter)
//    {
//        return (*iter).second;
//    }

//    MODBUSLOG_ERROR ("SceneId is invalid!");
//    return "";
//}

//ecSceneId SCPSEnumDeclare::convertToSceneId(std::string _sceneString)
//{
//    auto iter = m_mapSceneId.find(_sceneString);

//    if (m_mapSceneId.end() != iter)
//    {
//        return (*iter).second;
//    }

//    MODBUSLOG_ERROR ("SceneString is invalid!");
//    return ecSceneId::None;

//}

//std::string SCPSEnumDeclare::convertToMethodString(const ecMethodId& _methodId)
//{
//    auto iter = m_mapMethodString.find(_methodId);

//    if (m_mapMethodString.end() != iter)
//    {
//        return (*iter).second;
//    }

//    MODBUSLOG_ERROR ("MethodId is invalid!");
//    return "";
//}

//ecMethodId SCPSEnumDeclare::convertToMethodId(const std::string& _methodString)
//{
//    auto iter = m_mapMethodId.find(_methodString);

//    if (m_mapMethodId.end() != iter)
//    {
//        return (*iter).second;
//    }

//    MODBUSLOG_ERROR ("MethodString is invalid!");
//    return ecMethodId::None;
//}


std::string SCPSEnumDeclare::convertToWidgetTypeString(const ecWidgetType& _type)
{
    auto iter = m_mapWidgetTypeString.find(_type);

    if (m_mapWidgetTypeString.end() != iter)
    {
        return (*iter).second;
    }

    qDebug() << "ComponentType is invalid!";
    return "";
}

ecWidgetType SCPSEnumDeclare::convertToWidgetType(const std::string& _componentTypeStr)
{
    auto iter = m_mapWidgetType.find(_componentTypeStr);

    if (m_mapWidgetType.end() != iter)
    {
        return (*iter).second;
    }

    qDebug() << "ComponentType string is invalid!";
    return ecWidgetType::None;
}
