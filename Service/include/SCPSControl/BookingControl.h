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

	// CallBacks
	virtual void onUpdateVehicleInfo(std::vector<QList<std::string>>);
};