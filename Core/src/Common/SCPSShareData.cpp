#include <Common/SCPSShareData.h>
#include <Common/SCPSEnumDeclare.h>
#include <Interface/WidgetBase.h>
#include <Component/SCPSTextField.h>

SharedData *SharedData::m_Instance = nullptr;

SharedData *SharedData::getInstance()
{
    if (!m_Instance)
    {
        m_Instance = new SharedData();
    }

    return m_Instance;
}

ecSCPSScene SharedData::getCurrentScene()
{
    return m_currentScene;
}

void SharedData::setCurrentScene(const ecSCPSScene &_currentScene)
{
    if (_currentScene != m_currentScene)
    {
        std::string msg = "Changed current Scene to: " + SCPSEnumDeclare::getInstance()->convertToSceneString(_currentScene);
        LOG_INFO(msg);
        m_currentScene = _currentScene;
    }
}

void SharedData::setSignUpInformation(const stSignUpInfo &_signUpInfo)
{
    m_signUpInfo = _signUpInfo;
}

stSignUpInfo SharedData::getSignUpInfomation()
{
    return m_signUpInfo;
}

void SharedData::setSignInInformation(const stSignInInfo& _signInInfo)
{
    m_signInInfo = _signInInfo;
}

stSignInInfo SharedData::getSignInInfomation()
{
    return m_signInInfo;
}

int SharedData::getInvalidBitMask(const ecSCPSScene& _sceneId)
{
    int bitMask = 0;
    switch (_sceneId)
    {
    case ecSCPSScene::SCPSSignUp:
        bitMask = m_signUpInvalidBitMask;
        break;
    case ecSCPSScene::SCPSSignIn:
        bitMask = m_signInInvalidBitMask;
        break;
    case ecSCPSScene::SCPSForgotPassWord:
        bitMask = m_forGotPassWordBitMask;
        break;
    case ecSCPSScene::SCPSResetPassWord:
        bitMask = m_resetPasswordBitMask;
        break;
    case ecSCPSScene::SCPSEditPassWord:
        bitMask = m_changePassWordBitMask;
        break;
    default:
        break;
    }

    return bitMask;
}

void SharedData::setSignUpInvalidBitMask(const int &_bitMask)
{
    m_signUpInvalidBitMask = _bitMask;
}

void SharedData::setPhoneNumberForgot(const stPhoneForgotInfor &_phoneNumberForgot)
{
    m_phoneNumberForgot = _phoneNumberForgot;
}

void SharedData::setForGotPasswordBitmask(const int &_bitMask)
{
    m_forGotPassWordBitMask = _bitMask;
}

stPhoneForgotInfor SharedData::getPhoneNumberForgot()
{
    return m_phoneNumberForgot;
}

void SharedData::setResetPasswordInformation(const stResetPassWordInfo &_resetPassWordInfor)
{
    m_ResetPassWordInfor = _resetPassWordInfor;
}

stResetPassWordInfo SharedData::getResetPasswordInfor()
{
    return m_ResetPassWordInfor;
}

void SharedData::setResetPassWordBitMask(const int &_bitMask)
{
    m_resetPasswordBitMask = _bitMask;
}
std::string SharedData::getOTPValue()
{
    return m_otpValue;
}

void SharedData::setOTPValue(const std::string &_val)
{
    m_otpValue = _val;
}

void SharedData::setResetOTPFlag(const bool& _resetFlag)
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    m_resetOTP = _resetFlag;
}

bool SharedData::isResetOTP()
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    return m_resetOTP;
}

void SharedData::setOTPGene(const std::vector<std::string>& _otpVal)
{
    OtpList = _otpVal;
}

std::vector<std::string> SharedData::getOTPGene()
{
    return OtpList;
}

void SharedData::setSignInInvalidBitMask(const int& _bitMask)
{
    m_signInInvalidBitMask = _bitMask;
}

void SharedData::SetInformationAccount(const stSignUpInfo& _information)
{
    m_InformationAccoutList.push_back(_information);
}

stSignUpInfo* SharedData::GetInformationAccoutByPhone(const std::string& _phoneNumber)
{
    for (auto& _infor : m_InformationAccoutList)
    {
        if (_phoneNumber.compare(_infor.mPhoneNumber) == 0)
        {
            return &_infor;
        }
    }
    return nullptr;
}

void SharedData::setEditNewName(const stEditName& _editName)
{
    m_EditName = _editName;
}

stEditName SharedData::getEditNewName()
{
    return m_EditName;
}

void SharedData::setEditNewPhone(const stEditPhone& _editPhone)
{
    m_PhoneEdit = _editPhone;
}

stEditPhone SharedData::getEditNewPhone()
{
    return m_PhoneEdit;
}

void SharedData::setChangePassWord(const stChangePassWord& _changePassInfor)
{
    m_ChangePassWord = _changePassInfor;
}

stChangePassWord SharedData::getPassWordSceneChanged()
{
    return m_ChangePassWord;
}

void SharedData::setChangePassInvalidBitMask(const int& _bitMask)
{
    m_changePassWordBitMask = _bitMask;
}

void SharedData::setQueryAccountInfo(const stQueryAccountInfo& _accoutInfo)
{
    m_DBAccountInfo = _accoutInfo;
}

stQueryAccountInfo SharedData::getQueryAccountInfo()
{
    return m_DBAccountInfo;
}

stCarInfo SharedData::getCarInformation()
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    return m_carInfo;
}

void SharedData::setCarInformation(const stCarInfo& _carInfo)
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    m_carInfo = _carInfo;
}

void SharedData::setDBCarInformation(std::vector<stCarInfo> _dbCarInfo)
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    m_DBVehicleInfos = _dbCarInfo;
}

std::vector<stCarInfo> SharedData::getDBCarInformation()
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    return m_DBVehicleInfos;
}

void SharedData::setVehicleRemoveInfo(const stCarRemoveInfo& _carInfo)
{
    m_carRemoveInfo = _carInfo;
}

stCarRemoveInfo SharedData::getVehicleRemoveInfo()
{
    return m_carRemoveInfo;
}

stParkingSpotId SharedData::getParkingSpotId()
{
    return m_ParkingSpotId;
}

void SharedData::setParkingSpotId(const stParkingSpotId& _parkingSpotId)
{
    m_ParkingSpotId = _parkingSpotId;
}

void SharedData::setBookingRecordInfomation(const stBookingRecord& _bookingRecord)
{
    m_bookingRecordInfo = _bookingRecord;
}

stBookingRecord SharedData::getBookingRecordInfomation()
{
    return m_bookingRecordInfo;
}

void SharedData::setBookingRecordInfoList(QList<stBookingRecord> _bookingRecordInfo)
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    m_bookingRecordInfoList = _bookingRecordInfo;
}

QList<stBookingRecord> SharedData::getBookingRecordInfoList()
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    return m_bookingRecordInfoList;
}

void SharedData::setInvoiceInformation(const stInvoice& _invoiceInfo)
{
    m_invoiceInfo = _invoiceInfo;
}

stInvoice SharedData::getInvoiceInformation()
{
    return m_invoiceInfo;
}

void SharedData::setInvoiceInfoList(QList<stInvoice> _invoiceInfoList)
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    m_invoiceInfoList = _invoiceInfoList;
}

QList<stInvoice> SharedData::getInvoiceInfoList()
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    return m_invoiceInfoList;
}

QList<stParkingSpotInfo> SharedData::getParkingSpotInfo()
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    return m_parkingSpotInfo;
}

void SharedData::setParkingSpotInfo(const QList<stParkingSpotInfo>& _parkingSpotInfo)
{
    std::lock_guard<std::mutex> lock(m_shareDataLock);
    m_parkingSpotInfo = _parkingSpotInfo;
}

void SharedData::setVehicleBookingInfo(const stVehicleBookingInfo& _vehicleBooking)
{
    m_vehicleBookingInfo = _vehicleBooking;
}

stVehicleBookingInfo SharedData::getVehicleBookingInfo()
{
    return m_vehicleBookingInfo;
}

stInforEditCar SharedData::getLicensePlateCarEdit()
{
    return m_LicensePlateCarEdit;
}

void SharedData::setLicensePlateCarEdit(const stInforEditCar& _licensecaredit)
{
    m_LicensePlateCarEdit = _licensecaredit;
}

stChangeInforEditCar SharedData::getCarInforChanged()
{
    return m_CarInforChanged;
}

void SharedData::setCarInforChanged(const stChangeInforEditCar& _inforCarChanged)
{
    m_CarInforChanged = _inforCarChanged;
}

void SharedData::setDBOTP(const std::string& _dbOtp)
{
    m_DB_OTP = _dbOtp;
}

std::string SharedData::getDBOTP()
{
    return m_DB_OTP;
}

void SharedData::setSystemRole(const ecRole& _systemRole)
{
    m_systemRole = _systemRole;
}

ecRole SharedData::getSystemRole()
{
    return m_systemRole;
}