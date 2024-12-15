#include <Controller/SCPSMethod.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>
#include <SCPS.h>
#include <SCPSCommonType.h>
#include <SCPSBookingType.h>
#include <Component/SCPSTextField.h>
#include <Component/SCPSLabel.h>
#include <Controller/SCPSSceneManager.h>
#include <Event/SCPSEventHandler.h>
#include <Event/TransitionEvent.h>

// DB
#include <CoS.h>

bool SCPSMethod::booking_method(const ecMethodId& _methodId, WidgetBase* _object, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2)
{
    // All methodIds related to Scene will be implemented here!
    std::string methodMsg = "-- booking_method -- Trigger MethodId: " + SCPSEnumDeclare::getInstance()->convertToMethodString(_methodId);

    bool bRtn = true;
    switch (_methodId)
    {
    case ecMethodId::Booking_Add_New_Car:
    {
        SCPS::Booking::action((int)ecBookingActionID::Booking_Add_New_Car);
        break;
    }
    case ecMethodId::Booking_Remove_Car:
    {
        SCPS::Booking::action((int)ecBookingActionID::Booking_Remove_Car);
        break;
    }
    case ecMethodId::My_Booking_Check_In:
    {
        stParkingSpotId parkingSpotId = stParkingSpotId();

        WidgetBase* pFrameCar = _object->getParent();

        if (pFrameCar)
        {

            WidgetBase* pLabelspotId = pFrameCar->getChild(ID_MY_BOOKNG_LABEL_PARKING_SPOTID);
            if (pLabelspotId)
            {
                std::string textlael = dynamic_cast<SCPSLabel*> (pLabelspotId)->text().toStdString();
                std::vector <std::string> idSpot = CommonFunc::splitString(textlael, '-');
                parkingSpotId.mParkingSpotId = idSpot.at(1);
            }
            else
            {
                LOG_ERROR("Get label failded");
                bRtn = false;
            }

        }
        else
        {
            LOG_ERROR("Pointer Scene Null");
            bRtn = false;
        }
        if (bRtn)
        {
            SharedData::getInstance()->setParkingSpotId(parkingSpotId);
            SCPS::Booking::action((int)ecBookingActionID::My_Booking_Check_In);
        }
        break;
    }
    case ecMethodId::My_Booking_Check_Out:
    {
        stParkingSpotId parkingSpotId = stParkingSpotId();

        WidgetBase* pFrameCar = _object->getParent();

        if (pFrameCar)
        {

            WidgetBase* pLabelspotId = pFrameCar->getChild(ID_MY_BOOKNG_LABEL_PARKING_SPOTID);
            if (pLabelspotId)
            {
                std::string textlael = dynamic_cast<SCPSLabel*> (pLabelspotId)->text().toStdString();
                std::vector <std::string> idSpot = CommonFunc::splitString(textlael, '-');
                parkingSpotId.mParkingSpotId = idSpot.at(1);
            }
            else
            {
                LOG_ERROR("Get label failded");
                bRtn = false;
            }

        }
        else
        {
            LOG_ERROR("Pointer Scene Null");
            bRtn = false;
        }
        if (bRtn)
        {
            SharedData::getInstance()->setParkingSpotId(parkingSpotId);
            SCPS::Booking::action((int)ecBookingActionID::My_Booking_Check_Out);
        }
        break;
    }
    case ecMethodId::Booking_Load_List_Item:
    {
        SCPS::Booking::action((int)ecBookingActionID::Booking_Load_List_Item);
        break;
    }
    case ecMethodId::MyCar_Edit_Car:
    {

        break;
    }
    default:
        break;
    }

    return bRtn;
}
