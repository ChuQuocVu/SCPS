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

enum class ecTransitionSubType
{
	None = -1,
	Transition_Forward,			// Transition Next to another scene through normal click
	Transition_Forward_Force,	// Transition Next to another scene through an force event

	MAX
};

class SCPS_API TransitionEvent : public EventBase
{
public:
	TransitionEvent(const ecSCPSScene&, const ecTransitionType&, const ecTransitionSubType& _subType=ecTransitionSubType::None);
	virtual ~TransitionEvent() = default;

public:
	ecSCPSScene m_currentSceneId{ ecSCPSScene::None };
	ecTransitionType m_transitionType{ ecTransitionType::None };
	ecTransitionSubType m_transitionSubType{ ecTransitionSubType::None };
};