#pragma once
#include<Interface/WidgetBase.h>

class SCPSScene : public QWidget, public WidgetBase
{
public:
    SCPSScene(QWidget* _parent=nullptr, WidgetBase* _ref=nullptr, const std::string& _id="");
    virtual ~SCPSScene() = default;

    virtual bool onInitialize(const std::string &) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
};
