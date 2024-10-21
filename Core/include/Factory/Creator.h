#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>
#include<Common/SCPSDef.h>

class SCPSCreator
{
public:
    SCPSCreator() = default;
    virtual ~SCPSCreator() = default;

    virtual WidgetBase *createComponent(const ecComponentType &, const std::string &, QWidget *, WidgetBase*);
    virtual void destroyComponent(WidgetBase *);
};

extern SCPSCreator* g_pCreator;
extern SCPSCreator* createSCPSCreator();
extern void destroySCPSCreator();
