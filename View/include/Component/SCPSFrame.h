#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>

class SCPSFrame : public QFrame, public WidgetBase
{
public:
    SCPSFrame(QWidget* _parent=nullptr, WidgetBase* _ref=nullptr, const std::string& _id="");
    virtual ~SCPSFrame() = default;

    virtual bool onInitialize(const std::string &) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
protected:
    void mousePressEvent(QMouseEvent *e) override;
};
