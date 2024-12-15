#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>

class BookingControl
{
public:
	BookingControl() = default;
	~BookingControl() = default;

	virtual bool onInitialize();
	virtual void onFinalize();

	virtual void addNewCar();
	virtual void removeCar();
	virtual void CheckInSpotId();
	virtual void CheckOutSpotId();
	virtual void loadListItem();
	virtual void onUpdateVehicleList();
	virtual void updateBookingRecordList();
	virtual void updateInvoiceList();

	// CallBacks
	virtual void onUpdateVehicleInfo(std::vector<QList<std::string>>);
	virtual void onUpdateBookingRecordInfo(std::vector<QList<std::string>>);
	virtual void onUpdateInvoiceInfo(std::vector<QList<std::string>>);
};