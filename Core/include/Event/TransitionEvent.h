#pragma once
#include <pch.h>
#include <Event/EventBase.h>
#include <Common/SCPSDef.h>

class SCPS_API TransitionEvent : public EventBase
{
public:
	TransitionEvent(const ecSCPSScene&, const ecSCPSScene&);
	virtual ~TransitionEvent() = default;

private:
	ecSCPSScene m_preSceneId{ ecSCPSScene::None };
	ecSCPSScene m_currentSceneId{ ecSCPSScene::None };
};