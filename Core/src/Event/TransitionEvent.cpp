#include <Event/TransitionEvent.h>

TransitionEvent::TransitionEvent(const ecSCPSScene& _currentSceneId, const ecTransitionType& _transitionType, const ecTransitionSubType& _subType) :
	EventBase("", ecEventType::Transition),
	m_currentSceneId(_currentSceneId),
	m_transitionType(_transitionType),
	m_transitionSubType(_subType)
{

}