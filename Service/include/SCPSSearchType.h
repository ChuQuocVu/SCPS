#pragma once
#include <pch.h>

enum class ecSearchActionID
{
	None,
	Search_Account_By_PhoneNumber,
	Update_New_Account_Into_Table,
	Update_New_Name_Into_Accout,
	Update_New_PassWord_Into_Account,
	Update_New_Booking_Record,
	Search_OTP_By_Phone,
	Search_OTP_By_Phone_For_ForgotPass,
	Max
};