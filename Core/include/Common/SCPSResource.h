#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

class SCPSResource
{
public:
    virtual ~SCPSResource();
    static SCPSResource* getInstance();

    std::string getImagePath(const ecWidgetType& _type, const std::string& _id);
    std::string getCSSPath(const ecWidgetType& _type, const std::string& _id);
    std::string getQSSPath(const ecWidgetType& _type, const std::string& _id);

private:
    static SCPSResource() = default;
    static SCPSResource* m_pInstance;
};
