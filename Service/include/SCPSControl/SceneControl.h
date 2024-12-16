#pragma once
#include <pch.h>

class SceneControl
{
public:
	SceneControl() = default;
	virtual ~SceneControl() = default;

	virtual bool onInitialize();
	virtual void onFinalize();
	void testlog();
	bool signUp();
	bool NextButtonPressed();
	bool SaveButtonPressed();

	// OTP
	bool resendOTP(const int&);
	void submitOTP();
	void submitOTPForgotPass();
	void exitOTP();
	bool PressedHomeNavigation();
	bool PressedProfileNavigation();
	bool EditPersonalInformation();
	bool signIn();
	bool SaveEditNewName();
	bool SaveEditNewPhone();
	bool ChangedPassWordPress();
	bool PressedNotificationsNavigation();

	// Parking Spot
	void requestNewBooking();
	void onUpdateParkingSpotInfo(std::vector<QList<std::string>>);
};
