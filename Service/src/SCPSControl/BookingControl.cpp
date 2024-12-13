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
    filterVals.emplace_back(accountInfo.mPhoneNumber);
    // Reqest to check if this car exist in DB before
    err = CoS::DB::requestQuery(ecTableID::DB_VEHICLES, filterIndex, filterVals, eCreateQueryType::QuerySeach, nullptr);
    if (err == Err_DB_INFO_NOT_EXIST)
    {
        // If Car
    }
    else
    {
        LOG_ERROR("This vehicle already exist in DB!");
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Scene, new NotifyEvent(ecSCPSScene::SCPSAddNewCar, ecNotifyType::Notify_Invalid_Information, NotifySubType_Data_Exist), ecEventRun::RunNow);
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