#pragma once
#include<pch.h>

class WidgetBase;
class SCPSFrame : public QWidget, public WidgetBase
{
public:
    SCPSFrame(QWidget* _parent=nullptr, WidgetBase* _ref=nullptr, const std::string& _id="");
    virtual ~SCPSFrame() = default;

    virtual bool onInitialize(const std::string &) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
};
