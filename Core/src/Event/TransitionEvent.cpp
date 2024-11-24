#include <Event/TransitionEvent.h>

TransitionEvent::TransitionEvent(const ecSCPSScene& _currentSceneId, const ecTransitionType& _transitionType) :
	EventBase("", ecEventType::Transition),
	m_currentSceneId(_currentSceneId),
	m_transitionType(_transitionType)
{

}