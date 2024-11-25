#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

struct stSignUpInfo
{
    stSignUpInfo() = default;
    ~stSignUpInfo() = default;

    std::string mPhoneNumber{ "" };
    std::string mPassWord{ "" };
    std::string mConfirmPassWord{ "" };
    std::string mFullName{ "" };
};

struct stPhoneForgotInfor
{
    stPhoneForgotInfor() = default;
    ~stPhoneForgotInfor() = default;
    std::string mPhoneNumber{ "" };
};

struct stSignInInfo
{
    stSignInInfo() = default;
    ~stSignInInfo() = default;

    std::string mUserName{ "" };
    std::string mPassword{ "" };
};

class WidgetBase;
class SCPS_API SharedData
{
public:
	~SharedData() = default;
	static SharedData* getInstance();

    ecSCPSScene getCurrentScene();
    void setCurrentScene(const ecSCPSScene&);

    void setSignUpInformation(const stSignUpInfo&);
    stSignUpInfo getSignUpInfomation();
    int getInvalidBitMask(const ecSCPSScene&);
    void setSignUpInvalidBitMask(const int&);
    void setPhoneNumberForgot(const stPhoneForgotInfor&);
    stPhoneForgotInfor getPhoneNumberForgot();
    void setForGotPasswordBitmask(const int&);

private:
    SharedData() = default;
	static SharedData* m_Instance;

    // Scene Monitoring
    ecSCPSScene m_currentScene {ecSCPSScene::None};

private:
    stSignUpInfo m_signUpInfo;
    stPhoneForgotInfor m_phoneNumberForgot;
    int m_signUpInvalidBitMask;
    int m_forGotPassWordBitMask;
};
