#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>

struct stSignUpInfo
{
    stSignUpInfo() = default;
    ~stSignUpInfo() = default;

    std::string mPhoneNumber{""};
    std::string mPassWord{""};
    std::string mConfirmPassWord{""};
    std::string mFullName{""};
    bool mIsApproved{ true };
};

struct stPhoneForgotInfor
{
    stPhoneForgotInfor() = default;
    ~stPhoneForgotInfor() = default;
    std::string mPhoneNumber{""};
};

struct stSignInInfo
{
    stSignInInfo() = default;
    ~stSignInInfo() = default;

    std::string mPhoneNumber{""};
    std::string mPassword{""};
};

struct stQueryAccountInfo
{
    stQueryAccountInfo() = default;
    ~stQueryAccountInfo() = default;

    std::string mAccountId{ "" };
    std::string mPassWord{ "" };
    std::string mFullName{ "" };
    bool mApproveStatus{ false };
};

struct stResetPassWordInfo
{
    stResetPassWordInfo() = default;
    ~stResetPassWordInfo() = default;
    std::string mNewPassWord{""};
    std::string mComfirmNewPassWord{""};
};

struct stEditName
{
    stEditName() = default;
    ~stEditName() = default;
    std::string mFullNameEdit{ "" };
};

struct stEditPhone
{
    stEditPhone() = default;
    ~stEditPhone() = default;
    std::string mPhoneEdit{ "" };
};

struct stChangePassWord
{
    stChangePassWord() = default;
    ~stChangePassWord() = default;
    std::string mOldPassWord{ "" };
    std::string mNewPassWord{ "" };
    std::string mConfirmPass{ "" };
};

struct stCarInfo
{
    stCarInfo() = default;
    ~stCarInfo() = default;
    std::string mLicensePlate{ "" };
    std::string mBrand{ "" };
    std::string mColor{ "Red" };
    std::string mIsApproved{ "Approved" };
};

struct stCarRemoveInfo
{
    stCarRemoveInfo() = default;
    ~stCarRemoveInfo() = default;
    std::string mLicensePlate{ "" };
    int m_removeIndex{ -1 };
};

struct stParkingSpotId
{
    stParkingSpotId() = default;
    ~stParkingSpotId() = default;
    std::string mParkingSpotId{ "" };
};

class WidgetBase;
class SCPS_API SharedData
{
public:
    ~SharedData() = default;
    static SharedData *getInstance();

    ecSCPSScene getCurrentScene();
    void setCurrentScene(const ecSCPSScene &);

    // Sign Up
    void setSignUpInformation(const stSignUpInfo &);
    stSignUpInfo getSignUpInfomation();
    int getInvalidBitMask(const ecSCPSScene &);
    void setSignUpInvalidBitMask(const int &);
    void setPhoneNumberForgot(const stPhoneForgotInfor &);
    stPhoneForgotInfor getPhoneNumberForgot();
    void setForGotPasswordBitmask(const int &);
    void setResetPasswordInformation(const stResetPassWordInfo &);
    stResetPassWordInfo getResetPasswordInfor();
    void setResetPassWordBitMask(const int &);

    // OTP
    void setOTPValue(const std::string &);
    std::string getOTPValue();
    void setResetOTPFlag(const bool &);
    bool isResetOTP();
    std::string getOTPGene();
    void setOTPGene(const std::string &);
    // sign in
    void setSignInInformation(const stSignInInfo&);
    stSignInInfo getSignInInfomation();
    void setSignInInvalidBitMask(const int&);
    void setEditNewName(const stEditName&);
    stEditName getEditNewName();
    void setEditNewPhone(const stEditPhone&);
    stEditPhone getEditNewPhone();
    void setChangePassWord(const stChangePassWord&);
    stChangePassWord getPassWordSceneChanged();
    void setChangePassInvalidBitMask(const int& _bitMask);
    stParkingSpotId getParkingSpotId();
    void setParkingSpotId(const stParkingSpotId&);

    // Information account
    void SetInformationAccount(const stSignUpInfo&);
    stSignUpInfo* GetInformationAccoutByPhone(const std::string&);

    // Car Information
    void setCarInformation(const stCarInfo&);
    stCarInfo getCarInformation();
    void setDBCarInformation(std::vector<stCarInfo>);
    std::vector<stCarInfo> getDBCarInformation();
    void setVehicleRemoveInfo(const stCarRemoveInfo&);
    stCarRemoveInfo getVehicleRemoveInfo();

    // Query Account Info
    stQueryAccountInfo getQueryAccountInfo();
    void setQueryAccountInfo(const stQueryAccountInfo&);

private:
    SharedData() = default;
    static SharedData *m_Instance;

    // Scene Monitoring
    ecSCPSScene m_currentScene{ecSCPSScene::None};

private:
    stSignUpInfo m_signUpInfo;
    stPhoneForgotInfor m_phoneNumberForgot;
    stResetPassWordInfo m_ResetPassWordInfor;
    stEditName m_EditName;
    stEditPhone m_PhoneEdit;
    stChangePassWord m_ChangePassWord;
    stParkingSpotId m_ParkingSpotId;
    int m_signUpInvalidBitMask;
    int m_forGotPassWordBitMask;
    int m_resetPasswordBitMask;
    int m_changePassWordBitMask;
    std::vector<stSignUpInfo> m_InformationAccoutList;

    // Array stored otp key user inputed -> X is unknown key
    std::string m_otpValue{"XXXX"};
    std::string m_otpValueGene;
    bool m_resetOTP{true}; // This flag used to renew OTP Scene (Ex: counter)

private:
    std::mutex m_shareDataLock;
    stSignInInfo m_signInInfo;
    int m_signInInvalidBitMask;

    // Car Infor
    stCarInfo m_carInfo;
    std::vector<stCarInfo> m_DBVehicleInfos;
    stCarRemoveInfo m_carRemoveInfo;
    
    // Query
    stQueryAccountInfo m_DBAccountInfo;
};
