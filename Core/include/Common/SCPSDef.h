#pragma once
#include <pch.h>

#define BYTE_MAX 0xFF
#define WORD_MAX 0xFFFF
#define DWORD_MAX 0xFFFFFFFF
#define QWORD_MAX 0xFFFFFFFFFFFFFFFF

#define SCPS_FPS 85
#define SCPS_MAIN_DELAYTIME 1 / SCPS_FPS

/* Figma size Definition */
#define WINDOW_WIDTH 375
#define WINDOW_HEIGHT 812

#pragma region UI Definition
/* -------------------------------------------------------------------------------------------------------------- */
/*

                                                  UI Definition

*/
/* -------------------------------------------------------------------------------------------------------------- */

//#define CSS_REGEX_RULE R"((\.[\w-]+)\s*\{((?:[^{}]|\{(?:[^{}]*|\{[^{}]*\})*\})*)\})"
#define CSS_REGEX_RULE R"((\.[\w-]+)\s*\{((?:[^{}]|\{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*\})*)\})"
#define CSS_MAP std::unordered_map<std::string, std::string>
#define RESOURCE_PREFIX ":/Resource/Assest/"

/* Definitions for all component Ids
    + Format:
        ID_<Scene_Name>_<Component_Type>_<Component_Name>
    + Ex:
        ID_SIGNUP_TEXTFIELD_ENTER_PHONE_NUMBER
        -> Present for textfield that is child of Scene SignUp and has Id "textfield-enter-your-phone-number"
*/

// StartUp Scene
#define ID_STARTUP_TIMER "STARTUP_SCENE_TIMER"

// SignUp Scene
#define ID_SIGNUP_TEXTFIELD_ENTER_PHONE_NUMBER "textField-enter-your-phone-number"
#define ID_SIGNUP_TEXTFIELD_ENTER_YOUR_PASSWORD "textField-enter-your-password"
#define ID_SIGNUP_TEXTFIELD_CONFIRM_YOUR_PASSWORD "textField-confirm-your-password"
#define ID_SIGNUP_TEXTFIELD_ENTER_FULL_NAME "textField-enter-full-name"
#define ID_SIGNUP_LABEL_MISSING_INFORMATION "label-missing-information"
#define ID_SIGNUP_LABEL_PASSWORD_NOT_MATCH "label-password-not-match"
#define ID_SIGNUP_LABEL_REGISTERED_PHONE_NUMBER "label-registered-phone-number"

// Verify Scene
#define ID_VERIFY_LABEL_NOTICE_ENTER_CODE "label-notice-enter-code"
#define ID_VERIFY_LABEL_COUNT_DOWN "label-count-down"
#define ID_VERIFY_LABEL_OTP_EXPIRED "label-otp-expired"
#define ID_VERIFY_LABEL_OTP_INVALID "label-otp-invalid"
#define ID_VERIFY_LABEL_RESEND "label-resend"
#define ID_VERIFY_LABEL_NOTICE_RESEND_CODE "label-notice-resend-code"
#define ID_VERIFY_LIST_OTP "list-otp"
#define ID_VERIFY_COUNT_DOWN_VALUE "60"
#define ID_VERIFY_COUNT_DOWN_THREAD "COUNT_DOWN_THREAD"
#define ID_VERIFY_COUNT_DOWN_TIMER "COUNT_DOWN_TIMER"
#define ID_VERIFY_PHONE_NUM_PLACEHODLER "PHONE_NUM_PLACEHOLDER"
#define ID_VERIFY_COUNT_DOWN_VAL_PLACEHODLER "COUNT_DOWN_VAL"
#define ID_VERIFY_BUTTON_RESEND "button-resend"
#define ID_VERIFY_BUTTON_EXIT "button-exit-otp"
#define ID_VERIFY_BUTTON_SUBMIT "button-submit-otp"

// Veryfy scene forgot pass
#define ID_VERIFY_FORGOT_PASS_COUNT_DOWN_VALUE "60"
#define ID_VERIFY_FORGOT_PASS_LABEL_RESEND "label-resend-forgot-password"
#define ID_VERIFY_FORGOT_PASS_LIST_OTP "list-otp"
#define ID_VERIFY_FORGOT_PASS_BUTTON_SUBMIT "button-submit-otp-forgot-password"
#define ID_VERIFY_FORGOT_PASS_COUNT_DOWN_THREAD "COUNT_DOWN_THREAD_2"
#define ID_VERIFY_FORGOT_PASS_LABEL_COUNT_DOWN "label-count-down"
#define ID_VERIFY_FORGOT_PASS_COUNT_DOWN_VAL_PLACEHODLER "COUNT_DOWN_VAL"
#define ID_VERIFY_FORGOT_PASS_LABEL_COUNT_DOWN "label-count-down"
#define ID_VERIFY_FORGOT_PASS_LABEL_OTP_INVALID "label-otp-invalid"
#define ID_VERIFY_FORGOT_PASS_COUNT_DOWN_TIMER "COUNT_DOWN_TIMER_2"

// Forgot pass word Scene
#define ID_FORGOT_PASSWORD_TEXTFIELD_ENTER_PHONE_NUMBER "textField-enter-your-phone-number"
#define ID_FORGOT_PASSWORD_LABEL_PHONE_NOT_MATCH "label-phone-number-not-match"
#define ID_FORGOT_PASSWORD_LABEL_MISSING_INFORMATION "label-missing-information"

// Reset passsword Scene
#define ID_RESET_PASSWORD_TEXTFIELD_ENTER_NEWPASSWORD "textField-enter-your-new-password"
#define ID_RESET_PASSWORD_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD "textField-confirm-your-new-password"
#define ID_RESET_PASSWORD_LABEL_NEW_PASSWORD_NOT_MATCH "label-password-new-not-match"
#define ID_RESET_PASSWORD_LABEL_PASSWORD_CHANGED_SUCCESSFULLY "label-password-changed-successfully"
#define ID_RESET_PASSWORD_BUTTON_BACK_TO_LOGIN "button-back-to-login"
#define ID_RESET_PASSWORD_BUTTON_SAVE "button-save"

//Personal Information
#define ID_PERSONAL_INFORMATION_TEXTFIELD_NAME_EDIT "textField-edit-name-information"
#define ID_PERSONAL_INFORMATION_TEXTFIELD_PHONE_EDIT "textField-edit-phone-number-information"

//Edit Name
#define ID_EDIT_NAME_TEXTFIELD_EDIT_NAME "textField-edit-name-edit-name"
#define ID_EDIT_NAME_LABEL_EDIT_NAME_SUCCESS "label-edit-name-success"

//Edit Phone
#define ID_EDIT_PHONE_TEXTFIELD_EDIT_PHONE "textField-edit-phone-number-edit-phone-number"
#define ID_EDIT_PHONE_LABEL_EDIT_PHONE_SUCCESS "label-edit-phone-success"
#define ID_EDIT_PHONE_LABEL_EDIT_PHONE_VALIDED "label-edit-phone-valid"

// Scene profile
#define ID_PROFILE_LABEL_NAME_PROFILE "label-name-profile"

// Common component
#define ID_ICON_SHOW_PASSWORD "show-password"
#define ID_ICON_HIDE_PASSWORD "hide-password"

// Scene Add New Car
#define ID_ADD_NEW_CAR_TEXTFIELD_LICENSE_PLATE "textField-license-plate"
#define ID_ADD_NEW_CAR_TEXTFIELD_BRAND "textField-brand"
#define ID_ADD_NEW_CAR_LABEL_LICENSE_ALREADY_REGISTERED "label-this-license-plate-has-been-registered"

/*------------------ Definitions for place holder string ------------------*/
// Sign In Scene
#define ID_SIGNIN_TEXTFIELD_ENTER_PHONE_NUMBER "textField-enter-your-phone-number"
#define ID_SIGNIN_TEXTFIELD_ENTER_YOUR_PASSWORD "textField-enter-your-password"
#define ID_SIGNIN_LABEL_INVALID_INFORMATION "label-noti-incorrect"
#define ID_SIGNIN_LABEL_FORGOT_PASSWORD "label-forgot-password"
#define ID_SIGNIN_LABEL_FORGOT_PASSWORD_MOVE "label-forgot-password-true"
#define ID_SIGNIN_ADMIN_PHONE_NUMBER "admin"
#define ID_SIGNIN_ADMIN_PASSWORD "admin"
#define ID_FULL_NAME_ADMIN_ACCOUNT "ADMIN"

// Scene edit pass
#define ID_EDIT_PASS_TEXTFIELD_ENTER_OLD_PASS "textField-enter-your-old-password"
#define ID_EDIT_PASS_TEXTFIELD_ENTER_YOUR_NEW_PASSWORD "textField-enter-your-new-password"
#define ID_EDIT_PASS_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD "textField-confirm-your-new-password"
#define ID_EDIT_PASS_LABEL_CHANGE_SUCCESS "label-edit-name-success"
#define ID_EDIT_PASS_LABEL_PASSWORD_NOT_MATCH "label-password-not-match"
#define ID_EDIT_PASS_LABEL_PASSWORD_OLD_WRONG "label-password-old-wrong"

// Scene My Car
#define ID_MY_CAR_ELEMENT_LICENSE_PLATE "label-car-license-plate"
#define ID_MY_CAR_ELEMENT_BRAND "label-car-brand"
#define ID_MY_CAR_ELEMENT_APPROVAL "label-car-approval"
#define ID_MY_CAR_LIST_MY_CAR "list-my-car"

// Scene my booking
#define ID_MY_BOOKNG_LABEL_LICENSE_PLATE "label-car-license-plate-booking"
#define ID_MY_BOOKNG_LABEL_PARKING_SPOTID "label-parking-spotID"
#define ID_MY_BOOKNG_LABEL_EXPIRED_TIME "label-expiry-time"
#define ID_MY_BOOKNG_LABEL_STATUS_PARKING "label-status-parking"
#define ID_MY_BOOKNG_LABEL_EXPIRED_STATUS "label-expiry-yes-no"
#define ID_MY_BOOKNG_LABEL_TIME_START "label-time-mounth"

// Scene my invoice
#define ID_INVOICE_LABEL_INVOICE_ID "label-invoiceID"
#define ID_INVOICE_LABEL_BOOKING_ID "label-bookingID"
#define ID_INVOICE_LABEL_AMOUNT "label-amount-invoice"
#define ID_INVOICE_LABEL_PAYMENT_STATUS "label-payment-status"

// Scene Booking
#define ID_BOOKING_AVAILABLE_PATH ":/Resource/Assest/Images/Button/button-rectangle-a3.png"
#define ID_BOOKING_BOOKING_PATH ":/Resource/Assest/Images/Button/button-rectangle-a2.png"
#define ID_BOOKING_USING_PATH ":/Resource/Assest/Images/Button/button-rectangle-a1.png"
#define ID_BOOKING_SPOT_A1 "button-rectangle-a1"
#define ID_BOOKING_SPOT_A2 "button-rectangle-a2"
#define ID_BOOKING_SPOT_A3 "button-rectangle-a3"
#define ID_BOOKING_ENTRY_MAP "frame-entry-map"
#define ID_BOOKING_TEXTFIELD_AMOUNT "textField-amount"

// Scene edit car
#define ID_EDIT_CAR_TEXTFIELD_BRAND "textField-brand"
#define ID_EDIT_CAR_LABEL_CHANGE_BRAND_SUCCESS "label-edit-name-success"

// Scene Confirm Booking
#define ID_CONFIRM_BOOKING_BOOKING_INFO "frame-booking-information"
#define ID_CONFIRM_BOOKING_PERIOD_OF_TIME "label-period-of-time"

// Scene Payment
#define ID_PAYMENT_LABEL_AMOUNT "label-amount"
#define ID_PAYMENT_LABEL_TRANSFER_CONTENT "label-transfer-content"

#define DEFAULT_STATE_STR "DEFAULT"
#define PRESSED_STATE_STR "PRESSED"
#define LOADING_STATE_STR "LOADING"
#define DISABLE_STATE_STR "DISABLE"
#define PHONE_NUMBER_STR "PHONE_NUM_PLACEHOLDER" // For OTP Scene

/*------------------ Definitions for colors ------------------*/
// TextField color
#define COLOR_TEXTFILED_DEFAULT "DCDCDC"
#define COLOR_TEXTFILED_FOCUS "6467DC"

// Common Color
#define COLOR_INVALID "E94242"

// Type of all widget in SPCS
enum class ecWidgetType
{
    None = 0,
    Scene,
    Frame,
    Button,
    Label,
    ListView,
    TextField,
    ListItem,
    ListOTP,
    ListCar,
    MAX
};

enum eSignUpInvalid
{
    TEXTFILED_SIGNUP_PHONE_NUMBER = 0,
    TEXTFILED_SIGNUP_PASSWORD,
    TEXTFILED_SIGNUP_CONFIRM_PASSWORD,
    TEXTFILED_SIGNUP_FULL_NAME,
    MAX
};

enum eForgotPassWordNumber
{
    TEXFIELD_PHONE_NUMBER_FORGOTPW = 0,
    FORGOTPW_MAX

};

enum eResetPassWord
{
    TEXTFIELD_ENTER_NEW_PASSWORD = 0,
    TEXTFIELD_CONFIRM_PASSWORD,
    RESETPW_MAX
};

enum eSignInInvalid
{
    TEXTFILED_SIGNIN_PHONE_NUMBER = 0,
    TEXTFILED_SIGNIN_PASSWORD,
    MAX_SIGNIN
};

enum eEditPhoneNumber
{
    TEXTFILED_EDIT_PHONE_NUMBER = 0,
    MAX_EDITPHONE
};

enum eChangedPassWord
{
    TEXTFIELD_ENTER_OLD_PASSWORD_EDIT = 0,
    TEXTFIELD_ENTER_NEW_PASSWORD_EDIT,
    TEXTFIELD_CONFIRM_PASSWORD_EDIT,
    CHANGEDPW_MAX
};

enum class ecSCPSScene
{
    None = -1,
    SCPSStartup,
    SCPSSignIn,
    SCPSSignUp,
    SCPSForgotPassWord,
    SCPSResetPassWord,
    SCPSHome,
    SCPSAddNewCar,
    SCPSMyCar,
    SCPSBooking,
    SCPSProfile,
    SCPSAccountOptions,
    SCPSPersonalInformation,
    SCPSEditName,
    SCPSEditPhoneNumber,
    SCPSEditPassWord,
    SCPSSupportAndHelp,
    SCPSVerify,
    SCPSSceneVerifyFogotPassWord,
    SCPSSCeneNotifications,
    SCPSSCeneMyBooking,
    SCPSSCeneInvoices,
    SCPSEditCar,
    SCPSConfirmBooking,
    SCPSPayment,
    MAX
};

enum ePaddingIndex
{
    Top = 0,
    Left,
    Bottom,
    Right
};

enum eState
{
    DEFAULT = 0,
    PRESSED,
    DISABLE
};

// Main format of widget
struct stFormat
{
    // These value must be read from figma
    double mTopPadding;
    double mLeftPadding;
    double mBottomPadding;
    double mRightPadding;
    double mFigmaWidth{0};
    double mFigmaHeigh{0};
    QString mStyle;
    std::string mBackgroundUrl;
    std::string mQSSUrl;

    // Attribute for QLabel only
    std::string mTextColor{""};
    Qt::AlignmentFlag mTextAlign{Qt::AlignLeft};
    std::string mFontType{""};
    std::string mFontFamily{""};
    double mFontSize{0};
    std::string mContent{""};
    double mLineHeight{0};
    bool mClickable{false};
    bool mWrapable{ true };

    // Atribute for TextField
    std::string mPlaceContent{""};
    std::string mZ_Oder{""};
    QLineEdit::EchoMode mTypeTextField{QLineEdit::Normal};
    bool mVisible{true};
    bool mReadOnly{false};
    int mMaxLength{0};
    std::string mValidator{""};

    // Attribute for List
    int mDelegateNum{0};
    double mSpacing{0};
    bool mScrollable{ false };

    // Atribute for Button
    std::string mContentButton{""};

    stFormat() : mTopPadding(0),
                 mLeftPadding(0),
                 mBottomPadding(0),
                 mRightPadding(0),
                 mStyle(QString()),
                 mBackgroundUrl(""),
                 mQSSUrl("")
    {
    }

    ~stFormat()
    {
    }
};

const std::unordered_map<ecSCPSScene, std::string> g_vSCPSSceneList =
    {
        {ecSCPSScene::SCPSStartup, "scene-startup"},
        {ecSCPSScene::SCPSSignIn, "scene-signin"},
        {ecSCPSScene::SCPSSignUp, "scene-signup"},
        {ecSCPSScene::SCPSForgotPassWord, "scene-forgot-password"},
        {ecSCPSScene::SCPSResetPassWord, "scene-reset-password"},
        {ecSCPSScene::SCPSHome, "scene-home"},
        {ecSCPSScene::SCPSAddNewCar, "scene-add-new-car"},
        {ecSCPSScene::SCPSMyCar, "scene-my-car"},
        {ecSCPSScene::SCPSBooking, "scene-booking"},
        {ecSCPSScene::SCPSProfile, "scene-profile"},
        {ecSCPSScene::SCPSAccountOptions, "scene-account-options"},
        {ecSCPSScene::SCPSPersonalInformation, "scene-personal-information"},
        {ecSCPSScene::SCPSEditName, "scene-edit-name"},
        {ecSCPSScene::SCPSEditPhoneNumber, "scene-edit-phone-number"},
        {ecSCPSScene::SCPSEditPassWord, "scene-edit-password"},
        {ecSCPSScene::SCPSSupportAndHelp, "scene-support-and-help"},
        {ecSCPSScene::SCPSVerify, "scene-verify"},
        {ecSCPSScene::SCPSSceneVerifyFogotPassWord, "scene-verify-resetpass"},
        {ecSCPSScene::SCPSSCeneNotifications, "scene-notification"},
        {ecSCPSScene::SCPSSCeneMyBooking, "scene-my-booking"},
        {ecSCPSScene::SCPSSCeneInvoices, "scene-my-invoce"},
        {ecSCPSScene::SCPSEditCar, "scene-edit-car"},
        {ecSCPSScene::SCPSConfirmBooking, "scene-confirm-booking"},
        {ecSCPSScene::SCPSPayment, "scene-payment"}
};

#pragma endregion

#pragma region Core Definition
/* -------------------------------------------------------------------------------------------------------------- */
/*

                                                  Core Definition

*/
/* -------------------------------------------------------------------------------------------------------------- */

// MethodId definition
enum class ecMethodId
{
    None = 0,
    // Common buttons
    Scene_Global_Next_Button_Pressed,
    Scene_SignIn_Button_Pressed,
    Scene_SignUp_Button_Pressed,
    Scene_Show_PassWord,
    Scene_Hide_PassWord,
    Scene_Global_Back_Button_Pressed,
    Scene_Button_Account_Profile,
    Scene_Button_Support_Help_Profile,
    Scene_Button_Log_Out_Profile,
    Scene_Button_Next_Forgot_PassWord,
    Scene_Button_Save_Reset_PassWord,
    Scene_Button_Back_To_Login,
    Scene_Verify_Button_Submit,
    Scene_Verify_Button_Resend,
    Scene_Verify_Button_Exit,
    Scene_Verify_Forgot_Pass_Button_Submit,
    Scene_MyCar_Button_New_Car_Pressed,
    Scene_Add_New_Car_Button_Button_Pressed,
    Scene_Remove_Car_Button_Button_Pressed,
    Scene_New_Booking_Button_Button_Pressed,
    Scene_My_Booking_Button_Check_In,
    Scene_My_Booking_Button_Check_Out,
    Scene_Booking_ParkingSpot_Press_A1,
    Scene_Booking_ParkingSpot_Press_A2,
    Scene_Booking_ParkingSpot_Press_A3,
    Scene_Edit_Car_Save_Edit_Car,
    Scene_Confirm_Booking_Continue,
    Scene_Payment_Pay,

    // Label
    Scene_Verify_Label_Resend_Pressed,
    Scene_SignUp_Label_SignIn,
    Scene_SignIn_Label_SignUp,
    Scene_Button_Navigation_Home,
    Scene_Button_Navigation_Profile,
    Scene_Button_Navigation_Notifications,
    Scene_Button_Personal_Information,
    Scene_Button_Edit_Name,
    Scene_Button_Edit_Phone,
    Scene_Button_Save_EditName,
    Scene_Button_Save_EditPhone,
    Scene_Verify_Forgot_Pass_Label_Resend_Pressed,
    Scene_MyCar_Label_Edit_Car,

    Scene_Forgot_PassWord,
    Scene_Forgot_PassWord_First,
    Scene_Arrow_Left_Button,
    Scene_Home_MyCar_Pressed,
    Scene_Home_MyBooking_Pressed,
    Scene_Home_Invoice_Pressed,
    Scene_Account_Button_PassWord,
    Scene_EditPass_Button_ChangePass,

    // Booking Service
    Booking_Add_New_Car,
    Booking_Remove_Car,
    Booking_New_Booking,
    My_Booking_Check_In,
    My_Booking_Check_Out,
    Booking_Load_List_Item,
    MyCar_Edit_Car,

    MAX

    // Clicked Widget method...
};

enum class ecReceiverId
{
    None = -1,
    Core,
    Service,
    Scene
};

enum class ecEventRun
{
    None = -1,
    AddBack,
    AddFront,
    RunNow,
    SingleShot
};

enum class ecServiceId
{
    None = -1,
    Scene,
    Search,
    Booking,

    MAX
};
#pragma endregion

#pragma region Thread Definition
/* -------------------------------------------------------------------------------------------------------------- */
/*

                                                  Thread Definition

*/
/* -------------------------------------------------------------------------------------------------------------- */

// Define all threadIds that will be run in program here!
#define THREAD_ID_OTA "Thread_OTA"

// Define all timerIds that will be run in program here!
#define TIMER_ID_OTA "Timer_OTA"

#pragma endregion

#pragma region DB Definition
/* -------------------------------------------------------------------------------------------------------------- */
/*

                                                  DB Definition

*/
/* -------------------------------------------------------------------------------------------------------------- */

// DB Driver
#define DB_DRIVER_TYPE "QODBC"
#define DB_DRIVER_NAME "ODBC Driver 17 for SQL Server"
// DB SQL Server
#define DB_SERVER "157.66.219.15"
// DB Port
#define DB_PORT_DEFAULT "3306"
#define DB_PORT_PRIMARY "1433"
#define DB_PORT_SECONDARY "39715"
// DB Name
#define DB_NAME "SmartCarParkingDB"
// DB UserID & PW
#define DB_USERID "admin"
#define DB_PASSWORD "123"

// Database Table names
#define DB_TABLE_ACCOUNT "Account"
#define DB_TABLE_VEHICLES "Vehicles"
#define DB_TABLE_PARKING_SPOTS "ParkingSpots"
#define DB_TABLE_PARKING_RECORDS "ParkingRecords"
#define DB_TABLE_BOOKING_RECORDS "BookingRecords"

// Database Table ID
enum class ecTableID
{
	None = 0,

	DB_ACCOUNT,			// ID for Table Account
	DB_REQUEST_OTP,		// ID for Table RequestOTP
	DB_VEHICLES,		// ID for Table Vehicle
	DB_PARKING_SPOTS,		// ID for Table Parking Spot
	DB_PARKING_RECORDS,		// ID for Table Parking Records
	DB_BOOKING_RECORDS,		// ID for Table Booking Records
    DB_BARRIERS,
    DB_INVOICES,
    DB_OTP,

	MAX
};

enum class eCreateQueryType
{
    None = 0,
    QuerySeach, // ex : SECLECT *FROM TABLE* WHERE
    QueryInsert, // ex : INSERT IN TO TABEL
    QueryDelete,
    QueryUpdate,
    QueryUpdateName,
    QueryUpdatePassWord,

    MAX
};

const std::unordered_map<std::string, ecTableID> g_DBTableMap =
{
    {"Account", ecTableID::DB_ACCOUNT},
    {"Vehicles", ecTableID::DB_VEHICLES},
    {"ParkingSpots", ecTableID::DB_PARKING_SPOTS},
    {"ParkingRecords", ecTableID::DB_PARKING_RECORDS},
    {"BookingRecords", ecTableID::DB_BOOKING_RECORDS},
    {"RequestOTP", ecTableID::DB_REQUEST_OTP},
    {"Barriers", ecTableID::DB_BARRIERS},
    {"OTP", ecTableID::DB_OTP},
    {"Invoices", ecTableID::DB_INVOICES}
};
// Define all field type -> Bit index
enum class ecFieldId
{
    NONE,

    // Account Table
    TABLE_ACCOUNT_ACCOUNT_ID = BIT(1),
    TABLE_ACCOUNT_PASSWORD = BIT(2),
    TABLE_ACCOUNT_FULL_NAME = BIT(3),
    TABLE_ACCOUNT_ROLE = BIT(4),
    TABLE_ACCOUNT_REGISTRATION_DATE = BIT(5),
    TABLE_ACCOUNT_APPROVED_STATUS = BIT(6),
    // Table Vehicles
    TABLE_VEHICLE_LICENSE_PLATE = BIT(7),
    TABLE_VEHICLE_ACCOUNT_ID = BIT(8),
    TABLE_VEHICLE_BRAND = BIT(9),
    TABLE_VEHICLE_COLOR = BIT(10),
    TABLE_VEHICLE_EXPIRY_TIME = BIT(11),
    TABLE_VEHICLE_APPROVED_STATUS = BIT(12),
    // Table Barriers
    TABLE_BARRIERS_PARKING_SPOT_ID = BIT(13),
    TABLE_BARRIERS_STATUS = BIT(14),
    // Table ParkingSpot
    TABLE_PARKING_SPOT_PARKING_SPOT_ID = BIT(15),
    TABLE_PARKING_SPOT_LICENSE_PLATE = BIT(16),
    TABLE_PARKING_SPOT_STATUS = BIT(17),
    // Table BookingRecords
    TABLE_BOOKING_RECORD_BOOKING_ID = BIT(20),
    TABLE_BOOKING_RECORD_PARKING_SPOT_ID = BIT(21),
    TABLE_BOOKING_RECORD_LICENSE_PLATE = BIT(22),
    TABLE_BOOKING_RECORD_START_TIME = BIT(23),
    TABLE_BOOKING_RECORD_BOOKING_PERIOD = BIT(24),
    TABLE_BOOKING_RECORD_PRICE = BIT(25),
    // Table Request OTP
    TABLE_REQUEST_OTP_PHONE_NUMBER = BIT(26),
    TABLE_REQUEST_OTP_STATUS = BIT(27),
    //Table OTP
    TABLE_OTP_ACCOUNT_ID = BIT(28),
    TABLE_OTP_OTP_CODE = BIT(29),
    MAX
};

enum class ecFieldIdInvoice
{
    TABLE_INVOICE_INVOICE_ID = BIT(0),
    TABLE_INVOICE_BOOKING_ID = BIT(1),
    TABLE_INVOICE_BOOKING_PERIOD = BIT(2),
    TABLE_INVOICE_PRICE = BIT(3),
    TABLE_INVOICE_AMOUNT = BIT(4),
    TABLE_INVOICE_QR_CODE_URL = BIT(5),
    TABLE_INVOICE_VNPAY_TRANSACTION_ID= BIT(6),
    TABLE_INVOICE_PAYMENT_STATUS = BIT(7),
    MAX
};

// DataBase Thread to keep alive
#define DB_HEARBEAT_TIMER_ID "DataBase HeartBeat"

#pragma endregion


#pragma region Common Definition
/* -------------------------------------------------------------------------------------------------------------- */
/*

                                                  Common Definition

*/
/* -------------------------------------------------------------------------------------------------------------- */

#define LOG_INFO(content) qDebug() << "[INFO] " << content
#define LOG_WARNING(content) qDebug() << "[WARNING] " << content
#define LOG_DEBUG(content) qDebug() << "[DEBUG] " << content
#define LOG_ERROR(content) qDebug() << "[ERROR] " << content
#define LOG_FATAL(content) qDebug() << "[FATAL] " << content

enum SCPS_Err
{
    Err_OK = 0,                     // Everything is OK
    Err_DB_INFO_NOT_EXIST,          // Request Info query is not exist in DB      
    Err_DB_INFO_NOT_SUPPORTED,      // Request Info is not supported to query
    Err_DB_INFO_INVALID,            // Request Info is invalid

    Err_Max
};

enum class ecRole
{
    Admin,
    User
};

#define DB_TIME_FORMAT "yyyy-MM-dd HH:mm:ss.zzz"
#define DB_TIME_BOOKING_RECORD "dd/MM/yyyy"

// List OTP
const std::vector<std::string> otpList = {
    "1234", "5678", "9101", "1123", "1415",
    "1617", "1819", "2021", "2223", "2425"
};

namespace CommonFunc
{
    std::vector<std::string> splitString(const std::string &_originStr, const char &_delimiter);
    void replaceSubString(std::string &_originString, const std::string &_oldString, const std::string &_newString);
    std::string generateOTP(const int &);
}

extern std::string convertReceiverIdToString(const ecReceiverId &_receiverId);

#pragma endregion
