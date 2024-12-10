#include <CoS.h>
#include <DataBase/SCPSDBManager.h>
#include <Factory/Creator.h>

namespace Cos
{
	namespace DB
	{
		SCPS_Err requestQuery(const ecTableID& _tableId, const int& _filterIndex, const std::string& _filterVal, CallBack _callBack)
		{
			SCPS_Err err = g_pDBManager->requestQuery(_tableId, _filterIndex, _filterVal, _callBack);
			return err;
		}
	}
}