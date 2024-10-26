#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>

class SCPSButton : public QPushButton, public WidgetBase
{
public:
    SCPSButton(QWidget* _parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
    virtual ~SCPSButton() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;

protected:
    void mousePressEvent(QMouseEvent *e) override;
};
