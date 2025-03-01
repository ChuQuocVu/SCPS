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
    std::string mRole{ "2" };
    std::string mRegistrationDate{ "" };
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
    stQueryAccountInfo(const std::string& _fullName="", const std::string& _passWord="", const std::string& _accountId="") :
        mFullName(_fullName),
        mPassWord(_passWord),
        mAccountId(_accountId)
    {

    }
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

struct stBookingRecord
{
    stBookingRecord() = default;
    ~stBookingRecord() = default;
    std::string mBookingID{ "" };
    std::string mParkingSpotID{ "" };
    std::string mLicensePlate{ "" };
    std::string mStartTime{ "" };
    std::string mPeriod{ "" };
    std::string mPrice{ "" };

    std::string calculateExpiredTime()
    {
        std::string result = "";
        QDateTime dateTime = QDateTime::fromString(QString(mStartTime.c_str()), "yyyy-MM-dd HH:mm:ss.zzz");
        QRegularExpression regex(R"((\d+)\s*(hour?|hours?|days?|day?|months?|month?))", QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch match = regex.match(mPeriod.c_str());
        if (!match.hasMatch()) {
            std::string msg = "Invalid input string:" + mPeriod;
            LOG_ERROR(msg);
            return "";
        }

        int amount = match.captured(1).toInt(); // Extract the numeric value
        QString unit = match.captured(2).toLower(); // Extract the time unit

        if (unit.startsWith("hour") || unit.startsWith("hours"))
        {
            dateTime = dateTime.addSecs(amount * 3600);
        }
        else if (unit.startsWith("day") || unit.startsWith("days"))
        {
            dateTime = dateTime.addDays(amount);
        }
        else if (unit.startsWith("month") || unit.startsWith("months"))
        {
            dateTime = dateTime.addMonths(amount);
        }
        else
        {
            std::string msg = "Unknown time unit:" + unit.toStdString();
            LOG_ERROR(msg);
        }
        result = dateTime.toString("dd/MM/yyyy").toStdString();
        return result;
    }
};

struct stInvoice
{
    stInvoice() = default;
    ~stInvoice() = default;
    std::string mInvoiceID{ "" };
    std::string mBookingID{ "" };
    std::string mPeriod{ "" };
    std::string mPrice{ "" };
    std::string mAmount{ "" };
    std::string mQRCodeURL{ "" };
    std::string mVNPayTransactionID{ "" };
    std::string mPaymentStatus{ "" };
};

struct stParkingSpotInfo
{
    enum class ecParkingState
    {
        None = 0,
        Available,
        Booking,
        Using,
        MAX
    };

    stParkingSpotInfo() = default;
    ~stParkingSpotInfo() = default;
    std::string mParkingSpotID{ "" };
    std::string mLicensePlate{ "" };
    ecParkingState mState{ ecParkingState::Available };
    ecParkingState mPreState{ ecParkingState::Available };
    std::string getStateColor(ecParkingState _state)
    {
        std::string color = "";
        switch (_state)
        {
        case stParkingSpotInfo::ecParkingState::Available:
            color = ID_BOOKING_AVAILABLE_PATH;
            break;
        case stParkingSpotInfo::ecParkingState::Booking:
            color = ID_BOOKING_BOOKING_PATH;
            break;
        case stParkingSpotInfo::ecParkingState::Using:
            color = ID_BOOKING_USING_PATH;
            break;
        default:
            break;
        }

        return color;
    }
};

struct stVehicleBookingInfo
{
    stVehicleBookingInfo() = default;
    ~stVehicleBookingInfo() = default;
    std::string mLicensePlate{ "" };
    std::string mParkingSpotID{ "" };
    std::string mPeriod{ "" };
    std::string mAmount{ "" };
    std::string mVehicleExpiryTime{""};
};

struct stInforEditCar
{
    stInforEditCar() = default;
    ~stInforEditCar() = default;
    std::string mLicensePlate = { "" };
};

struct stChangeInforEditCar
{
    stChangeInforEditCar() = default;
    ~stChangeInforEditCar() = default;
    std::string mInforCarChanged{ "" };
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
    std::vector<std::string> getOTPGene();
    void setOTPGene(const std::vector<std::string> &);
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

    // Booking Record Information
    void setBookingRecordInfomation(const stBookingRecord&);
    stBookingRecord getBookingRecordInfomation();
    void setBookingRecordInfoList(QList<stBookingRecord>);
    QList<stBookingRecord> getBookingRecordInfoList();

    // Invoice Information
    void setInvoiceInformation(const stInvoice&);
    stInvoice getInvoiceInformation();
    void setInvoiceInfoList(QList<stInvoice>);
    QList<stInvoice> getInvoiceInfoList();
    // Parking Spot Information
    void setParkingSpotInfo(const QList<stParkingSpotInfo>&);
    QList<stParkingSpotInfo> getParkingSpotInfo();

    // Vehicle Booking Info
    void setVehicleBookingInfo(const stVehicleBookingInfo&);
    stVehicleBookingInfo getVehicleBookingInfo();

    // Query Account Info
    stQueryAccountInfo getQueryAccountInfo();
    void setQueryAccountInfo(const stQueryAccountInfo&);

    // Edit car
    stInforEditCar getLicensePlateCarEdit();
    void setLicensePlateCarEdit(const stInforEditCar&);

    stChangeInforEditCar getCarInforChanged();
    void setCarInforChanged(const stChangeInforEditCar&);
    
    //DB_OTP
    void setDBOTP(const std::string&);
    std::string getDBOTP();

    // System Role
    void setSystemRole(const ecRole&);
    ecRole getSystemRole();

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
    stInforEditCar m_LicensePlateCarEdit;
    stChangeInforEditCar m_CarInforChanged;
    int m_signUpInvalidBitMask;
    int m_forGotPassWordBitMask;
    int m_resetPasswordBitMask;
    int m_changePassWordBitMask;
    std::vector<stSignUpInfo> m_InformationAccoutList;

    // Array stored otp key user inputed -> X is unknown key
    std::string m_otpValue{"XXXX"};
    std::string m_otpValueGene;
    bool m_resetOTP{true}; // This flag used to renew OTP Scene (Ex: counter)
    std::vector<std::string> OtpList;

private:
    std::mutex m_shareDataLock;
    stSignInInfo m_signInInfo;
    int m_signInInvalidBitMask;

    // Car Infor
    stCarInfo m_carInfo;
    std::vector<stCarInfo> m_DBVehicleInfos;
    stCarRemoveInfo m_carRemoveInfo;

    // Booking Record Info
    stBookingRecord m_bookingRecordInfo;
    QList<stBookingRecord> m_bookingRecordInfoList;

    // Invoice Info
    stInvoice m_invoiceInfo;
    QList<stInvoice> m_invoiceInfoList;
    // ParkingSpot Information
    QList<stParkingSpotInfo> m_parkingSpotInfo;

    // Booking Vehicle Info
    stVehicleBookingInfo m_vehicleBookingInfo;
    
    // Query
    stQueryAccountInfo m_DBAccountInfo;

    //DB_OTP
    std::string m_DB_OTP;

    // System Role
    ecRole m_systemRole;
};
