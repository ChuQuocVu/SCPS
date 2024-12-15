#include <BookingService.h>
#include <Event/SCPSEventHandler.h>
#include <Event/MethodEvent.h>
#include <Event/NotifyEvent.h>
#include <Factory/Creator.h>
#include <Controller/SCPSMethod.h>
#include <SCPSBookingType.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSShareData.h>
#include <SCPSControl/BookingControl.h>

BookingService::BookingService() : ServiceBase()
{
    m_pBookingControl = nullptr;
    m_serviceId = ecServiceId::Booking;
}

bool BookingService::onInitialize()
{
    // Init Control
    if (!m_pBookingControl)
    {
        m_pBookingControl = new BookingControl();
        if (!m_pBookingControl)
        {
            LOG_INFO("Failed to create BookingControl!");
            return false;
        }
    }

    if (!m_pBookingControl->onInitialize())
    {
        LOG_INFO("Failed to init SceneControl!");
        return false;
    }

    return true;
}

void BookingService::onFinalize()
{
    if (!SCPSEventHandler::getInstance()->removeReceiver(this))
    {
        LOG_ERROR("Failed to unregister Screen from receiver list!");
    }

    if (m_pBookingControl)
    {
        SCPS_FREE_MEMORY(m_pBookingControl);
    }
}

void BookingService::onUpdate()
{
    // Nothing to do at this moment
}

bool BookingService::action(const int& _actionID, const int& _arg1)
{
    bool bRtn = true;

    ecBookingActionID actionID = static_cast<ecBookingActionID>(_actionID);
    switch (actionID)
    {
    case ecBookingActionID::Booking_Add_New_Car:
    {
        m_pBookingControl->addNewCar();
        break;
    }
    case ecBookingActionID::Booking_Remove_Car:
    {
        m_pBookingControl->removeCar();
        break;
    }
    case ecBookingActionID::My_Booking_Check_In:
    {
        m_pBookingControl->CheckInSpotId();
        break;
    }
    case ecBookingActionID::My_Booking_Check_Out:
    {
        m_pBookingControl->CheckOutSpotId();
        break;
    }
    case ecBookingActionID::Booking_Load_List_Item:
    {
        m_pBookingControl->loadListItem();
        break;
    }
    case ecBookingActionID::Mycar_Load_Vehicle_Update:
    {
        m_pBookingControl->onUpdateVehicleList();
        break;
    }
    case ecBookingActionID::Refresh_Booking_Record_List:
    {
        m_pBookingControl->updateBookingRecordList();
        break;
    }
    case ecBookingActionID::Refresh_Invoice_List:
    {
        m_pBookingControl->updateInvoiceList();
        break;
    }
    default:
        break;
    }

    return bRtn;
}

void BookingService::dispatchEvent(EventBase* _event)
{

}
