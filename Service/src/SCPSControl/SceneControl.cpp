#include <SCPSControl/SceneControl.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>
#include <Component/SCPSTextField.h>
#include <Event/SCPSEventHandler.h>
#include <Event/NotifyEvent.h>
#include <Event/MethodEvent.h>
#include <Event/TransitionEvent.h>
#include <Controller/SCPSSceneManager.h>
#include <SCPSSceneType.h>
#include <SCPSSearchType.h>
#include <SCPS.h>
#include <CoS.h>

bool SceneControl::onInitialize()
{
	return true;
}

void SceneControl::onFinalize()
{
}

void SceneControl::testlog()
{
	SCPSSceneManager::getInstance()->pushCurrentSceneToStack(ecSCPSScene::SCPSForgotPassWord);
}

bool SceneControl::signUp()
{
	bool bRtn = true;
	SharedData *pSharedData = SharedData::getInstance();

	// Get SignUp information from ShareData
	stSignUpInfo signUpInfo = pSharedData->getSignUpInfomation();
	/*stSignUpInfo* informationAccount = pSharedData->GetInformationAccoutByPhone(signUpInfo.mPhoneNumber);*/

	stQueryAccountInfo informationAccount = pSharedData->getQueryAccountInfo();

	// Check invalid status of signup info
	int invalidBitMask = 0;

	if (signUpInfo.mPhoneNumber.compare(informationAccount.mAccountId) == 0)
	{
		invalidBitMask |= BIT(TEXTFILED_SIGNUP_PHONE_NUMBER);
	}

	if (signUpInfo.mPhoneNumber.compare("") == 0)
	{
		invalidBitMask |= BIT(TEXTFILED_SIGNUP_PHONE_NUMBER);
	}

	if (signUpInfo.mPassWord.compare("") == 0)
	{
		invalidBitMask |= BIT(TEXTFILED_SIGNUP_PASSWORD);
	}

	if (signUpInfo.mConfirmPassWord.compare("") == 0 || signUpInfo.mConfirmPassWord.compare(signUpInfo.mPassWord) != 0)
	{
		invalidBitMask |= BIT(TEXTFILED_SIGNUP_CONFIRM_PASSWORD);
	}
	
	if (signUpInfo.mFullName.compare("") == 0)
	{
		invalidBitMask |= BIT(TEXTFILED_SIGNUP_FULL_NAME);
	}

	// If is there any invalid textfield existed
	if (invalidBitMask)
	{
		SharedData::getInstance()->setSignUpInvalidBitMask(invalidBitMask);
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSignUp, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
	}
	else
	{
		// Generate random OTP
		SCPS_Err err = Err_OK;
		QList<std::string> queryInput;
		queryInput.emplace_back(signUpInfo.mPhoneNumber);
		queryInput.emplace_back("0");;
		err = CoS::DB::requestQuery(ecTableID::DB_REQUEST_OTP, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);

		//List test otp when need
		std::string otpGen = CommonFunc::generateOTP(4);
		SharedData::getInstance()->setOTPGene(otpList);
		/*----------------------------------------------------*/

		LOG_INFO("All information is valid! Move to verified Scene!");
		SharedData::getInstance()->SetInformationAccount(signUpInfo);
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSignUp, ecNotifyType::Notify_All_Valid_Information), ecEventRun::RunNow);
		// Sync Label in Scene Verify with SignUp information
		// Notify change scene to Scene Verify
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSVerify, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
	}

	return bRtn;
}

bool SceneControl::NextButtonPressed()
{
	bool bRtn = true;
	stPhoneForgotInfor phoneNumber = SharedData::getInstance()->getPhoneNumberForgot();
	int invalidBitMask = 0;

	if (phoneNumber.mPhoneNumber.compare("") == 0)
	{
		invalidBitMask |= BIT(TEXFIELD_PHONE_NUMBER_FORGOTPW);
	}

	if (invalidBitMask)
	{
		SharedData::getInstance()->setForGotPasswordBitmask(invalidBitMask);
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSForgotPassWord, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
		LOG_INFO("Phone number is Invalid please fill it");
	}
	else
	{
		//test local
		std::string otpGen = CommonFunc::generateOTP(4);
		SharedData::getInstance()->setOTPGene(otpList);
		/*-----------------*/

		SCPS_Err err = Err_OK;
		QList<std::string> queryInput;
		queryInput.emplace_back(phoneNumber.mPhoneNumber);
		queryInput.emplace_back("0");;
		err = CoS::DB::requestQuery(ecTableID::DB_REQUEST_OTP, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);
		SharedData::getInstance()->setPhoneNumberForgot(phoneNumber);
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSceneVerifyFogotPassWord, ecTransitionType::Transition), ecEventRun::RunNow);
	}

	return bRtn;
}

bool SceneControl::SaveButtonPressed()
{
	bool bRtn = true;
	std::string newPassWord = "";
	stResetPassWordInfo resetPassInfor = SharedData::getInstance()->getResetPasswordInfor();
	stPhoneForgotInfor phoneForgot = SharedData::getInstance()->getPhoneNumberForgot();


	int invalidBitMask = 0;

	if (resetPassInfor.mNewPassWord.compare("") == 0)
	{
		invalidBitMask |= BIT(TEXTFIELD_ENTER_NEW_PASSWORD);
	}

	if (resetPassInfor.mComfirmNewPassWord.compare("") == 0 || resetPassInfor.mComfirmNewPassWord.compare(resetPassInfor.mNewPassWord) != 0)
	{
		invalidBitMask |= BIT(TEXTFIELD_ENTER_NEW_PASSWORD);
		invalidBitMask |= BIT(TEXTFIELD_CONFIRM_PASSWORD);
	}

	if (invalidBitMask)
	{
		SharedData::getInstance()->setResetPassWordBitMask(invalidBitMask);
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSResetPassWord, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
	}
	else
	{
		stChangePassWord setPasschange = stChangePassWord();
		setPasschange.mNewPassWord = resetPassInfor.mNewPassWord;
		SharedData::getInstance()->setChangePassWord(setPasschange);
		bool err = true;
		err = SCPS::Search::action((int)ecSearchActionID::Update_New_PassWord_Into_Account);
		if ((int)err == 0)
		{
			SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSResetPassWord, ecNotifyType::Notify_All_Valid_Information), ecEventRun::RunNow);
		}
	}

	return bRtn;
}
bool SceneControl::resendOTP(const int& _SceneIndex)
{
	ecSCPSScene sceneId = static_cast<ecSCPSScene>(_SceneIndex);
	switch (sceneId)
	{
	case ecSCPSScene::SCPSVerify:
	{
		stSignUpInfo signUpInfor = SharedData::getInstance()->getSignUpInfomation();
		SCPS_Err err = Err_OK;
		QList<std::string> queryInput;
		queryInput.emplace_back(signUpInfor.mPhoneNumber);
		queryInput.emplace_back("0");;
		err = CoS::DB::requestQuery(ecTableID::DB_REQUEST_OTP, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);
		break;
	}
	case ecSCPSScene::SCPSSceneVerifyFogotPassWord:
	{
		stPhoneForgotInfor phoneNumber = SharedData::getInstance()->getPhoneNumberForgot();
		SCPS_Err err = Err_OK;
		QList<std::string> queryInput;
		queryInput.emplace_back(phoneNumber.mPhoneNumber);
		queryInput.emplace_back("0");;
		err = CoS::DB::requestQuery(ecTableID::DB_REQUEST_OTP, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);
		break;
	}
	default:
		break;
	}
	LOG_INFO("OTP was resend!");
	return true;
}

void SceneControl::submitOTP()
{
	// This function just for testing

	bool err = true;
	err = SCPS::Search::action((int)ecSearchActionID::Search_OTP_By_Phone);
	//otp list local
	std::string sOtpInputed = SharedData::getInstance()->getOTPValue();
	auto otp = std::find(otpList.begin(), otpList.end(), sOtpInputed);
	/*------------------------------*/

	if ((int)err == 0)
	{
		std::string OTP_DB = SharedData::getInstance()->getDBOTP();
		if (sOtpInputed.compare(OTP_DB) == 0)
		{
			// Request register new account into databse...

			// Move back to SignIn Scene
			bool err = true;
			err = SCPS::Search::action((int)ecSearchActionID::Update_New_Account_Into_Table);

			if ((int)err == 0)
			{
				SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSignIn, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
			}
			/*SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSignIn, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);*/
			SharedData::getInstance()->setDBOTP("");
		}
		else
		{
			// If OTP is not valid, notify invalid information for Scene Verify
			SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSVerify, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
		}
	}
}

void SceneControl::submitOTPForgotPass()
{
	std::string sOtpInputed = SharedData::getInstance()->getOTPValue();

	// This function just for testing
	std::vector<std::string> sOtpGene = SharedData::getInstance()->getOTPGene();
	// If Otp is valid
	auto otp = std::find(otpList.begin(), otpList.end(), sOtpInputed);
	/*-------------------------------------------------------*/

	bool err = true;
	err = SCPS::Search::action((int)ecSearchActionID::Search_OTP_By_Phone_For_ForgotPass);

	if ((int)err == 0)
	{
		std::string OTP_DB = SharedData::getInstance()->getDBOTP();
		if (sOtpInputed.compare(OTP_DB) == 0)
		{
			SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSResetPassWord, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
			SharedData::getInstance()->setDBOTP("");
		}
		else
		{
			// If OTP is not valid, notify invalid information for Scene Verify
			SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSceneVerifyFogotPassWord, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
		}
	}
	else
	{
		LOG_ERROR("Get otp failed");
	}
}

void SceneControl::exitOTP()
{
	// Move back to SignUp Scene
	SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSignUp, ecTransitionType::Transition_Back), ecEventRun::RunNow);
}

bool SceneControl::PressedHomeNavigation()
{
	bool bRtn = true;
	SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSHome, ecTransitionType::Transition), ecEventRun::RunNow);
	return bRtn;
}

bool SceneControl::PressedNotificationsNavigation()
{
	bool bRtn = true;
	SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSCeneNotifications, ecTransitionType::Transition), ecEventRun::RunNow);
	return bRtn;
}

bool SceneControl::PressedProfileNavigation()
{
	bool bRtn = true;
	SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSProfile, ecTransitionType::Transition), ecEventRun::RunNow);
	return bRtn;
}

bool SceneControl::EditPersonalInformation()
{
	bool bRtn = true;
	SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSPersonalInformation, ecTransitionType::Transition), ecEventRun::RunNow);
	return bRtn;
}

bool SceneControl::signIn()
{
	bool bRtn = true;
	SharedData* pSharedData = SharedData::getInstance();

	// Get SignIn information from ShareData
	stSignInInfo signInInfo = pSharedData->getSignInInfomation();

	// Get SignUp information after create account to Login

	/*stSignUpInfo* signUpInfor = pSharedData->GetInformationAccoutByPhone(signInInfo.mPhoneNumber);*/

	stQueryAccountInfo signUpInfor = pSharedData->getQueryAccountInfo();

	// Check invalid status of signup info
	int invalidBitMask = 0;
	
	
	//if (signInInfo.mPhoneNumber.compare(ID_SIGNIN_ADMIN_PHONE_NUMBER) != 0 || signInInfo.mPassword.compare(ID_SIGNIN_ADMIN_PASSWORD) != 0)
	//{
	//	invalidBitMask |= BIT(TEXTFILED_SIGNIN_PHONE_NUMBER);
	//	invalidBitMask |= BIT(TEXTFILED_SIGNIN_PASSWORD);
	//}
	
	// Check account admin
	if (signInInfo.mPhoneNumber.compare("") == 0 || signInInfo.mPhoneNumber.compare(ID_SIGNIN_ADMIN_PHONE_NUMBER) != 0)
	{
		if (signInInfo.mPhoneNumber.compare("") == 0 || signInInfo.mPhoneNumber.compare(signUpInfor.mAccountId) != 0)
		{
			invalidBitMask |= BIT(TEXTFILED_SIGNIN_PHONE_NUMBER);
		}
	}

	if (signInInfo.mPassword.compare("") == 0 || signInInfo.mPassword.compare(ID_SIGNIN_ADMIN_PASSWORD) != 0)
	{
		if (signInInfo.mPassword.compare("") == 0 || signInInfo.mPassword.compare(signUpInfor.mPassWord) != 0)
		{
			invalidBitMask |= BIT(TEXTFILED_SIGNIN_PASSWORD);
		}
	}

	// If is there any invalid textfield existed
	if (invalidBitMask) 
	{
		SharedData::getInstance()->setSignInInvalidBitMask(invalidBitMask);
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSignIn, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
	}
	else
	{
		LOG_INFO("All information is valid! Move to Home Scene!");
		SharedData::getInstance()->setSignInInformation(signInInfo);
		// Load all List item
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new MethodEvent(ecMethodId::Booking_Load_List_Item, nullptr), ecEventRun::RunNow);
		// Notify change scene to Scene Home
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSHome, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward_Force), ecEventRun::RunNow);
	}

	return true;
}

bool SceneControl::SaveEditNewName()
{
	bool bRtn = true;
	bool err = true;
	err = SCPS::Search::action((int)ecSearchActionID::Update_New_Name_Into_Accout);
	if ((int)err == 0)
	{
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSEditName, ecNotifyType::Notify_All_Valid_Information), ecEventRun::RunNow);
	}

	return bRtn;
}

bool SceneControl::SaveEditNewPhone()
{
	bool bRtn = true;
	stSignInInfo InforLogIn = SharedData::getInstance()->getSignInInfomation();
	stSignUpInfo* InforAccLogIn = SharedData::getInstance()->GetInformationAccoutByPhone(InforLogIn.mPhoneNumber);
	stEditPhone editNewPhone = SharedData::getInstance()->getEditNewPhone();
	int invalidBitMask = 0;

	if (InforAccLogIn)
	{
		if (SharedData::getInstance()->GetInformationAccoutByPhone(editNewPhone.mPhoneEdit))
		{
			SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSEditPhoneNumber, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
		}
		else
		{
			InforAccLogIn->mPhoneNumber = editNewPhone.mPhoneEdit;
			SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSEditPhoneNumber, ecNotifyType::Notify_All_Valid_Information), ecEventRun::RunNow);
		}
	}
	return bRtn;
}

bool SceneControl::ChangedPassWordPress()
{
	bool bRtn = true;
	/*stSignInInfo AccLogedIn = SharedData::getInstance()->getSignInInfomation();*/
	stChangePassWord ChangePassWord = SharedData::getInstance()->getPassWordSceneChanged();
	//stSignUpInfo* InforAcc = SharedData::getInstance()->GetInformationAccoutByPhone(AccLogedIn.mPhoneNumber);
	stQueryAccountInfo InforAcc = SharedData::getInstance()->getQueryAccountInfo();
	int invalidBitMask = 0;


	if (ChangePassWord.mOldPassWord.compare("") == 0 || ChangePassWord.mOldPassWord.compare(InforAcc.mPassWord) != 0)
	{
		invalidBitMask |= BIT(TEXTFIELD_ENTER_OLD_PASSWORD_EDIT);
	}

	if (ChangePassWord.mNewPassWord.compare("") == 0 || ChangePassWord.mConfirmPass.compare(ChangePassWord.mNewPassWord) != 0)
	{
		invalidBitMask |= BIT(TEXTFIELD_ENTER_NEW_PASSWORD_EDIT);
		invalidBitMask |= BIT(TEXTFIELD_CONFIRM_PASSWORD_EDIT);
	}

	if (invalidBitMask)
	{
		SharedData::getInstance()->setChangePassInvalidBitMask(invalidBitMask);
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSEditPassWord, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
		LOG_INFO("Phone number is Invalid please fill it");
	}
	else
	{
		bool err = true;
		err = SCPS::Search::action((int)ecSearchActionID::Update_New_PassWord_Into_Account);
		if ((int)err == 0)
		{
			SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSEditPassWord, ecNotifyType::Notify_All_Valid_Information), ecEventRun::RunNow);
		}
	}
	return bRtn;
}

void SceneControl::onUpdateParkingSpotInfo(std::vector<QList<std::string>> _parkingSpotInfo)
{
	QList<stParkingSpotInfo> parkingSpotInfoList = SharedData::getInstance()->getParkingSpotInfo();
	QList<stParkingSpotInfo> newParkingSpotInfoList;
	int idx = 0;
	for (auto info : _parkingSpotInfo)
	{
		stParkingSpotInfo parkingInfo = parkingSpotInfoList.at(idx);
		if (info.at(2).compare("Using") == 0)
		{
			parkingInfo.mPreState = parkingInfo.mState;
			parkingInfo.mState = stParkingSpotInfo::ecParkingState::Using;
		}
		else if (info.at(2).compare("Booking") == 0)
		{
			parkingInfo.mPreState = parkingInfo.mState;
			parkingInfo.mState = stParkingSpotInfo::ecParkingState::Booking;
		}
		else if (info.at(2).compare("Available") == 0)
		{
			parkingInfo.mPreState = parkingInfo.mState;
			parkingInfo.mState = stParkingSpotInfo::ecParkingState::Available;
		}
		else
		{
			// No Action
		}
		newParkingSpotInfoList.emplace_back(parkingInfo);
		idx++;
	}

	SharedData::getInstance()->setParkingSpotInfo(newParkingSpotInfoList);
}

void SceneControl::requestNewBooking()
{
	// Request update Parking Spot information
	SCPS_Err err = Err_OK;
	auto pCallBack = std::bind(&SceneControl::onUpdateParkingSpotInfo, this, std::placeholders::_1);
	err = CoS::DB::requestQuery(ecTableID::DB_PARKING_SPOTS, DWORD_MAX, QList<std::string>(), eCreateQueryType::QuerySeach, pCallBack);
	if (err == Err_OK)
	{
		// If load parking spot successfully
		SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSBooking, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
	}
	else
	{
		LOG_ERROR("Failed to load Parking Spot ID from DB!");
	}
}