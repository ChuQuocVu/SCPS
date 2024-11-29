#pragma once
#include <pch.h>
#include <Event/EventBase.h>
#include <Common/SCPSDef.h>

enum class ecTransitionType
{
	None = -1,
	Transition,			// Normal Transition
	Transition_Back,	// Transition back

	MAX
};

class SCPS_API TransitionEvent : public EventBase
{
public:
	TransitionEvent(const ecSCPSScene&, const ecTransitionType&);
	virtual ~TransitionEvent() = default;

public:
	ecSCPSScene m_currentSceneId{ ecSCPSScene::None };
	ecTransitionType m_transitionType{ ecTransitionType::None };
};