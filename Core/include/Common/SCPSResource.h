#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

class SCPSResource
{
public:
    virtual ~SCPSResource();
    static SCPSResource* getInstance();

    void getImagePath(const ecWidgetType& _type, const std::string& _id, std::string* _stateArr);
    std::string getCSSPath(const ecWidgetType& _type, const std::string& _id);
    std::string getQSSPath(const ecWidgetType& _type, const std::string& _id);

private:
    SCPSResource() = default;
    static SCPSResource* m_pInstance;
};
