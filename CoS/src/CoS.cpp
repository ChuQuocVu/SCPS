#include <CoS.h>
#include <Factory/Creator.h>

namespace CoS
{
	namespace DB
	{
		SCPS_Err requestQuery(const ecTableID& _tableId, const int& _filterIndex, const std::string& _filterVal,const eCreateQueryType& _queryType, CallBack _callBack)
		{
			SCPS_Err err = g_pDBManager->requestQuery(_tableId, _filterIndex, _filterVal, _queryType, _callBack);
			return err;
		}

		SCPS_Err requestQuery(const ecTableID& _tableId, const int& _filterIndex, const QList<std::string>& _filterVal,const eCreateQueryType& _queryType, CallBack_Mulitple _callBack)
		{
			SCPS_Err err = g_pDBManager->requestQuery(_tableId, _filterIndex, _filterVal, _queryType, _callBack);
			return err;
		}

		SCPS_Err requestQuery(const ecTableID& _tableId, const stSignUpInfo& _signUpInfor)
		{
			SCPS_Err err = g_pDBManager->requestQuery(_tableId, _signUpInfor);
			return err;
		}

		SCPS_Err requestQuery(const ecTableID& _tableId, QList<std::string> _insertInfo)
		{
			SCPS_Err err = g_pDBManager->requestQuery(_tableId, _insertInfo);
			return err;
		}
	}
}