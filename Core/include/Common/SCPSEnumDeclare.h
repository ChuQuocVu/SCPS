#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

class SCPSEnumDeclare
{
public:
    virtual ~SCPSEnumDeclare() = default;
    static SCPSEnumDeclare* getInstance();

public:
    bool onInitialize();
//    bool initializeSceneId();
//    bool initializeMethodId();
    bool initializeWidgetType();

//    std::string convertToSceneString(const ecSceneId& _sceneId);
//    ecSceneId convertToSceneId(std::string _sceneString);

//    std::string convertToMethodString(const ecMethodId& _methodId);
//    ecMethodId convertToMethodId(const std::string& _methodString);

    std::string convertToWidgetTypeString(const ecWidgetType& _type);
    ecWidgetType convertToWidgetType(const std::string& _widgetTypeStr);

protected:
//    std::unordered_map<ecSceneId, std::string> m_mapSceneString;
//    std::unordered_map<std::string, ecSceneId> m_mapSceneId;

//    std::unordered_map<ecMethodId, std::string> m_mapMethodString;
//    std::unordered_map<std::string, ecMethodId> m_mapMethodId;

    std::unordered_map<ecWidgetType, std::string> m_mapWidgetTypeString;
    std::unordered_map<std::string, ecWidgetType> m_mapWidgetType;

private:
    static SCPSEnumDeclare* m_pInstance;
    SCPSEnumDeclare();
};
