#include<Common/SCPSResource.h>
#include<Common/SCPSEnumDeclare.h>

SCPSResource* SCPSResource::m_pInstance = nullptr;

SCPSResource* SCPSResource::getInstance()
{
    if (!m_pInstance)
    {
        m_pInstance = new SCPSResource();
    }

    return m_pInstance;
}

SCPSResource::~SCPSResource()
{
    SCPS_FREE_MEMORY(m_pInstance)
}

void SCPSResource::getImagePath(const ecWidgetType &_type, const std::string &_id, std::string* _stateArr)
{
    _stateArr[DEFAULT] = RESOURCE_PREFIX + std::string("Images/") + SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(_type) + "/" + _id + ".png";
    _stateArr[PRESSED] = RESOURCE_PREFIX + std::string("Images/") + SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(_type) + "/" + _id + "-press" ".png";
    _stateArr[DISABLE] = RESOURCE_PREFIX + SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(_type) + "/" + _id + "-disable" ".png";
}

std::string SCPSResource::getCSSPath(const ecWidgetType &_type, const std::string &_id)
{
    return RESOURCE_PREFIX + std::string("StyleSheet/") +  SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(_type) + "/" + _id + ".css";
}

std::string SCPSResource::getQSSPath(const ecWidgetType &_type, const std::string &_id)
{
    return RESOURCE_PREFIX + std::string("StyleSheet/") +  SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(_type) + "/" + _id + ".qss";
}
