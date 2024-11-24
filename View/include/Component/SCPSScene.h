#pragma once
#include<Interface/WidgetBase.h>
#include<Event/SCPSEventReceiver.h>

enum class ecNotifyType;
class SCPSScene : public QWidget, public WidgetBase, public SCPSEventReceiver 
{
public:
    SCPSScene(QWidget* _parent=nullptr, WidgetBase* _ref=nullptr, const std::string& _id="");
    virtual ~SCPSScene() = default;

    virtual bool onInitialize(const std::string &) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;

public:
    virtual ecSCPSScene getSceneId();
    virtual void dispatchEvent(EventBase*) override;
    virtual bool processNotifyEvent(const ecNotifyType&, const ecSCPSScene&);

private:
    std::string getChildIdByBitMaskIndex(const ecSCPSScene&, const int&);
    ecSCPSScene m_sceneId;
};
