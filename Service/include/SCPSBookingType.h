#pragma once
#include <pch.h>

enum class ecBookingActionID
{
	None,
	Booking_Add_New_Car,
	Booking_Remove_Car,
	My_Booking_Check_In,
	My_Booking_Check_Out,
	Booking_Load_List_Item,
	Mycar_Load_Vehicle_Update,
	Refresh_Booking_Record_List,
	Refresh_Invoice_List,
	Max
};