#include<Factory/Creator.h>
#include<Component/SCPSScene.h>
#include<Component/SCPSFrame.h>
#include<Component/SCPSLabel.h>
#include<Component/SCPSButton.h>

SCPSCreator *g_pCreator = nullptr;

SCPSCreator *createSCPSCreator()
{
    if (!g_pCreator)
    {
        g_pCreator = new SCPSCreator();
    }
    return g_pCreator;
}

void destroySCPSCreator()
{
    SCPS_FREE_MEMORY(g_pCreator)
}

WidgetBase* SCPSCreator::createComponent(const ecWidgetType & _type, const std::string & _id, QWidget * _parent, WidgetBase * _ref)
{
    WidgetBase *component = nullptr;
    if ((!_parent && _type != ecWidgetType::Scene) || ecWidgetType::None == _type)
    {
        qDebug() << "Parent widget is null or Component type is None!";
        return component;
    }

    switch (_type)
    {
    case ecWidgetType::Button:
        component = new SCPSButton(_parent, _ref, _id);
        break;
    case ecWidgetType::Label:
        component = new SCPSLabel(_parent, _ref, _id);
        break;
    case ecWidgetType::Frame:
        component = new SCPSFrame(_parent, _ref, _id);
        break;
    case ecWidgetType::Scene:
        component = new SCPSScene(_parent, _ref, _id);
        break;
    case ecWidgetType::List:
        // Implement create ModBusListView here...
        break;
    default:
        qDebug() << "Invalid component type!";
        break;
    }

    return component;
}

void SCPSCreator::destroyComponent(WidgetBase * _widget)
{
    SCPS_FREE_MEMORY(_widget)
}
