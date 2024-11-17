#pragma once
#include <Event/EventBase.h>
#include <Common/SCPSDef.h>

enum class ecNotifyType
{
	None,
	Notify_Invalid_Information,
	MAX
};

enum eSignUpInvalid
{
	TEXTFILED_SIGNUP_PHONE_NUMBER = 0,
	TEXTFILED_SIGNUP_PASSWORD,
	TEXTFILED_SIGNUP_CONFIRM_PASSWORD,
	TEXTFILED_SIGNUP_FULL_NAME
};

class WidgetBase;
class NotifyEvent : public EventBase
{
public:
	NotifyEvent(const ecSCPSScene& _sceneId, const ecNotifyType& _notifyType, const int& _arg1=DWORD_MAX);
	virtual ~NotifyEvent() = default;

public:
	ecSCPSScene m_sceneId;
	ecNotifyType m_notifyType;
	// Arg1 is a bitmask that can choose action to UI
	int m_arg1;
};