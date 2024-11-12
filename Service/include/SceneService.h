#pragma once
#include<Interface/ServiceBase.h>

class SceneControl;
class SceneService : public ServiceBase
{
public:
    SceneService();
    virtual ~SceneService() = default;
    virtual bool onInitialize() override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;
    virtual bool action(const int& _actionID, const int& _arg1 = -1) override;
    virtual void dispatchEvent(EventBase* _event) override;
private:
    SceneControl* m_pSceneControl;
};
