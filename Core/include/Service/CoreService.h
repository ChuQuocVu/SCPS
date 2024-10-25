#pragma once
#include<Service/Interface/ServiceBase.h>

class SCPSCoreService : public ServiceBase
{
public:
    SCPSCoreService();
    virtual ~SCPSCoreService() = default;
    virtual bool onInitialize() override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;
    virtual void dispatchEvent(EventBase* _event) override;

protected:
    virtual	void dispatchMethodEvent(MethodEvent* _methodEvent) override;
};
