#include <SearchService.h>
#include <Event/SCPSEventHandler.h>
#include <Event/MethodEvent.h>
#include <Event/NotifyEvent.h>
#include <Factory/Creator.h>
#include <Controller/SCPSMethod.h>
#include <SCPSSearchType.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSShareData.h>
#include <SCPSControl/SearchControl.h>

SearchService::SearchService() : ServiceBase()
{
    m_pSearchControl = nullptr;
    m_serviceId = ecServiceId::Search;
}

bool SearchService::onInitialize()
{
    // Init Control
    if (!m_pSearchControl)
    {
        m_pSearchControl = new SearchControl();
        if (!m_pSearchControl)
        {
            LOG_INFO("Failed to create SceneControl!");
            return false;
        }
    }

    if (!m_pSearchControl->onInitialize())
    {
        LOG_INFO("Failed to init SceneControl!");
        return false;
    }

    return true;
}

void SearchService::onFinalize()
{
    if (!SCPSEventHandler::getInstance()->removeReceiver(this))
    {
        LOG_ERROR("Failed to unregister Screen from receiver list!");
    }

    if (m_pSearchControl)
    {
        SCPS_FREE_MEMORY(m_pSearchControl);
    }
}

void SearchService::onUpdate()
{
    // Nothing to do at this moment
}

bool SearchService::action(const int& _actionID, const int& _arg1)
{
    bool bRtn = true;

    ecSearchActionID actionID = static_cast<ecSearchActionID>(_actionID);
    switch (actionID)
    {
    case ecSearchActionID::Search_Account_By_PhoneNumber:
    {
        // Get SignIn information user input
        stSignInInfo signInInfo = SharedData::getInstance()->getSignInInfomation();
        // Call to SceneControl
        bRtn = m_pSearchControl->searchAccountByPhone(signInInfo.mPhoneNumber);
        break;
    }

    case ecSearchActionID::Update_New_Account_Into_Table:
    {
        stSignUpInfo signUpInfo = SharedData::getInstance()->getSignUpInfomation();
        bRtn = m_pSearchControl->updateNewAccount(signUpInfo);
        break;
    }
    case ecSearchActionID::Update_New_Name_Into_Accout:
    {
        stQueryAccountInfo accInfor = SharedData::getInstance()->getQueryAccountInfo();
        bRtn = m_pSearchControl->UpdateNameToAccount(accInfor.mAccountId);
        break;
    }
    case ecSearchActionID::Update_New_PassWord_Into_Account:
    {
        stQueryAccountInfo accInfor = SharedData::getInstance()->getQueryAccountInfo();
        bRtn = m_pSearchControl->UpdatePassWordtoAccount(accInfor.mAccountId);
        break;
    }
    case ecSearchActionID::Search_OTP_By_Phone:
    {
        stSignUpInfo phoneNumber = SharedData::getInstance()->getSignUpInfomation();
        bRtn = m_pSearchControl->SearchOTPbyPhone(phoneNumber.mPhoneNumber);
        break;
    }
    case ecSearchActionID::Search_OTP_By_Phone_For_ForgotPass:
    {
        stPhoneForgotInfor phoneNumber = SharedData::getInstance()->getPhoneNumberForgot();
        bRtn = m_pSearchControl->SearchOTPbyPhone(phoneNumber.mPhoneNumber);
        break;
    }
    default:
        break;
    }

    return bRtn;
}

void SearchService::dispatchEvent(EventBase* _event)
{
    
}
