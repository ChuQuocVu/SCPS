#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>

using CallBack = std::function<void(QList<std::string>)>;
namespace CoS
{
	namespace DB
	{
		SCPS_Err requestQuery(const ecTableID& _tableId, const int& _filterIndex, std::string& _filterVal, CallBack _callBack);
	}
}