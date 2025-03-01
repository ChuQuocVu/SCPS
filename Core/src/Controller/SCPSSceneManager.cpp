#include <Controller/SCPSSceneManager.h>
#include <Common/SCPSEnumDeclare.h>
//#include <Common/SCPSLogger.h>
#include <Common/SCPSShareData.h>
#include <Component/SCPSScene.h>
#include <Component/SCPSLabel.h>
#include <Component/SCPSTextField.h>
#include <Component/SCPSFrame.h>
#include <Component/SCPSButton.h>
#include <ListView/View/SCPSListOTP.h>
#include <Thread/SCPSThreadMonitor.h>
#include <Timer/SCPSTimerMonitor.h>
#include <Component/SCPSTextField.h>
#include <Event/SCPSEventHandler.h>
#include <Event/NotifyEvent.h>
#include <SCPS.h>
#include <SCPSBookingType.h>

SCPSSceneManager *SCPSSceneManager::m_pInstance = nullptr;

SCPSSceneManager *SCPSSceneManager::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new SCPSSceneManager();
	}

	return m_pInstance;
}

SCPSSceneManager::SCPSSceneManager() : m_currentScene(ecSCPSScene::None),
									   m_sceneMap(std::unordered_map<ecSCPSScene, WidgetBase *>())
{
}

bool SCPSSceneManager::onInitialize()
{
	m_pSceneMonitor = new QStackedWidget();
	if (!m_pSceneMonitor)
	{
		LOG_ERROR("Cannot create SceneMonitor!");
		return false;
	}

	return true;
}

void SCPSSceneManager::onFinalize()
{
}

std::unordered_map<ecSCPSScene, WidgetBase *> SCPSSceneManager::getSceneMap()
{
	return m_sceneMap;
}

WidgetBase *SCPSSceneManager::getScene(const ecSCPSScene &_sceneId)
{
	WidgetBase *pScene = nullptr;
	if (m_sceneMap[_sceneId])
	{
		pScene = m_sceneMap[_sceneId];
	}
	else
	{
		std::string msg = "Cannot find Scene with type: " + SCPSEnumDeclare::getInstance()->convertToSceneString(_sceneId) + " in SceneMap!";
		LOG_WARNING(msg);
	}

	return pScene;
}

void SCPSSceneManager::addScene(WidgetBase *_pScene)
{
	SCPSScene *pScene = dynamic_cast<SCPSScene *>(_pScene);

	// Add new Scene into SceneMonitor
	m_pSceneMonitor->addWidget(pScene);
	// Add new Scene mapping into SceneMap
	m_sceneMap.emplace(pScene->getSceneId(), pScene);
}

void SCPSSceneManager::pushSceneToStack(const ecSCPSScene &_sceneId)
{
	if (_sceneId == ecSCPSScene::None || _sceneId == ecSCPSScene::MAX)
	{
		LOG_WARNING("Scene Id is Invalid!");
		return;
	}

	m_sceneStack.emplace(_sceneId);
}

bool SCPSSceneManager::startScene(const ecSCPSScene &_sceneId)
{
	if (_sceneId == ecSCPSScene::None || _sceneId == ecSCPSScene::MAX)
	{
		LOG_ERROR("SceneId is Invalid");
		return false;
	}

	bool bRtn = true;

	stSignInInfo InforSignInAcc = SharedData::getInstance()->getSignInInfomation();
	/*stSignUpInfo* InfornationAccc = SharedData::getInstance()->GetInformationAccoutByPhone(InforSignInAcc.mPhoneNumber);*/

	stQueryAccountInfo InfornationAccc = SharedData::getInstance()->getQueryAccountInfo();

	switch (_sceneId)
	{
	case ecSCPSScene::SCPSVerify:
	{
		// Init vars
		int nCountDownVal = 60;
		std::string sCountDownStr = ID_VERIFY_COUNT_DOWN_VALUE;
		SCPSThreadMonitor *pThreadMonitor = SCPSThreadMonitor::getInstance();
		SCPSTimerMonitor *pTimerMonitor = SCPSTimerMonitor::getInstance();

		// Sync infor display in Verify Scene with SignUp information
		SCPSScene *pVerifyScene = dynamic_cast<SCPSScene *>(this->getScene(_sceneId));
		if (!pVerifyScene)
		{
			LOG_ERROR("Failed to get Verify Scene!");
			break;
		}

		// Clear TextField's content and Set focus for first field in list OTP
		SCPSListOTP *pListOtp = dynamic_cast<SCPSListOTP *>(pVerifyScene->getChild(ID_VERIFY_LIST_OTP)->toWidgetInterface());
		pListOtp->clearOTP();

		// SyncUp PhoneNumber content
		SCPSLabel *pPhoneNumLable = dynamic_cast<SCPSLabel *>(pVerifyScene->getChild(ID_VERIFY_LABEL_NOTICE_ENTER_CODE));
		std::string sText = pPhoneNumLable->text().toStdString();
		std::string sSignUpPhoneNumber = SharedData::getInstance()->getSignUpInfomation().mPhoneNumber;
		sSignUpPhoneNumber.replace(3, 4, "****");
		CommonFunc::replaceSubString(sText, ID_VERIFY_PHONE_NUM_PLACEHODLER, sSignUpPhoneNumber);
		pPhoneNumLable->setText(sText.c_str());

		// Replace countdown value
		SCPSLabel *pCountDownLabel = dynamic_cast<SCPSLabel *>(pVerifyScene->getChild(ID_VERIFY_LABEL_COUNT_DOWN));
		if (pCountDownLabel)
		{
			// Reduce count down value by 1 if it still greater than zero

			// Get Label CountDown current text
			std::string sContent = pCountDownLabel->text().toStdString();
			// Replace old count down val string by the new one
			CommonFunc::replaceSubString(sContent, ID_VERIFY_COUNT_DOWN_VAL_PLACEHODLER, std::to_string(nCountDownVal));
			pCountDownLabel->setText(sContent.c_str());
		}

		// Create lambda function update count down value whenever timer timeout
		auto pUpdateCountDownValueFunc = [pVerifyScene, this, _sceneId]()
		{
			LOG_INFO("Timer timed out!");
			static int nCountDownVal = 60;
			static std::string sCountDownStr = ID_VERIFY_COUNT_DOWN_VALUE;
			static bool bTimeExpired = false;

			// Reset countDown value when resetFlag is set
			if (SharedData::getInstance()->isResetOTP())
			{
				nCountDownVal = 60;
				bTimeExpired = false;
				SharedData::getInstance()->setResetOTPFlag(false);
			}

			SCPSLabel *pCountDownLabel = dynamic_cast<SCPSLabel *>(pVerifyScene->getChild(ID_VERIFY_LABEL_COUNT_DOWN));
			if (pCountDownLabel)
			{
				// Reduce count down value by 1 if it still greater than zero
				nCountDownVal = (nCountDownVal > 0) ? nCountDownVal - 1 : nCountDownVal;

				// Get Label CountDown current text
				std::string sContent = pCountDownLabel->text().toStdString();
				// Replace old count down val string by the new one
				CommonFunc::replaceSubString(sContent, sCountDownStr, std::to_string((int)nCountDownVal));
				pCountDownLabel->setText(sContent.c_str());

				// Update CountDownValue string to the new one
				sCountDownStr = std::to_string(nCountDownVal);

				if (!nCountDownVal && !bTimeExpired)
				{
					// Mark that CountDown timer of Verify Scene was expried (30s) and notify Timer Expried event
					bTimeExpired = true;
					SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSVerify, ecNotifyType::Notify_Time_Expired));
				}
			}
			else
			{
				LOG_ERROR("Failed to get Label CountDown!");
			}
		};

		// Create lambda function to count down expired time (about 30s)
		auto pTimerExpiredFunc = [&nCountDownVal, this, _sceneId, pTimerMonitor, pThreadMonitor, pVerifyScene, pUpdateCountDownValueFunc]()
		{
			int nCountDownVal = 60;
			static bool bMoved = false;
			std::string sCountDownStr = ID_VERIFY_COUNT_DOWN_VALUE;

			pTimerMonitor->createTimer(ID_VERIFY_COUNT_DOWN_TIMER, 1000, pUpdateCountDownValueFunc); // Create Timer with interval is 1sec

			// Start timer verify
			pTimerMonitor->startTimer(ID_VERIFY_COUNT_DOWN_TIMER);
		};

		// Create Thread and Timer for Verify Scene
		pThreadMonitor->createThread(ID_VERIFY_COUNT_DOWN_THREAD, pTimerExpiredFunc);

		// Run Thread
		pThreadMonitor->startThread(ID_VERIFY_COUNT_DOWN_THREAD);
		break;
	}
	case ecSCPSScene::SCPSSignUp:
	{
		SCPSScene *pSignUpScene = dynamic_cast<SCPSScene *>(this->getScene(_sceneId));
		if (pSignUpScene)
		{
			// Reset SignUp scene to Default state
			pSignUpScene->changeToState(ecSceneState::SignUp_DEFAULT);
		}
		else
		{
			LOG_ERROR("Failed to get SignUp Scene!");
			bRtn = false;
			break;
		}
		break;
	}
	case ecSCPSScene::SCPSPersonalInformation:
	{
		SCPSScene* pPersonalInfor = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		SCPSTextField* pTextFieldEditName = dynamic_cast<SCPSTextField*>(pPersonalInfor->getChild(ID_PERSONAL_INFORMATION_TEXTFIELD_NAME_EDIT));
		SCPSTextField* pTextFieldEditPhone = dynamic_cast<SCPSTextField*>(pPersonalInfor->getChild(ID_PERSONAL_INFORMATION_TEXTFIELD_PHONE_EDIT));

		if (!pPersonalInfor)
		{
			LOG_ERROR("Failed to get PersonalInformation Scene!");
			break;
		}

		if (!pTextFieldEditName)
		{
			LOG_ERROR("Failed to get text field edit name");
			break;
		}

		if (!pTextFieldEditPhone)
		{
			LOG_ERROR("Failed to get text field edit phone");
			break;
		}

		//stSignInInfo InforSignIn = SharedData::getInstance()->getSignInInfomation();
		//stSignUpInfo InforPersonal = SharedData::getInstance()->getSignUpInfomation();

		if (InforSignInAcc.mPhoneNumber.compare(ID_SIGNIN_ADMIN_PHONE_NUMBER) == 0 && InforSignInAcc.mPassword.compare(ID_SIGNIN_ADMIN_PASSWORD) == 0)
		{
			pTextFieldEditName->setText(ID_FULL_NAME_ADMIN_ACCOUNT);
			pTextFieldEditPhone->setText(ID_SIGNIN_ADMIN_PHONE_NUMBER);
		}

		pTextFieldEditName->setText(InfornationAccc.mFullName.c_str());
		pTextFieldEditPhone->setText(InfornationAccc.mAccountId.c_str());
		break;
	}
	case ecSCPSScene::SCPSEditName:
	{
		SCPSScene* pSceneEditName = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));

		if (!pSceneEditName)
		{
			LOG_ERROR("Failed to get scene edit name");
			break;
		}
		
		//stSignUpInfo InforEditName = SharedData::getInstance()->getSignUpInfomation();

		SCPSTextField* pEditName = dynamic_cast<SCPSTextField*>(pSceneEditName->getChild(ID_EDIT_NAME_TEXTFIELD_EDIT_NAME));

		if (pEditName)
		{
			pEditName->setText(InfornationAccc.mFullName.c_str());
		}
		else
		{
			LOG_ERROR("Failed to get text field edit name");
		}
		break;
	}
	case ecSCPSScene::SCPSEditPhoneNumber:
	{
		SCPSScene* pSceneEditPhone = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));

		if (!pSceneEditPhone)
		{
			LOG_ERROR("Failed to get scene edit name");
			break;
		}

		//stSignUpInfo InforEditPhone = SharedData::getInstance()->getSignUpInfomation();


		SCPSTextField* pEditPhone = dynamic_cast<SCPSTextField*>(pSceneEditPhone->getChild(ID_EDIT_PHONE_TEXTFIELD_EDIT_PHONE));

		if (pEditPhone)
		{
			pEditPhone->setText(InfornationAccc.mAccountId.c_str());
		}
		else
		{
			LOG_ERROR("Failed to get text field edit name");
		}
	

		break;
	}
	case ecSCPSScene::SCPSProfile:
	{
		SCPSScene* pSceneProfile = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		if (!pSceneProfile)
		{
			LOG_ERROR("Get Scene Profile failed");
			break;
		}

		SCPSLabel* pLabelName = dynamic_cast<SCPSLabel*>(pSceneProfile->getChild(ID_PROFILE_LABEL_NAME_PROFILE));
		if (!pLabelName)
		{
			LOG_ERROR("Get label name failed");
			break;
		}

		//stSignUpInfo signUpinfor = SharedData::getInstance()->getSignUpInfomation();
		//stSignInInfo signIninfor = SharedData::getInstance()->getSignInInfomation();

		if (InforSignInAcc.mPhoneNumber.compare(ID_SIGNIN_ADMIN_PHONE_NUMBER) == 0 && InforSignInAcc.mPassword.compare(ID_SIGNIN_ADMIN_PASSWORD) == 0)
		{
			pLabelName->setText(ID_FULL_NAME_ADMIN_ACCOUNT);
		}

		pLabelName->setText(InfornationAccc.mFullName.c_str());

		break;
	}
	case ecSCPSScene::SCPSSceneVerifyFogotPassWord:
	{
		// Init vars
		int nCountDownVal = 60;
		std::string sCountDownStr = ID_VERIFY_FORGOT_PASS_COUNT_DOWN_VALUE;
		SCPSThreadMonitor* pThreadMonitor = SCPSThreadMonitor::getInstance();
		SCPSTimerMonitor* pTimerMonitor = SCPSTimerMonitor::getInstance();

		// Sync infor display in Verify Scene with SignUp information
		SCPSScene* pVerifyScene = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		if (!pVerifyScene)
		{
			LOG_ERROR("Failed to get Verify Scene!");
			break;
		}

		// Clear TextField's content and Set focus for first field in list OTP
		SCPSListOTP* pListOtp = dynamic_cast<SCPSListOTP*>(pVerifyScene->getChild(ID_VERIFY_LIST_OTP)->toWidgetInterface());
		pListOtp->clearOTP();

		// SyncUp PhoneNumber content
		//SCPSLabel* pPhoneNumLable = dynamic_cast<SCPSLabel*>(pVerifyScene->getChild(ID_VERIFY_LABEL_NOTICE_ENTER_CODE));
		//std::string sText = pPhoneNumLable->text().toStdString();
		//std::string sSignUpPhoneNumber = SharedData::getInstance()->getSignUpInfomation().mPhoneNumber;
		//sSignUpPhoneNumber.replace(3, 4, "****");
		//CommonFunc::replaceSubString(sText, ID_VERIFY_PHONE_NUM_PLACEHODLER, sSignUpPhoneNumber);
		//pPhoneNumLable->setText(sText.c_str());

		// Replace countdown value
		SCPSLabel* pCountDownLabel = dynamic_cast<SCPSLabel*>(pVerifyScene->getChild(ID_VERIFY_FORGOT_PASS_LABEL_COUNT_DOWN));
		if (pCountDownLabel)
		{
			// Reduce count down value by 1 if it still greater than zero

			// Get Label CountDown current text
			std::string sContent = pCountDownLabel->text().toStdString();
			// Replace old count down val string by the new one
			CommonFunc::replaceSubString(sContent, ID_VERIFY_FORGOT_PASS_COUNT_DOWN_VAL_PLACEHODLER, std::to_string(nCountDownVal));
			pCountDownLabel->setText(sContent.c_str());
		}

		// Create lambda function update count down value whenever timer timeout
		auto pUpdateCountDownValueFunc = [pVerifyScene, this, _sceneId]()
			{
				LOG_INFO("Timer timed out!");
				static int nCountDownVal = 60;
				static std::string sCountDownStr = ID_VERIFY_FORGOT_PASS_COUNT_DOWN_VALUE;
				static bool bTimeExpired = false;

				// Reset countDown value when resetFlag is set
				if (SharedData::getInstance()->isResetOTP())
				{
					nCountDownVal = 60;
					bTimeExpired = false;
					SharedData::getInstance()->setResetOTPFlag(false);
				}

				SCPSLabel* pCountDownLabel = dynamic_cast<SCPSLabel*>(pVerifyScene->getChild(ID_VERIFY_FORGOT_PASS_LABEL_COUNT_DOWN));
				if (pCountDownLabel)
				{
					// Reduce count down value by 1 if it still greater than zero
					nCountDownVal = (nCountDownVal > 0) ? nCountDownVal - 1 : nCountDownVal;

					// Get Label CountDown current text
					std::string sContent = pCountDownLabel->text().toStdString();
					// Replace old count down val string by the new one
					CommonFunc::replaceSubString(sContent, sCountDownStr, std::to_string((int)nCountDownVal));
					pCountDownLabel->setText(sContent.c_str());

					// Update CountDownValue string to the new one
					sCountDownStr = std::to_string(nCountDownVal);

					if (!nCountDownVal && !bTimeExpired)
					{
						// Mark that CountDown timer of Verify Scene was expried (30s) and notify Timer Expried event
						/*bTimeExpired = true;*/
						/*SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSVerify, ecNotifyType::Notify_Time_Expired));*/
					}
				}
				else
				{
					LOG_ERROR("Failed to get Label CountDown!");
				}
			};

		// Create lambda function to count down expired time (about 30s)
		auto pTimerExpiredFunc = [&nCountDownVal, this, _sceneId, pTimerMonitor, pThreadMonitor, pVerifyScene, pUpdateCountDownValueFunc]()
			{
				int nCountDownVal = 60;
				static bool bMoved = false;
				std::string sCountDownStr = ID_VERIFY_FORGOT_PASS_COUNT_DOWN_VALUE;

				pTimerMonitor->createTimer(ID_VERIFY_FORGOT_PASS_COUNT_DOWN_TIMER, 1000, pUpdateCountDownValueFunc); // Create Timer with interval is 1sec

				// Start timer verify
				pTimerMonitor->startTimer(ID_VERIFY_FORGOT_PASS_COUNT_DOWN_TIMER);
			};

		// Create Thread and Timer for Verify Scene
		pThreadMonitor->createThread(ID_VERIFY_FORGOT_PASS_COUNT_DOWN_THREAD, pTimerExpiredFunc);

		// Run Thread
		pThreadMonitor->startThread(ID_VERIFY_FORGOT_PASS_COUNT_DOWN_THREAD);
		break;
	}
	case ecSCPSScene::SCPSAddNewCar:
	{
		SCPSScene* pAddNewCarScene = dynamic_cast<SCPSScene*>(m_sceneMap[_sceneId]);
		if (pAddNewCarScene)
		{
			SCPSTextField* pTextField = nullptr;

			// Clear textfield license plate
			pTextField = dynamic_cast<SCPSTextField*>(pAddNewCarScene->getChild(ID_ADD_NEW_CAR_TEXTFIELD_LICENSE_PLATE));
			pTextField->setText("");

			// Clear textfield brand
			pTextField = dynamic_cast<SCPSTextField*>(pAddNewCarScene->getChild(ID_ADD_NEW_CAR_TEXTFIELD_BRAND));
			pTextField->setText("");

			// Hide all warning
			SCPSLabel* warningLabel = dynamic_cast<SCPSLabel*>(pAddNewCarScene->getChild(ID_ADD_NEW_CAR_LABEL_LICENSE_ALREADY_REGISTERED));
			warningLabel->setVisible(false);
		}
		else
		{
			LOG_ERROR("Failed to get Scene Add New Car!");
		}
		break;
	}
	case ecSCPSScene::SCPSEditCar:
	{
		SCPSScene* pEditCarScene = dynamic_cast<SCPSScene*>(m_sceneMap[_sceneId]);
		if (pEditCarScene)
		{
			SCPSTextField* pBrandTextField = dynamic_cast<SCPSTextField*>(pEditCarScene->getChild(ID_ADD_NEW_CAR_TEXTFIELD_BRAND));
			pBrandTextField->setText("");
			SCPSLabel* pSuccessLabel = dynamic_cast<SCPSLabel*>(pEditCarScene->getChild(ID_EDIT_CAR_LABEL_CHANGE_BRAND_SUCCESS));
			pSuccessLabel->setVisible(false);
		}
		else
		{
			LOG_ERROR("Failed to get Edit Car Scene!");
			bRtn = false;
		}
		break;
	}
	case ecSCPSScene::SCPSBooking:
	{
		SCPSScene* pBookingScene = dynamic_cast<SCPSScene*>(m_sceneMap[_sceneId]);
		if (pBookingScene)
		{
			WidgetBase* pEntryMap = pBookingScene->getChild(ID_BOOKING_ENTRY_MAP);
			SCPSButton* pParkingSpot = dynamic_cast<SCPSButton*>(pEntryMap->getChild(ID_BOOKING_SPOT_A1));
			pParkingSpot->changeState();
			pParkingSpot = dynamic_cast<SCPSButton*>(pEntryMap->getChild(ID_BOOKING_SPOT_A2));
			pParkingSpot->changeState();
			pParkingSpot = dynamic_cast<SCPSButton*>(pEntryMap->getChild(ID_BOOKING_SPOT_A3));
			pParkingSpot->changeState();
		}
		else
		{
			LOG_ERROR("Failed to get Booking Scene");
			bRtn = false;
		}
		break;
	}
	case ecSCPSScene::SCPSConfirmBooking:
	{
		stVehicleBookingInfo bookingInfo = SharedData::getInstance()->getVehicleBookingInfo();
		SCPSScene* pConfirmBookingScene = dynamic_cast<SCPSScene*>(m_sceneMap[_sceneId]);
		if (pConfirmBookingScene)
		{
			SCPSFrame* pBookingInfoFrame = dynamic_cast<SCPSFrame*>(pConfirmBookingScene->getChild(ID_CONFIRM_BOOKING_BOOKING_INFO));
			SCPSLabel* pLabel = dynamic_cast<SCPSLabel*>(pBookingInfoFrame->getChild(ID_MY_BOOKNG_LABEL_LICENSE_PLATE));
			pLabel->setText(bookingInfo.mLicensePlate.c_str());
			pLabel = dynamic_cast<SCPSLabel*>(pBookingInfoFrame->getChild(ID_MY_BOOKNG_LABEL_PARKING_SPOTID));
			std::string sParkingSpot = "Parking Spot ID: " + bookingInfo.mParkingSpotID;
			pLabel->setText(sParkingSpot.c_str());
			QFont font = pLabel->font();
			font.setPointSize(13);
			pLabel->setFont(font);
			pLabel = dynamic_cast<SCPSLabel*>(pBookingInfoFrame->getChild(ID_CONFIRM_BOOKING_PERIOD_OF_TIME));
			std::string sTimePeriod = "Period of Time: " + bookingInfo.mPeriod;
			pLabel->setText(sTimePeriod.c_str());
			pLabel = dynamic_cast<SCPSLabel*>(pBookingInfoFrame->getChild(ID_INVOICE_LABEL_AMOUNT));
			std::string sAmount = "Amount: " + bookingInfo.mAmount;
			pLabel->setText(sAmount.c_str());
		}
		else
		{
			LOG_ERROR("Failed to get Confirm booking Scene");
			bRtn = false;
		}
		break;
	}
	case ecSCPSScene::SCPSPayment:
	{
		stVehicleBookingInfo bookingInfo = SharedData::getInstance()->getVehicleBookingInfo();
		SCPSScene* pPaymentScene = dynamic_cast<SCPSScene*>(m_sceneMap[_sceneId]);
		if (pPaymentScene)
		{
			SCPSLabel* pLabel = dynamic_cast<SCPSLabel*>(pPaymentScene->getChild(ID_PAYMENT_LABEL_AMOUNT));
			std::string sAmount = std::to_string(std::stoi(bookingInfo.mAmount) * 5) + ".000 VND";
			pLabel->setText(sAmount.c_str());
			pLabel = dynamic_cast<SCPSLabel*>(pPaymentScene->getChild(ID_PAYMENT_LABEL_TRANSFER_CONTENT));
			std::string sContent = "Transfer Content: " + bookingInfo.mLicensePlate;
			pLabel->setText(sContent.c_str());
		}
		else
		{
			LOG_ERROR("Failed to get Confirm booking Scene");
			bRtn = false;
		}
		break;
	}
	case ecSCPSScene::SCPSSCeneMyBooking:
	{
		SCPS::Booking::action((int)ecBookingActionID::Refresh_Booking_Record_List);
		break;
	}
	case ecSCPSScene::SCPSSCeneInvoices:
	{
		SCPS::Booking::action((int)ecBookingActionID::Refresh_Invoice_List);
		break;
	}
	default:
		break;
	}

	return bRtn;
}

void SCPSSceneManager::endScene(const ecSCPSScene &_sceneId)
{
	if (_sceneId == ecSCPSScene::None || _sceneId == ecSCPSScene::MAX)
	{
		LOG_ERROR("SceneId is Invalid");
		return;
	}

	switch (_sceneId)
	{
	case ecSCPSScene::SCPSForgotPassWord:
	{
		SCPSScene *pForgotPassScene = dynamic_cast<SCPSScene *>(this->getScene(_sceneId));

		if (!pForgotPassScene)
		{
			LOG_ERROR("Failed to get Forgot password Scene!");
			break;
		}
		SCPSLabel *pPhoneNumberNotMatch = dynamic_cast<SCPSLabel *>(pForgotPassScene->getChild(ID_FORGOT_PASSWORD_LABEL_PHONE_NOT_MATCH));

		if (pPhoneNumberNotMatch)
		{
			pPhoneNumberNotMatch->setVisible(false);
		}
		else
		{
			LOG_ERROR("Failed to get label phone not match");
		}

		SCPSLabel *pMissInformation = dynamic_cast<SCPSLabel *>(pForgotPassScene->getChild(ID_FORGOT_PASSWORD_LABEL_MISSING_INFORMATION));

		if (pMissInformation)
		{
			pMissInformation->setVisible(false);
		}
		else
		{
			LOG_ERROR("Failed to get label miss information");
		}

		SCPSTextField *pTextFieldPhoneNumber = dynamic_cast<SCPSTextField *>(pForgotPassScene->getChild(ID_FORGOT_PASSWORD_TEXTFIELD_ENTER_PHONE_NUMBER));

		if (pTextFieldPhoneNumber)
		{
			pTextFieldPhoneNumber->setText("");
			pTextFieldPhoneNumber->setValid(true);
		}
		else
		{
			LOG_ERROR("Failed to get text field phone number forgot");
		}

		break;
	}
	case ecSCPSScene::SCPSResetPassWord:
	{
		SCPSScene *pResetPassScene = dynamic_cast<SCPSScene *>(this->getScene(_sceneId));

		if (!pResetPassScene)
		{
			LOG_ERROR("Failed to get Reset password scene");
			break;
		}

		SCPSLabel *pChangedPassSuccess = dynamic_cast<SCPSLabel *>(pResetPassScene->getChild(ID_RESET_PASSWORD_LABEL_PASSWORD_CHANGED_SUCCESSFULLY));

		if (pChangedPassSuccess)
		{
			pChangedPassSuccess->setVisible(false);
		}
		else
		{
			LOG_ERROR("Faied to get label changed password successfully");
		}

		break;
	}
	case ecSCPSScene::SCPSSignIn:
	{
		SCPSScene* pSceneSignIn = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));

		if (!pSceneSignIn)
		{
			LOG_ERROR("Failed to get Scene sign in");
			break;
		}

		SCPSLabel* pLabelWrong = dynamic_cast<SCPSLabel*>(pSceneSignIn->getChild(ID_SIGNIN_LABEL_INVALID_INFORMATION));
		if (pLabelWrong)
		{
			pLabelWrong->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label wrong information failed");
		}

		SCPSLabel* pLabelForgotPass = dynamic_cast<SCPSLabel*>(pSceneSignIn->getChild(ID_SIGNIN_LABEL_FORGOT_PASSWORD));
		if (pLabelForgotPass)
		{
			pLabelForgotPass->setVisible(true);
		}
		else
		{
			LOG_ERROR("Get label forgot pass failed");
		}

		SCPSLabel* pLabelForgotPassMove = dynamic_cast<SCPSLabel*>(pSceneSignIn->getChild(ID_SIGNIN_LABEL_FORGOT_PASSWORD_MOVE));
		if (pLabelForgotPassMove)
		{
			pLabelForgotPassMove->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label forgot pass move failed");
		}

		SCPSTextField* pTextFiledPhone = dynamic_cast<SCPSTextField*>(pSceneSignIn->getChild(ID_SIGNIN_TEXTFIELD_ENTER_PHONE_NUMBER));
		if (pTextFiledPhone)
		{
			pTextFiledPhone->setText("");
			pTextFiledPhone->setValid(true);
		}
		else
		{
			LOG_ERROR("Get text field enter phone failed");
		}

		SCPSTextField* pTextFiledPasss = dynamic_cast<SCPSTextField*>(pSceneSignIn->getChild(ID_SIGNIN_TEXTFIELD_ENTER_YOUR_PASSWORD));
		if (pTextFiledPasss)
		{
			pTextFiledPasss->setText("");
			pTextFiledPasss->setValid(true);
		}
		else
		{
			LOG_ERROR("Get text field enter pass failed");
		}
		break;
	}
	case ecSCPSScene::SCPSVerify:
	{
		SCPSScene* pSceneVeryify = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		SCPSLabel* pPhoneNumLable = dynamic_cast<SCPSLabel*>(pSceneVeryify->getChild(ID_VERIFY_LABEL_NOTICE_ENTER_CODE));
		std::string sText = pPhoneNumLable->text().toStdString();
		std::string sSignUpPhoneNumber = SharedData::getInstance()->getSignUpInfomation().mPhoneNumber;
		sSignUpPhoneNumber.replace(3, 4, "****");
		CommonFunc::replaceSubString(sText, sSignUpPhoneNumber,ID_VERIFY_PHONE_NUM_PLACEHODLER);
		pPhoneNumLable->setText(sText.c_str());
		break;
	}
	case ecSCPSScene::SCPSSceneVerifyFogotPassWord:
	{
		SCPSScene* pSceneVerifyPass = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		if (!pSceneVerifyPass)
		{
			LOG_ERROR("Get scene faild");
			break;
		}
		SCPSLabel* pLabelInvalid = dynamic_cast<SCPSLabel*>(pSceneVerifyPass->getChild(ID_VERIFY_FORGOT_PASS_LABEL_OTP_INVALID));
		if (pLabelInvalid)
		{
			pLabelInvalid->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label faild");
		}
		break;
	}
	case ecSCPSScene::SCPSEditName:
	{
		SCPSScene* pSceneEditName = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		if (!pSceneEditName)
		{
			LOG_ERROR("Get Scene Edit Name Failed");
			break;
		}

		SCPSLabel* pLabelEditNameSuccess = dynamic_cast<SCPSLabel*>(pSceneEditName->getChild(ID_EDIT_NAME_LABEL_EDIT_NAME_SUCCESS));
		if (pLabelEditNameSuccess)
		{
			pLabelEditNameSuccess->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label Edit name success failed");
		}
		break;
	}
	case ecSCPSScene::SCPSEditPhoneNumber:
	{
		SCPSScene* pSceneEditPhone = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		if (!pSceneEditPhone)
		{
			LOG_ERROR("Get Scene Edit Phone Failed");
			break;
		}

		SCPSLabel* pLabelEditPhoneSuccess = dynamic_cast<SCPSLabel*>(pSceneEditPhone->getChild(ID_EDIT_PHONE_LABEL_EDIT_PHONE_SUCCESS));
		if (pLabelEditPhoneSuccess)
		{
			pLabelEditPhoneSuccess->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label Edit Phone success failed");
		}

		SCPSLabel* pLabelEditPhoneValid = dynamic_cast<SCPSLabel*>(pSceneEditPhone->getChild(ID_EDIT_PHONE_LABEL_EDIT_PHONE_VALIDED));
		if (pLabelEditPhoneValid)
		{
			pLabelEditPhoneValid->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label Edit Phone Valid failed");
		}
		break;
	}
	case ecSCPSScene::SCPSEditPassWord:
	{
		SCPSScene* pSceneEditPass = dynamic_cast<SCPSScene*>(this->getScene(_sceneId));
		if (!pSceneEditPass)
		{
			LOG_ERROR("Get Scene Edit Pass Failed");
			break;
		}

		SCPSLabel* pLabelOldPassWordWrong = dynamic_cast<SCPSLabel*>(pSceneEditPass->getChild(ID_EDIT_PASS_LABEL_PASSWORD_OLD_WRONG));
		if (pLabelOldPassWordWrong)
		{
			pLabelOldPassWordWrong->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label pass old wrong failed");
		}

		SCPSLabel* pLabelNotmatch = dynamic_cast<SCPSLabel*>(pSceneEditPass->getChild(ID_EDIT_PASS_LABEL_PASSWORD_NOT_MATCH));
		if (pLabelNotmatch)
		{
			pLabelNotmatch->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label pass not match failed");
		}

		SCPSLabel* pLabelDone = dynamic_cast<SCPSLabel*>(pSceneEditPass->getChild(ID_EDIT_PASS_LABEL_CHANGE_SUCCESS));
		if (pLabelDone)
		{
			pLabelDone->setVisible(false);
		}
		else
		{
			LOG_ERROR("Get label pass done failed");
		}

		SCPSTextField* pTextFileOldPass = dynamic_cast<SCPSTextField*>(pSceneEditPass->getChild(ID_EDIT_PASS_TEXTFIELD_ENTER_OLD_PASS));
		if (pTextFileOldPass)
		{
			pTextFileOldPass->setText("");
			pTextFileOldPass->setValid(true);
		}
		else
		{
			LOG_ERROR("Get text field enter old pass failed");
		}

		SCPSTextField* pTextFileNewPass = dynamic_cast<SCPSTextField*>(pSceneEditPass->getChild(ID_EDIT_PASS_TEXTFIELD_ENTER_YOUR_NEW_PASSWORD));
		if (pTextFileNewPass)
		{
			pTextFileNewPass->setText("");
			pTextFileNewPass->setValid(true);
		}
		else
		{
			LOG_ERROR("Get text field enter new pass failed");
		}

		SCPSTextField* pTextFileConfirmPass = dynamic_cast<SCPSTextField*>(pSceneEditPass->getChild(ID_EDIT_PASS_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD));
		if (pTextFileConfirmPass)
		{
			pTextFileConfirmPass->setText("");
			pTextFileConfirmPass->setValid(true);
		}
		else
		{
			LOG_ERROR("Get text field confirm new pass failed");
		}

		break;
	}
	default:
		break;
	}
}

void SCPSSceneManager::displayScene(const ecSCPSScene &_sceneId)
{
	if (m_pSceneMonitor)
	{
		QWidget *pScene = m_sceneMap[_sceneId]->toWidgetInterface();
		m_pSceneMonitor->setCurrentWidget(pScene);
	}
	else
	{
		LOG_ERROR("SceneMonitor is NULL or Invalid");
	}
}

void SCPSSceneManager::switchToScene(const ecSCPSScene &_sceneId)
{
	if (m_currentScene != _sceneId)
	{
		// End previous Scene
		this->endScene(m_currentScene);

		// Start current scene
		if (this->startScene(_sceneId))
		{
			// Display current Scene
			this->displayScene(_sceneId);
			m_currentScene = _sceneId;
			SharedData::getInstance()->setCurrentScene(m_currentScene);
		}
		else
		{
			std::string msg = "Failed to start Scene: " + SCPSEnumDeclare::getInstance()->convertToSceneString(_sceneId);
			LOG_ERROR(msg);
		}
	}
}

void SCPSSceneManager::show()
{
	m_pSceneMonitor->show();
}

void SCPSSceneManager::pushCurrentSceneToStack(const ecSCPSScene &_sceneId)
{
	if (m_currentScene != ecSCPSScene::None)
	{
		m_sceneStack.push(m_currentScene);
	}

	this->switchToScene(_sceneId);
}

ecSCPSScene SCPSSceneManager::getTopSceneStack()
{
	if (m_sceneStack.empty())
	{
		LOG_ERROR("Stack Scene empty");
		return ecSCPSScene::None;
	}

	ecSCPSScene preScene = m_sceneStack.top();
	m_sceneStack.pop();

	return preScene;
}

void SCPSSceneManager::onUpdate()
{
	// Update all Scenes
	for (auto sceneMap : m_sceneMap)
	{
		sceneMap.second->onUpdate();
	}
}

void SCPSSceneManager::clearSceneStack(const ecSCPSScene& _sceneId)
{
	if (_sceneId == ecSCPSScene::None)
	{
		// Clear all stack
		std::stack<ecSCPSScene>().swap(m_sceneStack);
	}
	else
	{
		while (1)
		{
			ecSCPSScene topScene = m_sceneStack.top();
			if (topScene == _sceneId)
			{
				break;
			}
			else
			{
				m_sceneStack.pop();
			}
		}
	}
}
