#include <SCPSControl/BookingControl.h>
#include <Common/SCPSShareData.h>
#include <Event/SCPSEventHandler.h>
#include <Event/NotifyEvent.h>
#include <Event/TransitionEvent.h>

#include <CoS.h>

bool BookingControl::onInitialize()
{
	return true;
}

void BookingControl::onFinalize()
{

}

void BookingControl::addNewCar()
{
    SCPS_Err err = Err_OK;
    stCarInfo carInfo_UserInput = SharedData::getInstance()->getCarInformation();
    stSignInInfo accountInfo = SharedData::getInstance()->getSignInInfomation();
    int filterIndex = (int)ecFieldId::TABLE_VEHICLE_LICENSE_PLATE | (int)ecFieldId::TABLE_VEHICLE_ACCOUNT_ID;
    QList<std::string> filterVals;
    filterVals.emplace_back(carInfo_UserInput.mLicensePlate);
    filterVals.emplace_back(accountInfo.mPhoneNumber);
    // Reqest to check if this car exist in DB before -> No need to callBack
    err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, filterIndex, filterVals, eCreateQueryType::QuerySeach, nullptr);
    if (err == Err_DB_INFO_NOT_EXIST)
    {
        QList<std::string> queryInput;
        queryInput.emplace_back(carInfo_UserInput.mLicensePlate);
        queryInput.emplace_back(accountInfo.mPhoneNumber);
        queryInput.emplace_back(carInfo_UserInput.mBrand);
        queryInput.emplace_back(carInfo_UserInput.mColor);
        queryInput.emplace_back("");
        queryInput.emplace_back(carInfo_UserInput.mIsApproved == "Approved" ? "1": "0");
        // If Car is not exist --> Add new Car to DB
        err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);

        if (err == Err_OK)
        {
            // Notify update List Car 
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
            //this->onUpdateVehicleList();

            // Move Back to Scene My Car
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSMyCar, ecTransitionType::Transition_Back), ecEventRun::RunNow);
        }
        else
        {
            LOG_ERROR("Failed to insert DB!");
        }
    }
    else
    {
        LOG_ERROR("This vehicle already exist in DB!");
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSAddNewCar, ecNotifyType::Notify_Invalid_Information), ecEventRun::RunNow);
    }
}

void BookingControl::removeCar()
{
    SCPS_Err err = Err_OK;
    // Remove Car in DB
    stCarRemoveInfo removeInfo = SharedData::getInstance()->getVehicleRemoveInfo();
    QList<std::string> queryInput;
    queryInput.emplace_back(removeInfo.mLicensePlate);
    err = CoS::DB::requestQuery(ecTableID::DB_BOOKING_RECORDS, (int)ecFieldId::TABLE_BOOKING_RECORD_LICENSE_PLATE, queryInput, eCreateQueryType::QueryDelete, nullptr);
    err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, (int)ecFieldId::TABLE_VEHICLE_LICENSE_PLATE, queryInput, eCreateQueryType::QueryDelete, nullptr);
    if (err == Err_OK)
    {
        // Notify update List Car 
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Remove), ecEventRun::RunNow);
        //this->onUpdateVehicleList();

    }
    else
    {
        LOG_ERROR("Failed to insert DB!");
    }

}

void BookingControl::onUpdateVehicleInfo(std::vector<QList<std::string>> _vehicles)
{
    std::vector<stCarInfo> listCarInfo;
    for (auto vehicle : _vehicles)
    {
        stCarInfo carInfo;
        carInfo.mLicensePlate = vehicle.at(0);
        carInfo.mBrand = vehicle.at(2);
        carInfo.mColor = vehicle.at(3);
        carInfo.mIsApproved = vehicle.at(5);
        listCarInfo.emplace_back(carInfo);
    }

    SharedData::getInstance()->setDBCarInformation(listCarInfo);
}

void BookingControl::CheckInSpotId()
{
    SCPS_Err err = Err_OK;
    // Remove Car in DB
    stParkingSpotId parkingSpotId = SharedData::getInstance()->getParkingSpotId();
    QList<std::string> queryInput;
    queryInput.emplace_back(parkingSpotId.mParkingSpotId);
    queryInput.emplace_back("1");
    err = CoS::DB::requestQuery(ecTableID::DB_BARRIERS, (int)ecFieldId::TABLE_BARRIERS_PARKING_SPOT_ID, queryInput, eCreateQueryType::QueryUpdate, nullptr);
}

void BookingControl::CheckOutSpotId()
{
    SCPS_Err err = Err_OK;
    stParkingSpotId parkingSpotId = SharedData::getInstance()->getParkingSpotId();
    QList<std::string> queryInput;
    queryInput.emplace_back(parkingSpotId.mParkingSpotId);
    queryInput.emplace_back("0");
    err = CoS::DB::requestQuery(ecTableID::DB_BARRIERS, (int)ecFieldId::TABLE_BARRIERS_PARKING_SPOT_ID, queryInput, eCreateQueryType::QueryUpdate, nullptr);
}

void BookingControl::loadListItem()
{
    SCPS_Err err = Err_OK;
    // Load all list items: ListCar, List Booking, List Invoice
    // List Car
    QList<std::string> queryInput;
    queryInput.emplace_back(SharedData::getInstance()->getQueryAccountInfo().mAccountId);
    CallBack_Mulitple pCallBack = std::bind(&BookingControl::onUpdateVehicleInfo, this, std::placeholders::_1);
    err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, (int)ecFieldId::TABLE_VEHICLE_ACCOUNT_ID, queryInput, eCreateQueryType::QuerySeach, pCallBack);
    if (err == Err_OK)
    {
        // Request Clear List before add new
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Clear), ecEventRun::RunNow);
        std::vector<stCarInfo> carInfoList = SharedData::getInstance()->getDBCarInformation();
        // Create List Car base on item get from DB
        for (auto carInfo : carInfoList)
        {
            SharedData::getInstance()->setCarInformation(carInfo);
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
        }
    }

    // List Booking
    std::vector<stCarInfo> carInfoList = SharedData::getInstance()->getDBCarInformation();
    // Clear SharedData BookingRecordList before add new
    SharedData::getInstance()->setBookingRecordInfoList(QList<stBookingRecord>());
    for (auto carInfo : carInfoList)
    {
        QList<std::string> queryInput;
        queryInput.emplace_back(carInfo.mLicensePlate);
        CallBack_Mulitple pCallBack = std::bind(&BookingControl::onUpdateBookingRecordInfo, this, std::placeholders::_1);
        err = CoS::DB::requestQuery(ecTableID::DB_BOOKING_RECORDS, (int)ecFieldId::TABLE_BOOKING_RECORD_LICENSE_PLATE, queryInput, eCreateQueryType::QuerySeach, pCallBack);
    }

    // Request Clear List before add new
    SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneMyBooking, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Clear), ecEventRun::RunNow);
    QList<stBookingRecord> bookingRecords = SharedData::getInstance()->getBookingRecordInfoList();
    // Create List Car base on item get from DB
    for (auto record : bookingRecords)
    {
        SharedData::getInstance()->setBookingRecordInfomation(record);
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneMyBooking, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
    }

    // List Invoice
    QList<stBookingRecord> bookingRecordList = SharedData::getInstance()->getBookingRecordInfoList();
    // Clear SharedData Invoice List before update new
    SharedData::getInstance()->setInvoiceInfoList(QList<stInvoice>());
    for (auto bookigRecord : bookingRecordList)
    {
        QList<std::string> queryInput;
        queryInput.emplace_back(bookigRecord.mBookingID);
        CallBack_Mulitple pCallBack = std::bind(&BookingControl::onUpdateInvoiceInfo, this, std::placeholders::_1);
        err = CoS::DB::requestQuery(ecTableID::DB_INVOICES, (int)ecFieldIdInvoice::TABLE_INVOICE_BOOKING_ID, queryInput, eCreateQueryType::QuerySeach, pCallBack);
    }

    // Request Clear List before add new
    SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneInvoices, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Clear), ecEventRun::RunNow);
    QList<stInvoice> invoiceInfoList = SharedData::getInstance()->getInvoiceInfoList();
    // Create List Car base on item get from DB
    for (auto invoice : invoiceInfoList)
    {
        SharedData::getInstance()->setInvoiceInformation(invoice);
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneInvoices, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
    }
}

void BookingControl::onUpdateBookingRecordInfo(std::vector<QList<std::string>> _bookingRecordInfo)
{
    QList<stBookingRecord> bookingRecordList = SharedData::getInstance()->getBookingRecordInfoList();
    for (auto record : _bookingRecordInfo)
    {
        stBookingRecord bookingRecord;
        bookingRecord.mBookingID = record.at(0);
        bookingRecord.mParkingSpotID = record.at(1);
        bookingRecord.mLicensePlate = record.at(2);
        std::vector<std::string> temp = CommonFunc::splitString(record.at(3), 'T');
        std::string startTime = temp.at(0) + " " + temp.at(1);
        bookingRecord.mStartTime = startTime;
        bookingRecord.mPeriod = record.at(4);
        bookingRecord.mPrice = record.at(5);
        bookingRecordList.emplace_back(bookingRecord);
    }

    SharedData::getInstance()->setBookingRecordInfoList(bookingRecordList);
}

void BookingControl::onUpdateInvoiceInfo(std::vector<QList<std::string>> _invoiceInfo)
{
    QList<stInvoice> invoiceInfoList = SharedData::getInstance()->getInvoiceInfoList();
    for (auto invoice : _invoiceInfo)
    {
        stInvoice invoiceInfo;
        invoiceInfo.mInvoiceID = invoice.at(0);
        invoiceInfo.mBookingID = invoice.at(1);
        invoiceInfo.mPeriod = invoice.at(2);
        invoiceInfo.mPrice = invoice.at(3);
        invoiceInfo.mAmount = invoice.at(4);
        invoiceInfo.mQRCodeURL = invoice.at(5);
        invoiceInfo.mVNPayTransactionID = invoice.at(6);
        invoiceInfo.mPaymentStatus = invoice.at(7);
        invoiceInfoList.emplace_back(invoiceInfo);
    }

    SharedData::getInstance()->setInvoiceInfoList(invoiceInfoList);
}

void BookingControl::onUpdateVehicleList()
{
    SCPS_Err err = Err_OK;
    // Load all list items: ListCar, List Booking, List Invoice
    // List Car
    QList<std::string> queryInput;
    queryInput.emplace_back(SharedData::getInstance()->getQueryAccountInfo().mAccountId);
    CallBack_Mulitple pCallBack = std::bind(&BookingControl::onUpdateVehicleInfo, this, std::placeholders::_1);
    err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, (int)ecFieldId::TABLE_VEHICLE_ACCOUNT_ID, queryInput, eCreateQueryType::QuerySeach, pCallBack);
    if (err == Err_OK)
    {
        // Request Clear List before add new
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Clear), ecEventRun::RunNow);
        std::vector<stCarInfo> carInfoList = SharedData::getInstance()->getDBCarInformation();
        // Create List Car base on item get from DB
        for (auto carInfo : carInfoList)
        {
            SharedData::getInstance()->setCarInformation(carInfo);
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
        }
    }
}

void BookingControl::updateBookingRecordList()
{
    // List Booking
    SCPS_Err err = Err_OK;
    std::vector<stCarInfo> carInfoList = SharedData::getInstance()->getDBCarInformation();
    // Clear SharedData BookingRecordList before add new
    SharedData::getInstance()->setBookingRecordInfoList(QList<stBookingRecord>());
    for (auto carInfo : carInfoList)
    {
        QList<std::string> queryInput;
        queryInput.emplace_back(carInfo.mLicensePlate);
        CallBack_Mulitple pCallBack = std::bind(&BookingControl::onUpdateBookingRecordInfo, this, std::placeholders::_1);
        err = CoS::DB::requestQuery(ecTableID::DB_BOOKING_RECORDS, (int)ecFieldId::TABLE_BOOKING_RECORD_LICENSE_PLATE, queryInput, eCreateQueryType::QuerySeach, pCallBack);
    }

    // Request Clear List before add new
    SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneMyBooking, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Clear), ecEventRun::RunNow);
    QList<stBookingRecord> bookingRecords = SharedData::getInstance()->getBookingRecordInfoList();
    // Create List Car base on item get from DB
    for (auto record : bookingRecords)
    {
        SharedData::getInstance()->setBookingRecordInfomation(record);
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneMyBooking, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
    }
}

void BookingControl::updateInvoiceList()
{
    // List Invoice
    SCPS_Err err = Err_OK;
    QList<stBookingRecord> bookingRecordList = SharedData::getInstance()->getBookingRecordInfoList();
    // Clear SharedData Invoice List before update new
    SharedData::getInstance()->setInvoiceInfoList(QList<stInvoice>());
    for (auto bookigRecord : bookingRecordList)
    {
        QList<std::string> queryInput;
        queryInput.emplace_back(bookigRecord.mBookingID);
        CallBack_Mulitple pCallBack = std::bind(&BookingControl::onUpdateInvoiceInfo, this, std::placeholders::_1);
        err = CoS::DB::requestQuery(ecTableID::DB_INVOICES, (int)ecFieldIdInvoice::TABLE_INVOICE_BOOKING_ID, queryInput, eCreateQueryType::QuerySeach, pCallBack);
    }

    // Request Clear List before add new
    SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneInvoices, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Clear), ecEventRun::RunNow);
    QList<stInvoice> invoiceInfoList = SharedData::getInstance()->getInvoiceInfoList();
    // Create List invoice base on item get from DB
    for (auto invoice : invoiceInfoList)
    {
        SharedData::getInstance()->setInvoiceInformation(invoice);
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSSCeneInvoices, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);
    }
}