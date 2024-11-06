#include<Event/MethodEvent.h>

MethodEvent::MethodEvent(const ecMethodId &_id,WidgetBase*_object, const std::string &_objectName, const std::string &_keyword, const int &_arg1, const int &_arg2) :
    EventBase("", ecEventType::Method),
    m_methodId(_id),
    m_object(_object),
    m_objectName(_objectName),
    m_keyWord(_keyword),
    m_arg1(_arg1),
    m_arg2(_arg2)
{

}
