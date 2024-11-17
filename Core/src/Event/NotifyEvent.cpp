#include <Event/NotifyEvent.h>

NotifyEvent::NotifyEvent(const ecSCPSScene& _sceneId, const ecNotifyType& _notifyType, const int& _arg1) :
	EventBase("", ecEventType::Notify),
	m_sceneId(_sceneId),
	m_notifyType(_notifyType),
	m_arg1(_arg1)
{

}
