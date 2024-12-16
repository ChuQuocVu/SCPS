#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>

using CallBack = std::function<void(QList<std::string>)>;
//using CallBack_Mulitple = std::function<void(QList<std::string>)>;;
class SearchControl
{
public:
	SearchControl() = default;
	~SearchControl() = default;

	virtual bool onInitialize();
	virtual void onFinalize();

	SCPS_Err searchAccountByPhone(const std::string&);
	SCPS_Err updateNewAccount(const stSignUpInfo&);
	SCPS_Err UpdateNameToAccount(const std::string&);
	SCPS_Err UpdatePassWordtoAccount(const std::string&);
	SCPS_Err SearchOTPbyPhone(const std::string&);

	void onUpdateQueryResult(QList<std::string>);
	void onUpdateOTPResult(std::vector<QList<std::string>>);
};