#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>

class SCPSLabel : public QLabel, public WidgetBase
{
public:
    SCPSLabel(QWidget* _parent=nullptr, WidgetBase* _ref=nullptr, const std::string& _id="");
    virtual ~SCPSLabel() = default;

    virtual bool onInitialize(const std::string &) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;

protected:
    void mousePressEvent(QMouseEvent* event) override;
};
