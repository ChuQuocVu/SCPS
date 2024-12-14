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
        queryInput.emplace_back(carInfo_UserInput.mIsApproved == "Approved" ? "1": "0");
        // If Car is not exist --> Add new Car to DB
        err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, DWORD_MAX, queryInput, eCreateQueryType::QueryInsert, nullptr);

        if (err == Err_OK)
        {
            // Notify update List Car 
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Add_New), ecEventRun::RunNow);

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
    err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, (int)ecFieldId::TABLE_VEHICLE_LICENSE_PLATE, queryInput, eCreateQueryType::QueryDelete, nullptr);
    if (err == Err_OK)
    {
        // Notify update List Car 
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSMyCar, ecNotifyType::Notify_Update_List, eNotifySubType::NotifySubType_List_Remove), ecEventRun::RunNow);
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