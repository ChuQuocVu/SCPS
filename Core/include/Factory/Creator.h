#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>
#include<Common/SCPSDef.h>
#include<Service/Interface/ServiceBase.h>

class SCPSCreator
{
public:
    SCPSCreator() = default;
    virtual ~SCPSCreator() = default;

    virtual WidgetBase *createComponent(const ecWidgetType &, const std::string &, QWidget *, WidgetBase*);
    virtual void destroyComponent(WidgetBase *);

    virtual bool createService();
    virtual bool addServicePtr(ServiceBase* _service);
    virtual ServiceBase* getServicePtr(const ecServiceId& _serviceType);
    virtual bool initService();
};

extern std::unordered_map<ecServiceId, ServiceBase*> g_servicePtrList;
extern SCPSCreator* g_pCreator;
extern SCPSCreator* createSCPSCreator();
extern void destroySCPSCreator();
