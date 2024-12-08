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

struct stResetPassWordInfo
{
    stResetPassWordInfo() = default;
    ~stResetPassWordInfo() = default;
    std::string mNewPassWord{""};
    std::string mComfirmNewPassWord{""};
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

    // Information account
    void SetInformationAccount(const stSignUpInfo&);
    stSignUpInfo* GetInformationAccoutByPhone(const std::string&);

private:
    SharedData() = default;
    static SharedData *m_Instance;

    // Scene Monitoring
    ecSCPSScene m_currentScene{ecSCPSScene::None};

private:
    stSignUpInfo m_signUpInfo;
    stPhoneForgotInfor m_phoneNumberForgot;
    stResetPassWordInfo m_ResetPassWordInfor;
    int m_signUpInvalidBitMask;
    int m_forGotPassWordBitMask;
    int m_resetPasswordBitMask;
    std::vector<stSignUpInfo> m_InformationAccoutList;

    // Array stored otp key user inputed -> X is unknown key
    std::string m_otpValue{"XXXX"};
    std::string m_otpValueGene;
    bool m_resetOTP{true}; // This flag used to renew OTP Scene (Ex: counter)

private:
    std::mutex m_shareDataLock;
    stSignInInfo m_signInInfo;
    int m_signInInvalidBitMask;
};
