#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>
#include<Common/SCPSDef.h>
#include<Interface/ServiceBase.h>

class SCPSCore;
class SCPSDBManager;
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
    virtual void destroyService();

    virtual void createCore();
    virtual void destroyCore();

    virtual void createScenesFactory();

    virtual void createDBManager();
    virtual void destroyDBManager(SCPSDBManager*);
};

extern std::unordered_map<ecSCPSScene, std::function<WidgetBase *()>> g_sceneFactory;
extern std::unordered_map<ecServiceId, ServiceBase*> g_servicePtrList;
extern SCPSCreator* g_pCreator;
extern SCPSCore* g_pCore;
extern SCPSDBManager* g_pDBManager;
extern SCPSCreator* createSCPSCreator();
extern void destroySCPSCreator();
