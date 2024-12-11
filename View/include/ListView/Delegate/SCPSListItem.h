#pragma once
#include<pch.h>
#include<Component/SCPSFrame.h>

class SCPSListItem : public SCPSFrame
{
    Q_OBJECT
public:
    SCPSListItem(QWidget* parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
    virtual ~SCPSListItem() = default;
    virtual bool onInitialize(const std::string&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
};
