#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>
#include <DataBase/SCPSDBManager.h>

namespace CoS
{
	namespace DB
	{
		SCPS_Err requestQuery(const ecTableID& _tableId, const int& _filterIndex, const std::string& _filterVal,const eCreateQueryType& _queryType, CallBack _callBack);
		SCPS_Err requestQuery(const ecTableID& _tableId, const int& _filterIndex, const QList<std::string>& _filterVal,const eCreateQueryType& _queryType, CallBack_Mulitple _callBack);
		SCPS_Err requestQuery(const ecTableID& _tableId, const stSignUpInfo& _signUpInfor);
		SCPS_Err requestQuery(const ecTableID& _tableId, QList<std::string>);
	}
}