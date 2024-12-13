#pragma once
#include<Interface/WidgetBase.h>
#include<Event/SCPSEventReceiver.h>

enum class ecSceneState
{
    None = -1,

    // SignUp Scene
    SignUp_DEFAULT,

    // Verify Scene
    VERIFY_DEFAULT,
    VERIFY_TIME_EXPIRED,
    VERIFY_INVALID_OTP,

    MAX
};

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
    virtual bool processNotifyEvent(const ecNotifyType&, const ecSCPSScene&, const int& _arg1=DWORD_MAX);
    virtual void changeToState(const ecSceneState&);
    virtual ecSceneState getState();

private:
    std::string getChildIdByBitMaskIndex(const ecSCPSScene&, const int&);
    ecSCPSScene m_sceneId;
    ecSceneState m_state{ ecSceneState::VERIFY_DEFAULT };
};
