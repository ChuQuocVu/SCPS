#pragma once
#include <Event/EventBase.h>
#include <Common/SCPSDef.h>

enum class ecNotifyType
{
	None,

	// Information Notify
	Notify_Invalid_Information,
	Notify_All_Valid_Information,

	// Time Notify
	Notify_Time_Expired,
	
	// Update List
	Notify_Update_List,

	MAX
};

enum eNotifySubType
{
	None = 0,
	NotifySubType_Data_Exist,
	NotifySubType_List_Add_New,
	NotifySubType_List_Remove,
	NotifySubType_List_Clear,
	NotifySubType_List_Refresh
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
