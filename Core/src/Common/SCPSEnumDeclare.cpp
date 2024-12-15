#include <Common/SCPSEnumDeclare.h>

SCPSEnumDeclare *SCPSEnumDeclare::m_pInstance = nullptr;

SCPSEnumDeclare::SCPSEnumDeclare()
{
}

SCPSEnumDeclare *SCPSEnumDeclare::getInstance()
{
    if (!m_pInstance)
    {
        m_pInstance = new SCPSEnumDeclare();
    }
    return m_pInstance;
}

bool SCPSEnumDeclare::onInitialize()
{
    if (!initializeSceneId())
    {
        LOG_ERROR("Failed to init SceneId's map!");
        return false;
    }

    if (!initializeMethodId())
    {
        LOG_ERROR("Failed to init MethodId's map!");
        return false;
    }

    if (!initializeWidgetType())
    {
        qDebug() << "Failed to init ComponentType's map!";
        return false;
    }

    return true;
}

bool SCPSEnumDeclare::initializeMethodId()
{
    for (int i = (int)ecMethodId::None; i <= (int)ecMethodId::MAX; i++)
    {
        ecMethodId methodId = static_cast<ecMethodId>(i);
        switch (methodId)
        {
        case ecMethodId::None:
            m_mapMethodId.emplace("ecMethodId_None", methodId);
            m_mapMethodString.emplace(methodId, "ecMethodId_None");
            break;
        case ecMethodId::Scene_Global_Next_Button_Pressed:
            m_mapMethodId.emplace("button-global-next", methodId);
            m_mapMethodString.emplace(methodId, "button-global-next");
            break;
        case ecMethodId::Scene_SignIn_Button_Pressed:
            m_mapMethodId.emplace("button-signin", methodId);
            m_mapMethodString.emplace(methodId, "button-signin");
            break;
        case ecMethodId::Scene_SignUp_Button_Pressed:
            m_mapMethodId.emplace("button-signup", methodId);
            m_mapMethodString.emplace(methodId, "button-signup");
            break;
        case ecMethodId::Scene_Show_PassWord:
            m_mapMethodId.emplace("show-password", methodId);
            m_mapMethodString.emplace(methodId, "show-password");
            break;
        case ecMethodId::Scene_Hide_PassWord:
            m_mapMethodId.emplace("hide-password", methodId);
            m_mapMethodString.emplace(methodId, "hide-password");
            break;
        case ecMethodId::Scene_Forgot_PassWord:
            m_mapMethodId.emplace("label-forgot-password-true", methodId);
            m_mapMethodString.emplace(methodId, "label-forgot-password-true");
            break;
        case ecMethodId::Scene_Forgot_PassWord_First:
            m_mapMethodId.emplace("label-forgot-password", methodId);
            m_mapMethodString.emplace(methodId, "label-forgot-password");
            break;
        case ecMethodId::Scene_Global_Back_Button_Pressed:
            m_mapMethodId.emplace("button-arrow-left", methodId);
            m_mapMethodString.emplace(methodId, "button-arrow-left");
            break;
        case ecMethodId::Scene_Button_Account_Profile:
            m_mapMethodId.emplace("button-account-profile", methodId);
            m_mapMethodString.emplace(methodId, "button-account-profile");
            break;
        case ecMethodId::Scene_Button_Support_Help_Profile:
            m_mapMethodId.emplace("button-support-help-profile", methodId);
            m_mapMethodString.emplace(methodId, "button-support-help-profile");
            break;
        case ecMethodId::Scene_Button_Log_Out_Profile:
            m_mapMethodId.emplace("button-log-out-profile", methodId);
            m_mapMethodString.emplace(methodId, "button-log-out-profile");
            break;
        case ecMethodId::Scene_Button_Next_Forgot_PassWord:
            m_mapMethodId.emplace("button-next", methodId);
            m_mapMethodString.emplace(methodId, "button-next");
            break;
        case ecMethodId::Scene_Button_Save_Reset_PassWord:
            m_mapMethodId.emplace("button-save", methodId);
            m_mapMethodString.emplace(methodId, "button-save");
            break;
        case ecMethodId::Scene_Button_Back_To_Login:
            m_mapMethodId.emplace("button-back-to-login", methodId);
            m_mapMethodString.emplace(methodId, "button-back-to-login");
            break;
        case ecMethodId::Scene_Verify_Label_Resend_Pressed:
            m_mapMethodId.emplace("label-resend", methodId);
            m_mapMethodString.emplace(methodId, "label-resend");
            break;
        case ecMethodId::Scene_Verify_Forgot_Pass_Label_Resend_Pressed:
            m_mapMethodId.emplace("label-resend-forgot-password", methodId);
            m_mapMethodString.emplace(methodId, "label-resend-forgot-password");
            break;
        case ecMethodId::Scene_Verify_Button_Exit:
            m_mapMethodId.emplace("button-exit-otp", methodId);
            m_mapMethodString.emplace(methodId, "button-exit-otp");
            break;
        case ecMethodId::Scene_Verify_Button_Resend:
            m_mapMethodId.emplace("button-resend", methodId);
            m_mapMethodString.emplace(methodId, "button-resend");
            break;
        case ecMethodId::Scene_Verify_Button_Submit:
            m_mapMethodId.emplace("button-submit-otp", methodId);
            m_mapMethodString.emplace(methodId, "button-submit-otp");
            break;
        case ecMethodId::Scene_Verify_Forgot_Pass_Button_Submit:
            m_mapMethodId.emplace("button-submit-otp-forgot-password", methodId);
            m_mapMethodString.emplace(methodId, "button-submit-otp-forgot-password");
            break;
        case ecMethodId::Scene_SignUp_Label_SignIn:
            m_mapMethodId.emplace("label-sign-in", methodId);
            m_mapMethodString.emplace(methodId, "label-sign-in");
            break;
        case ecMethodId::Scene_Button_Navigation_Home:
            m_mapMethodId.emplace("button-navigation-home", methodId);
            m_mapMethodString.emplace(methodId, "button-navigation-home");
            break;
        case ecMethodId::Scene_Button_Navigation_Notifications:
            m_mapMethodId.emplace("button-navigation-notifications", methodId);
            m_mapMethodString.emplace(methodId, "button-navigation-notifications");
            break;
        case ecMethodId::Scene_Button_Navigation_Profile:
            m_mapMethodId.emplace("button-navigation-profile", methodId);
            m_mapMethodString.emplace(methodId, "button-navigation-profile");
            break;
        case ecMethodId::Scene_Button_Personal_Information:
            m_mapMethodId.emplace("button-personal-information-account-options", methodId);
            m_mapMethodString.emplace(methodId, "button-personal-information-account-options");
            break;
        case ecMethodId::Scene_Button_Edit_Name:
            m_mapMethodId.emplace("icon-edit-text-field-name", methodId);
            m_mapMethodString.emplace(methodId, "icon-edit-text-field-name");
            break;
        case ecMethodId::Scene_Button_Edit_Phone:
            m_mapMethodId.emplace("icon-edit-text-field-phone-number", methodId);
            m_mapMethodString.emplace(methodId, "icon-edit-text-field-phone-number");
            break;
        case ecMethodId::Scene_Button_Save_EditName:
            m_mapMethodId.emplace("button-save-edit-name", methodId);
            m_mapMethodString.emplace(methodId, "button-save-edit-name");
            break;
        case ecMethodId::Scene_Button_Save_EditPhone:
            m_mapMethodId.emplace("button-save-edit-phone", methodId);
            m_mapMethodString.emplace(methodId, "button-save-edit-phone");
            break;
        case ecMethodId::Scene_Home_MyCar_Pressed:
            m_mapMethodId.emplace("button-my-car", methodId);
            m_mapMethodString.emplace(methodId, "button-my-car");
            break;
        case ecMethodId::Scene_Home_MyBooking_Pressed:
            m_mapMethodId.emplace("button-my-booking", methodId);
            m_mapMethodString.emplace(methodId, "button-my-booking");
            break;
        case ecMethodId::Scene_Home_Invoice_Pressed:
            m_mapMethodId.emplace("button-invoice", methodId);
            m_mapMethodString.emplace(methodId, "button-invoice");
            break;
        case ecMethodId::Scene_SignIn_Label_SignUp:
            m_mapMethodId.emplace("label-sign-up", methodId);
            m_mapMethodString.emplace(methodId, "label-sign-up");
            break;
        case ecMethodId::Scene_Account_Button_PassWord:
            m_mapMethodId.emplace("button-password-account-options", methodId);
            m_mapMethodString.emplace(methodId, "button-password-account-options");
            break;
        case ecMethodId::Scene_EditPass_Button_ChangePass:
            m_mapMethodId.emplace("button-change-password", methodId);
            m_mapMethodString.emplace(methodId, "button-change-password");
            break;
        case ecMethodId::Scene_MyCar_Button_New_Car_Pressed:
            m_mapMethodId.emplace("button-new-in-mycar", methodId);
            m_mapMethodString.emplace(methodId, "button-new-in-mycar");
            break;
        case ecMethodId::Scene_Add_New_Car_Button_Button_Pressed:
            m_mapMethodId.emplace("button-add-this-car", methodId);
            m_mapMethodString.emplace(methodId, "button-add-this-car");
            break;
        case ecMethodId::Scene_Remove_Car_Button_Button_Pressed:
            m_mapMethodId.emplace("button-my-car-remove", methodId);
            m_mapMethodString.emplace(methodId, "button-my-car-remove");
            break;
        case ecMethodId::Scene_New_Booking_Button_Button_Pressed:
            m_mapMethodId.emplace("button-my-car-booking", methodId);
            m_mapMethodString.emplace(methodId, "button-my-car-booking");
            break;
        case ecMethodId::Scene_My_Booking_Button_Check_In:
            m_mapMethodId.emplace("button-check-in", methodId);
            m_mapMethodString.emplace(methodId, "button-check-in");
            break;
        case ecMethodId::Scene_My_Booking_Button_Check_Out:
            m_mapMethodId.emplace("button-checkout", methodId);
            m_mapMethodString.emplace(methodId, "button-checkout");
            break;
        case ecMethodId::Scene_Booking_ParkingSpot_Press_A1:
            m_mapMethodId.emplace("button-rectangle-a1", methodId);
            m_mapMethodString.emplace(methodId, "button-rectangle-a1");
            break;
        case ecMethodId::Scene_Booking_ParkingSpot_Press_A2:
            m_mapMethodId.emplace("button-rectangle-a2", methodId);
            m_mapMethodString.emplace(methodId, "button-rectangle-a2");
            break;
        case ecMethodId::Scene_Booking_ParkingSpot_Press_A3:
            m_mapMethodId.emplace("button-rectangle-a3", methodId);
            m_mapMethodString.emplace(methodId, "button-rectangle-a3");
            break;
        case ecMethodId::Scene_MyCar_Label_Edit_Car:
            m_mapMethodId.emplace("label-car-edit", methodId);
            m_mapMethodString.emplace(methodId, "label-car-edit");
            break;
        case ecMethodId::Scene_Edit_Car_Save_Edit_Car:
            m_mapMethodId.emplace("button-save-edit-car", methodId);
            m_mapMethodString.emplace(methodId, "button-save-edit-car");
            break;
        case ecMethodId::Scene_Confirm_Booking_Continue:
            m_mapMethodId.emplace("button-booking-continue", methodId);
            m_mapMethodString.emplace(methodId, "button-booking-continue");
            break;
        case ecMethodId::Scene_Payment_Pay:
            m_mapMethodId.emplace("button-pay", methodId);
            m_mapMethodString.emplace(methodId, "button-pay");
            break;
        default:
            m_mapMethodId.emplace("ecMethodId_MAX", methodId);
            m_mapMethodString.emplace(methodId, "ecMethodId_MAX");
            break;
        }
    }

    return true;
}

bool SCPSEnumDeclare::initializeSceneId()
{
    for (int i = (int)ecSCPSScene::None; i < (int)ecSCPSScene::MAX; i++)
    {
        ecSCPSScene sceneId = static_cast<ecSCPSScene>(i);
        switch (sceneId)
        {
        case ecSCPSScene::None:
            m_mapSceneId.emplace("SceneId_None", sceneId);
            m_mapSceneString.emplace(sceneId, "SceneId_None");
            break;
        case ecSCPSScene::SCPSStartup:
            m_mapSceneId.emplace("scene-startup", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-startup");
            break;
        case ecSCPSScene::SCPSSignUp:
            m_mapSceneId.emplace("scene-signup", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-signup");
            break;
        case ecSCPSScene::SCPSVerify:
            m_mapSceneId.emplace("scene-verify", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-verify");
            break;
        case ecSCPSScene::SCPSSignIn:
            m_mapSceneId.emplace("scene-signin", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-signin");
            break;
        case ecSCPSScene::SCPSForgotPassWord:
            m_mapSceneId.emplace("scene-forgot-password", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-forgot-password");
            break;
        case ecSCPSScene::SCPSResetPassWord:
            m_mapSceneId.emplace("scene-reset-password", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-reset-password");
            break;
        case ecSCPSScene::SCPSHome:
            m_mapSceneId.emplace("scene-home", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-home");
            break;
        case ecSCPSScene::SCPSAddNewCar:
            m_mapSceneId.emplace("scene-add-new-car", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-add-new-car");
            break;
        case ecSCPSScene::SCPSMyCar:
            m_mapSceneId.emplace("scene-my-car", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-my-car");
            break;
        case ecSCPSScene::SCPSBooking:
            m_mapSceneId.emplace("scene-booking", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-booking");
            break;
        case ecSCPSScene::SCPSProfile:
            m_mapSceneId.emplace("scene-profile", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-profile");
            break;
        case ecSCPSScene::SCPSAccountOptions:
            m_mapSceneId.emplace("scene-account-options", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-account-options");
            break;
        case ecSCPSScene::SCPSPersonalInformation:
            m_mapSceneId.emplace("scene-personal-information", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-personal-information");
            break;
        case ecSCPSScene::SCPSEditName:
            m_mapSceneId.emplace("scene-edit-name", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-edit-name");
            break;
        case ecSCPSScene::SCPSEditPassWord:
            m_mapSceneId.emplace("scene-edit-password", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-edit-password");
            break;
        case ecSCPSScene::SCPSEditPhoneNumber:
            m_mapSceneId.emplace("scene-edit-phone-number", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-edit-phone-number");
            break;
        case ecSCPSScene::SCPSSupportAndHelp:
            m_mapSceneId.emplace("scene-support-and-help", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-support-and-help");
            break;
        case ecSCPSScene::SCPSSceneVerifyFogotPassWord:
            m_mapSceneId.emplace("scene-verify-resetpass", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-verify-resetpass");
            break;
        case ecSCPSScene::SCPSSCeneNotifications:
            m_mapSceneId.emplace("scene-notification", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-notification");
            break;
        case ecSCPSScene::SCPSSCeneMyBooking:
            m_mapSceneId.emplace("scene-my-booking", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-my-booking");
            break;
        case ecSCPSScene::SCPSSCeneInvoices:
            m_mapSceneId.emplace("scene-my-invoce", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-my-invoce");
            break;
        case ecSCPSScene::SCPSEditCar:
            m_mapSceneId.emplace("scene-edit-car", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-edit-car");
            break;
        case ecSCPSScene::SCPSConfirmBooking:
            m_mapSceneId.emplace("scene-confirm-booking", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-confirm-booking");
            break;
        case ecSCPSScene::SCPSPayment:
            m_mapSceneId.emplace("scene-payment", sceneId);
            m_mapSceneString.emplace(sceneId, "scene-payment");
            break;
        default:
            m_mapSceneId.emplace("SceneId_MAX", sceneId);
            m_mapSceneString.emplace(sceneId, "SceneId_MAX");
            break;
        }
    }
    return true;
}

bool SCPSEnumDeclare::initializeWidgetType()
{
    for (int i = (int)ecWidgetType::None; i < (int)ecWidgetType::MAX; i++)
    {
        ecWidgetType type = static_cast<ecWidgetType>(i);
        switch (type)
        {
        case ecWidgetType::None:
            m_mapWidgetTypeString.emplace(type, "None");
            m_mapWidgetType.emplace("None", type);
            break;
        case ecWidgetType::Button:
            m_mapWidgetTypeString.emplace(type, "Button");
            m_mapWidgetType.emplace("Button", type);
            break;
        case ecWidgetType::Label:
            m_mapWidgetTypeString.emplace(type, "Label");
            m_mapWidgetType.emplace("Label", type);
            break;
        case ecWidgetType::TextField:
            m_mapWidgetTypeString.emplace(type, "TextField");
            m_mapWidgetType.emplace("TextField", type);
            break;
        case ecWidgetType::Frame:
            m_mapWidgetTypeString.emplace(type, "Frame");
            m_mapWidgetType.emplace("Frame", type);
            break;
        case ecWidgetType::Scene:
            m_mapWidgetTypeString.emplace(type, "Scene");
            m_mapWidgetType.emplace("Scene", type);
            break;
        case ecWidgetType::ListView:
            m_mapWidgetTypeString.emplace(type, "ListView");
            m_mapWidgetType.emplace("ListView", type);
            break;
        case ecWidgetType::ListItem:
            m_mapWidgetTypeString.emplace(type, "ListItem");
            m_mapWidgetType.emplace("ListItem", type);
            break;
        case ecWidgetType::ListOTP:
            m_mapWidgetTypeString.emplace(type, "ListOTP");
            m_mapWidgetType.emplace("ListOTP", type);
            break;
        case ecWidgetType::ListCar:
            m_mapWidgetTypeString.emplace(type, "ListCar");
            m_mapWidgetType.emplace("ListCar", type);
            break;
        case ecWidgetType::MAX:
            m_mapWidgetTypeString.emplace(type, "MAX");
            m_mapWidgetType.emplace("MAX", type);
            break;
        default:
            break;
        }
    }
    return true;
}

std::string SCPSEnumDeclare::convertToSceneString(const ecSCPSScene &_sceneId)
{
    auto iter = m_mapSceneString.find(_sceneId);

    if (m_mapSceneString.end() != iter)
    {
        return (*iter).second;
    }

    LOG_ERROR("SceneId is invalid!");
    return "";
}

ecSCPSScene SCPSEnumDeclare::convertToSceneId(std::string _sceneString)
{
    auto iter = m_mapSceneId.find(_sceneString);

    if (m_mapSceneId.end() != iter)
    {
        return (*iter).second;
    }

    LOG_ERROR("SceneString is invalid!");
    return ecSCPSScene::None;
}

std::string SCPSEnumDeclare::convertToMethodString(const ecMethodId &_methodId)
{
    auto iter = m_mapMethodString.find(_methodId);

    if (m_mapMethodString.end() != iter)
    {
        return (*iter).second;
    }

    LOG_ERROR("MethodId is invalid!");
    return "";
}

ecMethodId SCPSEnumDeclare::convertToMethodId(const std::string &_methodString)
{
    auto iter = m_mapMethodId.find(_methodString);

    if (m_mapMethodId.end() != iter)
    {
        return (*iter).second;
    }

    LOG_ERROR("MethodString is invalid!");
    return ecMethodId::None;
}

std::string SCPSEnumDeclare::convertToWidgetTypeString(const ecWidgetType &_type)
{
    auto iter = m_mapWidgetTypeString.find(_type);

    if (m_mapWidgetTypeString.end() != iter)
    {
        return (*iter).second;
    }

    qDebug() << "ComponentType is invalid!";
    return "";
}

ecWidgetType SCPSEnumDeclare::convertToWidgetType(const std::string &_componentTypeStr)
{
    auto iter = m_mapWidgetType.find(_componentTypeStr);

    if (m_mapWidgetType.end() != iter)
    {
        return (*iter).second;
    }

    qDebug() << "ComponentType string is invalid!";
    return ecWidgetType::None;
}
