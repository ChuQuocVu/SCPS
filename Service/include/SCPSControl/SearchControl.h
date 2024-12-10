#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>

using CallBack = std::function<void(QList<std::string>)>;
class SearchControl
{
public:
	SearchControl() = default;
	~SearchControl() = default;

	virtual bool onInitialize();
	virtual void onFinalize();

	SCPS_Err searchAccountByPhone(const std::string&);

	void onUpdateQueryResult(QList<std::string>);
};