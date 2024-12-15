#pragma once
#include <pch.h>

enum class ecSceneActionID
{
    None = -1,
    Scene_SignIn_Button_Pressed,
    Scene_SignUp_Button_Pressed,
    Scene_Button_Next_Forgot_PassWord,
    Scene_Button_Save_Reset_PassWord,
    Scene_Verify_Label_Resend_Pressed,
    Scene_Verify_Forgot_Pass_Label_Resend_Pressed,
    Scene_Verify_Button_Exit_Pressed,
    Scene_Verify_Button_Resend_Pressed,
    Scene_Verify_Button_Submit_Pressed,
    Scene_Verify_Forgot_Pass_Button_Submit_Pressed,
    Scene_Button_Navigation_Home,
    Scene_Button_Navigation_Notifications,
    Scene_Button_Navigation_Profile,
    Scene_Button_Personal_Information,
    Scene_Home_MyBooking_Pressed,
    Scene_Home_Invoice_Pressed,
    Scene_Button_Save_EditName,
    Scene_Button_Save_EditPhone,
    Scene_EditPass_Button_ChangePass,
    Scene_New_Booking_Button_Button_Pressed,
    MAX
};
