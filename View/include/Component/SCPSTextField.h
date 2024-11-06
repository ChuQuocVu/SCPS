#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>

class SCPSTextField : public QLineEdit, public WidgetBase
{
public:
    SCPSTextField(QWidget* _parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
    virtual ~SCPSTextField() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
    void setType();
};
