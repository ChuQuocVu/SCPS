#include <Controller/SCPSMethod.h>
#include <Event/NotifyEvent.h>
#include <Event/MethodEvent.h>
#include <Event/TransitionEvent.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>
#include <SCPS.h>
#include <CoS.h>
#include <SCPSSceneType.h>
#include <SCPSSearchType.h>
#include <SCPSBookingType.h>
#include <Component/SCPSTextField.h>
#include <Component/SCPSScene.h>
#include <Component/SCPSFrame.h>
#include <Component/SCPSButton.h>
#include <Component/SCPSLabel.h>
#include <ListView/View/SCPSListOTP.h>
#include <ListView/View/SCPSListCar.h>
#include <SCPSBookingType.h>

bool SCPSMethod::scene_method(const ecMethodId &_methodId, WidgetBase *_object, const std::string &_objectName, const std::string &_keyword, const int &_arg1, const int &_arg2)
{
    // All methodIds related to Scene will be implemented here!
    std::string methodMsg = "-- scene_method -- Trigger MethodId: " + SCPSEnumDeclare::getInstance()->convertToMethodString(_methodId);

    bool bRtn = true;
    switch (_methodId)
    {
    case ecMethodId::Scene_SignIn_Button_Pressed:
    {
        stSignInInfo signInInfo = stSignInInfo();
        // Get Scence SignIn
        WidgetBase* pSignInScence = _object->getParent();
        if (pSignInScence)
        {
            // Get phone number user signin
            WidgetBase* pPhoneNumberTextfield = pSignInScence->getChild(ID_SIGNIN_TEXTFIELD_ENTER_PHONE_NUMBER);
            if (pPhoneNumberTextfield)
            {
                std::string signInPhoneNumber = dynamic_cast<SCPSTextField*>(pPhoneNumberTextfield)->text().toStdString();
                signInInfo.mPhoneNumber = signInPhoneNumber;
            }
            else
            {
                LOG_ERROR("Pointer Phone Number TextField is NULL or Invalid!");
                bRtn = false;
            }

            // Get password user signup
            WidgetBase* pPasswordTextField = pSignInScence->getChild(ID_SIGNIN_TEXTFIELD_ENTER_YOUR_PASSWORD);
            if (pPasswordTextField)
            {
                std::string signInPassWord = dynamic_cast<SCPSTextField*>(pPasswordTextField)->text().toStdString();
                signInInfo.mPassword = signInPassWord;
            }
            else
            {
                LOG_ERROR("Pointer PassWord TextField is NULL or Invalid!");
                bRtn = false;
            }

        }
        else
        {
            LOG_ERROR("Pointer SignIn Scene is NULL or Invalid!");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setSignInInformation(signInInfo);
            bool err = true;
            err = SCPS::Search::action((int)ecSearchActionID::Search_Account_By_PhoneNumber);
            // If Account does not exist in DB
            if ((int)err == 1)
            {
                LOG_WARNING("Account is not exist!");
                SharedData::getInstance()->setSignInInvalidBitMask(3);
		        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSignIn, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
            }
            // If Account Exist --> Compare User input with DB Information
            else
            {
                bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_SignIn_Button_Pressed);
            }
        }

        break;
    }
    case ecMethodId::Scene_SignUp_Button_Pressed:
    {
        stSignUpInfo signUpInfo = stSignUpInfo();
        // Get Scene SignUp
        WidgetBase *pSignUpScene = _object->getParent();
        if (pSignUpScene)
        {
            // Get phone number user signup
            WidgetBase *pPhoneNumberTextfield = pSignUpScene->getChild(ID_SIGNUP_TEXTFIELD_ENTER_PHONE_NUMBER);
            if (pPhoneNumberTextfield)
            {
                std::string signUpPhoneNumber = dynamic_cast<SCPSTextField *>(pPhoneNumberTextfield)->text().toStdString();
                signUpInfo.mPhoneNumber = signUpPhoneNumber;
            }
            else
            {
                LOG_ERROR("Pointer Phone Number TextField is NULL or Invalid!");
                bRtn = false;
            }

            // Get password user signup
            WidgetBase *pPasswordTextField = pSignUpScene->getChild(ID_SIGNUP_TEXTFIELD_ENTER_YOUR_PASSWORD);
            if (pPasswordTextField)
            {
                std::string signUpPassWord = dynamic_cast<SCPSTextField *>(pPasswordTextField)->text().toStdString();
                signUpInfo.mPassWord = signUpPassWord;
            }
            else
            {
                LOG_ERROR("Pointer PassWord TextField is NULL or Invalid!");
                bRtn = false;
            }

            WidgetBase *pConfirmPasswordTextField = pSignUpScene->getChild(ID_SIGNUP_TEXTFIELD_CONFIRM_YOUR_PASSWORD);
            if (pPasswordTextField)
            {
                std::string signUpConfirmPassWord = dynamic_cast<SCPSTextField *>(pConfirmPasswordTextField)->text().toStdString();
                signUpInfo.mConfirmPassWord = signUpConfirmPassWord;
            }
            else
            {
                LOG_ERROR("Pointer Confirm PassWord TextField is NULL or Invalid!");
                bRtn = false;
            }

            // Get fullname user signup
            WidgetBase *pFullNameTextField = pSignUpScene->getChild(ID_SIGNUP_TEXTFIELD_ENTER_FULL_NAME);
            if (pFullNameTextField)
            {
                std::string signUpFullName = dynamic_cast<SCPSTextField *>(pFullNameTextField)->text().toStdString();
                signUpInfo.mFullName = signUpFullName;
            }
            else
            {
                LOG_ERROR("Pointer PassWord TextField is NULL or Invalid!");
                bRtn = false;
            }
            QDateTime datetime = QDateTime::currentDateTime();
            std::string sDateTime = datetime.toString(DB_TIME_FORMAT).toStdString();
            signUpInfo.mRegistrationDate = sDateTime;
        }
        else
        {
            LOG_ERROR("Pointer SignUp Scene is NULL or Invalid!");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setSignUpInformation(signUpInfo);
            stSignInInfo checkid = stSignInInfo();
            checkid.mPhoneNumber = signUpInfo.mPhoneNumber;
            SharedData::getInstance()->setSignInInformation(checkid);
            bool err = true;
            err = SCPS::Search::action((int)ecSearchActionID::Search_Account_By_PhoneNumber);

            if ((int)err == 0)
            {
                LOG_WARNING("Account is exist!");
                SharedData::getInstance()->setSignUpInvalidBitMask(15);
                SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSignUp, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
            }
            else
            {
                bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_SignUp_Button_Pressed);
            }
            
        }

        break;
    }
    case ecMethodId::Scene_Button_Next_Forgot_PassWord:
    {
        stPhoneForgotInfor phoneForgot = stPhoneForgotInfor();

        WidgetBase *pSceneForgotPassWord = _object->getParent();

        if (pSceneForgotPassWord)
        {
            WidgetBase *pPhoneNumberForgot = pSceneForgotPassWord->getChild(ID_SIGNUP_TEXTFIELD_ENTER_PHONE_NUMBER);
            if (pPhoneNumberForgot)
            {
                std::string phoneNumberForgot = dynamic_cast<SCPSTextField *>(pPhoneNumberForgot)->text().toStdString();
                phoneForgot.mPhoneNumber = phoneNumberForgot;
            }
            else
            {
                LOG_ERROR("Pointer Phone Number Forgot NULL or Invalid");

                bRtn = false;
            }
        }
        else
        {
            LOG_ERROR("Pointer Scene Forgot PassWord NULL");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setPhoneNumberForgot(phoneForgot);
            stSignInInfo checkid = stSignInInfo();
            checkid.mPhoneNumber = phoneForgot.mPhoneNumber;
            SharedData::getInstance()->setSignInInformation(checkid);
            bool err = true;
            err = SCPS::Search::action((int)ecSearchActionID::Search_Account_By_PhoneNumber);
            if ((int)err == 1)
            {
                SharedData::getInstance()->setForGotPasswordBitmask(15);
                SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSForgotPassWord, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
                LOG_INFO("Phone number is Invalid please fill it");
            }
            else
            {
                bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Next_Forgot_PassWord);
            }
        }

        break;
    }
    case ecMethodId::Scene_Button_Save_Reset_PassWord:
    {
        stResetPassWordInfo resetPassword = stResetPassWordInfo();

        WidgetBase *pSceneResetPassword = _object->getParent();

        if (pSceneResetPassword)
        {
            WidgetBase *pNewPassWord = pSceneResetPassword->getChild(ID_RESET_PASSWORD_TEXTFIELD_ENTER_NEWPASSWORD);
            WidgetBase *pConfirmPassWord = pSceneResetPassword->getChild(ID_RESET_PASSWORD_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD);

            if (pNewPassWord)
            {
                std::string newPassWord = dynamic_cast<SCPSTextField *>(pNewPassWord)->text().toStdString();
                resetPassword.mNewPassWord = newPassWord;
            }
            else
            {
                LOG_ERROR("Pointer Text field new pass word null");
                bRtn = false;
            }

            if (pConfirmPassWord)
            {
                std::string conFirmPassWord = dynamic_cast<SCPSTextField *>(pConfirmPassWord)->text().toStdString();
                resetPassword.mComfirmNewPassWord = conFirmPassWord;
            }
            else
            {
                LOG_ERROR("Pointer Text field confirm pass word null");
                bRtn = false;
            }
        }
        else
        {
            LOG_ERROR("Pointer Scene Reset Pass word Null");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setResetPasswordInformation(resetPassword);
            bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Save_Reset_PassWord);
        }
        break;
    }
    case ecMethodId::Scene_Verify_Label_Resend_Pressed:
    {
        WidgetBase *pVerifyScene = _object->getParent();
        if (pVerifyScene)
        {
            SCPSListOTP *pListOTP = dynamic_cast<SCPSListOTP *>(pVerifyScene->getChild(ID_VERIFY_LIST_OTP));
            if (pListOTP)
            {
                // Clear all content of OTP field and set focus to the first OTP Field
                pListOTP->clearOTP();

                // Set OTP reset flag to reset countDown value
                SharedData::getInstance()->setResetOTPFlag(true);

                // Resend OTP
                SCPS::Scene::action(static_cast<int>(ecSceneActionID::Scene_Verify_Label_Resend_Pressed),(int)ecSCPSScene::SCPSVerify);
            }
            else
            {
                LOG_ERROR("Failed to get List OTP!");
            }
        }
        else
        {
            LOG_ERROR("Failed to get Scene Verify!");
            bRtn = false;
        }

        break;
    }
    case ecMethodId::Scene_Verify_Forgot_Pass_Label_Resend_Pressed:
    {
        WidgetBase* pVerifyScene = _object->getParent();
        if (pVerifyScene)
        {
            SCPSListOTP* pListOTP = dynamic_cast<SCPSListOTP*>(pVerifyScene->getChild(ID_VERIFY_LIST_OTP));
            if (pListOTP)
            {
                // Clear all content of OTP field and set focus to the first OTP Field
                pListOTP->clearOTP();

                // Set OTP reset flag to reset countDown value
                SharedData::getInstance()->setResetOTPFlag(true);

                // Resend OTP
                SCPS::Scene::action(static_cast<int>(ecSceneActionID::Scene_Verify_Forgot_Pass_Label_Resend_Pressed), (int)ecSCPSScene::SCPSSceneVerifyFogotPassWord);
            }
            else
            {
                LOG_ERROR("Failed to get List OTP!");
            }
        }
        else
        {
            LOG_ERROR("Failed to get Scene Verify!");
            bRtn = false;
        }

        break;
    }
    case ecMethodId::Scene_Verify_Button_Exit:
    {
        SCPS::Scene::action((int)ecSceneActionID::Scene_Verify_Button_Exit_Pressed);
        break;
    }
    case ecMethodId::Scene_Verify_Button_Resend:
    {
        WidgetBase* pVerifyScene = _object->getParent();
        if (pVerifyScene)
        {
            // Set Verify Scene to default state
            dynamic_cast<SCPSScene*>(pVerifyScene)->changeToState(ecSceneState::VERIFY_DEFAULT);
            SCPS::Scene::action((int)ecSceneActionID::Scene_Verify_Button_Resend_Pressed, (int)ecSCPSScene::SCPSVerify);
        }
        else
        {
            LOG_ERROR("Failed to get Scene Verify!");
            bRtn = false;
        }
        break;
    }
    case ecMethodId::Scene_Verify_Button_Submit:
    {
        SCPS::Scene::action((int)ecSceneActionID::Scene_Verify_Button_Submit_Pressed);
        break;
    }
    case ecMethodId::Scene_Verify_Forgot_Pass_Button_Submit:
    {
        SCPS::Scene::action((int)ecSceneActionID::Scene_Verify_Forgot_Pass_Button_Submit_Pressed);
        break;
    }
    case ecMethodId::Scene_Button_Navigation_Home:
    {
        bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Navigation_Home);
        break;
    }
    case ecMethodId::Scene_Button_Navigation_Notifications:
    {
        bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Navigation_Notifications);
        break;
    }
    case ecMethodId::Scene_Button_Navigation_Profile:
    {
        bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Navigation_Profile);
        break;
    }
    case ecMethodId::Scene_Button_Personal_Information:
    {
        bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Personal_Information);
        break;
    }
    case ecMethodId::Scene_Button_Save_EditName:
    {
        stEditName editNewName = stEditName();
        WidgetBase* pSceneEditName = _object->getParent();

        if (pSceneEditName)
        {
            SCPSTextField* pTextFieldEditName = dynamic_cast<SCPSTextField*>(pSceneEditName->getChild(ID_EDIT_NAME_TEXTFIELD_EDIT_NAME));

            if (pTextFieldEditName)
            {
                std::string newName = pTextFieldEditName->text().toStdString();
                editNewName.mFullNameEdit = newName;
            }
            else
            {
                LOG_ERROR("Get Text Field Edit Name Failed");
                bRtn = false;
            }
        }
        else
        {
            LOG_ERROR("Get Scene edit name failed");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setEditNewName(editNewName);
            bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Save_EditName);
        }
        break;
    }
    case ecMethodId::Scene_Button_Save_EditPhone:
    {
        stEditPhone editNewPhone = stEditPhone();
        WidgetBase* pSceneEditPhone = _object->getParent();

        if (pSceneEditPhone)
        {
            SCPSTextField* pTextFieldEditPhone = dynamic_cast<SCPSTextField*>(pSceneEditPhone->getChild(ID_EDIT_PHONE_TEXTFIELD_EDIT_PHONE));

            if (pTextFieldEditPhone)
            {
                std::string newPhone = pTextFieldEditPhone->text().toStdString();
                editNewPhone.mPhoneEdit = newPhone;
            }
            else
            {
                LOG_ERROR("Get Text Field Edit phone Failed");
                bRtn = false;
            }
        }
        else
        {
            LOG_ERROR("Get Scene edit phone failed");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setEditNewPhone(editNewPhone);
            bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_Button_Save_EditPhone);
        }
        break;
    }
    case ecMethodId::Scene_EditPass_Button_ChangePass:
    {
        stChangePassWord ChangePassword = stChangePassWord();

        WidgetBase* pSceneChangePassword = _object->getParent();

        if (pSceneChangePassword)
        {
            WidgetBase* pOldPassWord = pSceneChangePassword->getChild(ID_EDIT_PASS_TEXTFIELD_ENTER_OLD_PASS);
            WidgetBase* pNewPassWord = pSceneChangePassword->getChild(ID_EDIT_PASS_TEXTFIELD_ENTER_YOUR_NEW_PASSWORD);
            WidgetBase* pConfirmPassWord = pSceneChangePassword->getChild(ID_EDIT_PASS_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD);

            if (pNewPassWord)
            {
                std::string newPassWord = dynamic_cast<SCPSTextField*>(pNewPassWord)->text().toStdString();
                ChangePassword.mNewPassWord = newPassWord;
            }
            else
            {
                LOG_ERROR("Pointer Text field new pass word null");
                bRtn = false;
            }

            if (pOldPassWord)
            {
                std::string oldPassWord = dynamic_cast<SCPSTextField*>(pOldPassWord)->text().toStdString();
                ChangePassword.mOldPassWord = oldPassWord;
            }
            else
            {
                LOG_ERROR("Pointer Text field old pass word null");
                bRtn = false;
            }

            if (pConfirmPassWord)
            {
                std::string conFirmPassWord = dynamic_cast<SCPSTextField*>(pConfirmPassWord)->text().toStdString();
                ChangePassword.mConfirmPass = conFirmPassWord;
            }
            else
            {
                LOG_ERROR("Pointer Text field confirm pass word null");
                bRtn = false;
            }
        }
        else
        {
            LOG_ERROR("Pointer Scene Edit Pass word Null");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setChangePassWord(ChangePassword);
            bRtn = SCPS::Scene::action((int)ecSceneActionID::Scene_EditPass_Button_ChangePass);
        }

        break;
    }
    case ecMethodId::Scene_Add_New_Car_Button_Button_Pressed:
    {
        // Collect car's infor user inputted
        stCarInfo carInfo = SharedData::getInstance()->getCarInformation();
        SCPSScene* pAddNewCarScene = dynamic_cast<SCPSScene*>(_object->getParent());
        if (pAddNewCarScene)
        {
            SCPSTextField* pTextField = nullptr;
            pTextField = dynamic_cast<SCPSTextField*>(pAddNewCarScene->getChild(ID_ADD_NEW_CAR_TEXTFIELD_LICENSE_PLATE));
            carInfo.mLicensePlate = pTextField->text().toStdString();
            pTextField = dynamic_cast<SCPSTextField*>(pAddNewCarScene->getChild(ID_ADD_NEW_CAR_TEXTFIELD_BRAND));
            carInfo.mBrand = pTextField->text().toStdString();
            carInfo.mIsApproved = "Approved";
            SharedData::getInstance()->setCarInformation(carInfo);

            // Add Event to perform add new vehicle
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new MethodEvent(ecMethodId::Booking_Add_New_Car, _object), ecEventRun::RunNow);
        }
        else
        {
            LOG_ERROR("Failed to get Scene Add New Car!");
            bRtn = false;
        }
        break;
    }
    case ecMethodId::Scene_Remove_Car_Button_Button_Pressed:
    {
        // Remove Car from DB
        SCPSFrame* pCarItem = dynamic_cast<SCPSFrame*>(_object->getParent());
        SCPSListCar* pListCar = dynamic_cast<SCPSListCar*>(pCarItem->getParent());

        // Get Car's License
        std::string sCarLicense = dynamic_cast<SCPSLabel*>(pCarItem->getChild(ID_MY_CAR_ELEMENT_LICENSE_PLATE))->text().toStdString();
        int removeIdx = pListCar->carIndex(pCarItem);
        stCarRemoveInfo removeInfo;
        removeInfo.mLicensePlate = sCarLicense;
        removeInfo.m_removeIndex = removeIdx;

        SharedData::getInstance()->setVehicleRemoveInfo(removeInfo);

        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new MethodEvent(ecMethodId::Booking_Remove_Car, _object), ecEventRun::RunNow);

        break;
    }
    case ecMethodId::Scene_My_Booking_Button_Check_In:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new MethodEvent(ecMethodId::My_Booking_Check_In, _object), ecEventRun::RunNow);
        
        break;
    }
    case ecMethodId::Scene_My_Booking_Button_Check_Out:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new MethodEvent(ecMethodId::My_Booking_Check_Out, _object), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_New_Booking_Button_Button_Pressed:
    {
        // Request update ParkingSpot Information
        stVehicleBookingInfo vehicleInfo;
        WidgetBase* vehicleItem = _object->getParent();
        vehicleInfo.mLicensePlate = dynamic_cast<SCPSLabel*>(vehicleItem->getChild(ID_MY_CAR_ELEMENT_LICENSE_PLATE))->text().toStdString();
        SharedData::getInstance()->setVehicleBookingInfo(vehicleInfo);
        SCPS::Scene::action((int)ecSceneActionID::Scene_New_Booking_Button_Button_Pressed);
        break;
    }
    case ecMethodId::Scene_Booking_ParkingSpot_Press_A1:
    case ecMethodId::Scene_Booking_ParkingSpot_Press_A2:
    case ecMethodId::Scene_Booking_ParkingSpot_Press_A3:
    {
        bool isAvailable = false;
        std::string parkingSpotId = dynamic_cast<SCPSButton*>(_object)->text().toStdString();
        QList<stParkingSpotInfo> parkingSpotInfos = SharedData::getInstance()->getParkingSpotInfo();
        for (auto spot : parkingSpotInfos)
        {
            if (spot.mParkingSpotID.compare(parkingSpotId) == 0)
            {
                if (spot.mState == stParkingSpotInfo::ecParkingState::Available)
                {
                    isAvailable = true;
                }
            }
        }

        // If Is available -> Process new booking
        if (isAvailable)
        {
            WidgetBase* entryMap = _object->getParent();
            WidgetBase* pBookingScene = entryMap->getParent();
            SCPSTextField* amountTextField = dynamic_cast<SCPSTextField*>(pBookingScene->getChild(ID_BOOKING_TEXTFIELD_AMOUNT));
            if (amountTextField->text().compare("") != 0)
            {
                stVehicleBookingInfo bookingInfo = SharedData::getInstance()->getVehicleBookingInfo();
                bookingInfo.mParkingSpotID = parkingSpotId;
                bookingInfo.mPeriod = "hours";
                bookingInfo.mAmount = amountTextField->text().toStdString();
                SharedData::getInstance()->setVehicleBookingInfo(bookingInfo);
                // Move to Scene confirm booking
                SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSConfirmBooking, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
                //stVehicleBookingInfo bookingInfo = SharedData::getInstance()->getVehicleBookingInfo();
                //bookingInfo.mParkingSpotID = parkingSpotId;
                //bookingInfo.mPeriod = "hours";
                //bookingInfo.mAmount = amountTextField->text().toStdString();
                //SharedData::getInstance()->setVehicleBookingInfo(bookingInfo);
                //QList<std::string> queryInput;
                //QDateTime dateTime = QDateTime::currentDateTime();
                //std::string sDateTime = dateTime.toString(DB_TIME_FORMAT).toStdString();
                //std::string sPeriod = bookingInfo.mAmount + " " + bookingInfo.mPeriod;
                //std::string sAmount = std::to_string((std::stoi(bookingInfo.mAmount) *5)) + "000";
                //queryInput.emplace_back(bookingInfo.mParkingSpotID.substr(1));
                //queryInput.emplace_back(bookingInfo.mLicensePlate);
                //queryInput.emplace_back(sDateTime);
                //queryInput.emplace_back(sPeriod);
                //queryInput.emplace_back(sAmount);
                //// Insert new Booking Record
                //CoS::DB::requestQuery(ecTableID::DB_BOOKING_RECORDS, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);
                //stBookingRecord bookingRecord;
                //bookingRecord.mBookingID = "N/A";
                //bookingRecord.mParkingSpotID = bookingInfo.mParkingSpotID.substr(1);
                //bookingRecord.mLicensePlate = bookingInfo.mLicensePlate;
                //bookingRecord.mStartTime = sDateTime;
                //bookingRecord.mPeriod = sPeriod;
                //bookingRecord.mPrice = sAmount;
                //SharedData::getInstance()->setBookingRecordInfomation(bookingRecord);
                //QList<std::string> queryInput1;
                //queryInput1.emplace_back(bookingInfo.mLicensePlate);
                //queryInput1.emplace_back("Booking");
                //queryInput1.emplace_back(parkingSpotId.substr(1));
                //SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneMyBooking, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
                //CoS::DB::requestQuery(ecTableID::DB_PARKING_SPOTS, DWORD_MAX, queryInput1, eCreateQueryType::QueryUpdate, nullptr);
                //SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSMyCar, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward_Force), ecEventRun::RunNow);
            }
        }
        break;
    }
    case ecMethodId::Scene_Confirm_Booking_Continue:
    {
        // Create new Booking Record -> Insert into DB
        stVehicleBookingInfo bookingInfo = SharedData::getInstance()->getVehicleBookingInfo();
        QList<std::string> queryInput;
        QDateTime dateTime = QDateTime::currentDateTime();
        dateTime = dateTime.addSecs(15 * 60);
        std::string sDateTime = dateTime.toString(DB_TIME_FORMAT).toStdString();
        std::string sPeriod = bookingInfo.mAmount + " " + bookingInfo.mPeriod;
        std::string sAmount = std::to_string((std::stoi(bookingInfo.mAmount) *5)) + ".000";
        queryInput.emplace_back(bookingInfo.mParkingSpotID.substr(1));
        queryInput.emplace_back(bookingInfo.mLicensePlate);
        queryInput.emplace_back(sDateTime);
        queryInput.emplace_back(sPeriod);
        queryInput.emplace_back(sAmount);
        // Insert new Booking Record
        CoS::DB::requestQuery(ecTableID::DB_BOOKING_RECORDS, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);

        // Request Update Booking Record List
        SCPS::Booking::action((int)ecBookingActionID::Refresh_Booking_Record_List);

        // Insert new Invoice
        //stInvoice invoiceInfo;
        //QList<stBookingRecord> bookingRecordList = SharedData::getInstance()->getBookingRecordInfoList();
        //for (auto bookingRecord : bookingRecordList)
        //{
        //    SharedData::getInstance()->setBookingRecordInfomation(bookingRecord);   
        //    // Find the newest booking Record created
        //    if (bookingRecord.mLicensePlate.compare(bookingInfo.mLicensePlate))
        //    {
        //        queryInput.clear();
        //        queryInput.emplace_back(bookingRecord.mBookingID);
        //        queryInput.emplace_back(bookingRecord.mPeriod);
        //        queryInput.emplace_back("5000");    // Price per hour
        //        queryInput.emplace_back(bookingRecord.mPrice); // Amount
        //        queryInput.emplace_back("https://example.com/qrcode");
        //        queryInput.emplace_back("VN123456");
        //        queryInput.emplace_back("0");
        //        // Request insert new Invoice into DB
        //        CoS::DB::requestQuery(ecTableID::DB_INVOICES, DWORD_MAX, queryInput, eCreateQueryType::QuerySeach, nullptr);
        //        SCPS::Booking::action((int)ecBookingActionID::Refresh_Invoice_List);
        //    }
        //}

        // Add 15p to Vehicle ExpiryTime
        dateTime = QDateTime::currentDateTime();
        dateTime = dateTime.addSecs(15 * 60);
        sDateTime = dateTime.toString(DB_TIME_FORMAT).toStdString();
        bookingInfo.mVehicleExpiryTime = sDateTime;
        queryInput.clear();
        queryInput.emplace_back("ExpiryTime");
        queryInput.emplace_back(sDateTime.c_str());
        queryInput.emplace_back(bookingInfo.mLicensePlate);
        CoS::DB::requestQuery(ecTableID::DB_VEHICLES, DWORD_MAX, queryInput, eCreateQueryType::QueryUpdate, nullptr);
        
        // Update Parking Spot State to Booking
        queryInput.clear();
        queryInput.emplace_back(bookingInfo.mLicensePlate);
        queryInput.emplace_back("Booking");
        queryInput.emplace_back(bookingInfo.mParkingSpotID.substr(1));
        CoS::DB::requestQuery(ecTableID::DB_PARKING_SPOTS, DWORD_MAX, queryInput, eCreateQueryType::QueryUpdate, nullptr);

        // Update back vehicle booking Info
        SharedData::getInstance()->setVehicleBookingInfo(bookingInfo);

        // Move to Scene Payment
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSPayment, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Payment_Pay:
    {
        stVehicleBookingInfo bookingInfo = SharedData::getInstance()->getVehicleBookingInfo();
        std::string newExpiryTime = "";
        QDateTime dateTime = QDateTime::fromString(bookingInfo.mVehicleExpiryTime.c_str(), DB_TIME_FORMAT);
        std::string sPeriod;
        sPeriod.push_back(bookingInfo.mPeriod[0]);
        dateTime = dateTime.addSecs(std::stoi(bookingInfo.mAmount) * 3600);
        std::string sDateTime = dateTime.toString(DB_TIME_FORMAT).toStdString();
        QList<std::string> queryInput;
        queryInput.clear();
        queryInput.emplace_back("ExpiryTime");
        queryInput.emplace_back(sDateTime.c_str());
        queryInput.emplace_back(bookingInfo.mLicensePlate);
        CoS::DB::requestQuery(ecTableID::DB_VEHICLES, DWORD_MAX, queryInput, eCreateQueryType::QueryUpdate, nullptr);

        QList<stBookingRecord> bookingRecordList = SharedData::getInstance()->getBookingRecordInfoList();
        QList<stBookingRecord> temp;
        
        for (auto bookingRecord : bookingRecordList)
        {
            if (bookingRecord.mLicensePlate.compare(bookingInfo.mLicensePlate) == 0)
            {
                temp.emplace_back(bookingRecord);
            }
        }

        queryInput.clear();
        queryInput.emplace_back("PaymentStatus");
        queryInput.emplace_back("1");
        queryInput.emplace_back(temp.at(temp.size()-1).mBookingID.c_str());
        CoS::DB::requestQuery(ecTableID::DB_INVOICES, DWORD_MAX, queryInput, eCreateQueryType::QueryUpdate, nullptr);

        queryInput.clear();
        queryInput.emplace_back(bookingInfo.mLicensePlate);
        queryInput.emplace_back("Using");
        queryInput.emplace_back(bookingInfo.mParkingSpotID.substr(1));
        CoS::DB::requestQuery(ecTableID::DB_PARKING_SPOTS, DWORD_MAX, queryInput, eCreateQueryType::QueryUpdate, nullptr);

        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSMyCar, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward_Force), ecEventRun::RunNow);

        break;
    }
    case ecMethodId::Scene_MyCar_Label_Edit_Car:
    {
        stInforEditCar inforLicense = stInforEditCar();
        WidgetBase* pFrameCar = _object->getParent();
        if (pFrameCar)
        {
            SCPSLabel* pLabelLisence = dynamic_cast<SCPSLabel*>(pFrameCar->getChild(ID_MY_CAR_ELEMENT_LICENSE_PLATE));
            std::string lisence = pLabelLisence->text().toStdString();
            inforLicense.mLicensePlate = lisence;
        }
        else
        {
            LOG_ERROR("Get false");
            bRtn = false;
        }

        if (bRtn)
        {
            SharedData::getInstance()->setLicensePlateCarEdit(inforLicense);
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSEditCar, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
        }

        break;
    }
    case ecMethodId::Scene_Edit_Car_Save_Edit_Car:
    {
        stChangeInforEditCar carInforChanged = stChangeInforEditCar();
        WidgetBase* pEditCar = _object->getParent();

        if (pEditCar)
        {
            SCPSTextField* pBrandInput = dynamic_cast<SCPSTextField*>(pEditCar->getChild(ID_EDIT_CAR_TEXTFIELD_BRAND));
            if (pBrandInput)
            {
                std::string brandInfor = pBrandInput->text().toStdString();
                carInforChanged.mInforCarChanged = brandInfor;
            }
            else
            {
                LOG_ERROR("Get text field brand failed");
            }
        }
        else
        {
            LOG_ERROR("Get scene edit car failed");
            bRtn = false;
        }

        if (bRtn)
        {
            stInforEditCar carinfor = SharedData::getInstance()->getLicensePlateCarEdit();
            SharedData::getInstance()->setCarInforChanged(carInforChanged);
            QList<std::string> queryInput;
            queryInput.emplace_back("Brand");
            queryInput.emplace_back(carInforChanged.mInforCarChanged);
            queryInput.emplace_back(carinfor.mLicensePlate);

            bool err = true;
            err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES,DWORD_MAX, queryInput, eCreateQueryType::QueryUpdate, nullptr);

            if ((int)err == 0)
            {
                SCPSLabel* pChangeDone = dynamic_cast<SCPSLabel*>(pEditCar->getChild(ID_EDIT_CAR_LABEL_CHANGE_BRAND_SUCCESS));
                pChangeDone->setVisible(true);
                SCPS::Booking::action((int)ecBookingActionID::Mycar_Load_Vehicle_Update);
            }
        }
        break;
    }
    default:
        break;
    }

    return bRtn;

}
