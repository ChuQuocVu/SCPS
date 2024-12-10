#pragma once
#include<Interface/ServiceBase.h>

class SearchControl;
class SearchService : public ServiceBase
{
public:
    SearchService();
    virtual ~SearchService() = default;
    virtual bool onInitialize() override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;
    virtual bool action(const int& _actionID, const int& _arg1 = -1) override;
    virtual void dispatchEvent(EventBase* _event) override;
private:
    SearchControl* m_pSearchControl;
};
