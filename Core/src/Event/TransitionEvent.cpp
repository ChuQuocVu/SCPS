#include <Event/TransitionEvent.h>

TransitionEvent::TransitionEvent(const ecSCPSScene& _preSceneId, const ecSCPSScene& _currentSceneId) :
	EventBase("", ecEventType::Transition),
	m_preSceneId(_preSceneId),
	m_currentSceneId(_currentSceneId)
{

}