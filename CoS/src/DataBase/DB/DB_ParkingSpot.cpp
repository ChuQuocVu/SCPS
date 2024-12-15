#include <DataBase/DB/DB_ParkingSpot.h>

// Mapping field index with field name in database
std::unordered_map<ecFieldId, std::string> g_mParkingSpotIndex = {
	{ecFieldId::TABLE_PARKING_SPOT_PARKING_SPOT_ID, "ParkingSpotID"},
	{ecFieldId::TABLE_PARKING_SPOT_LICENSE_PLATE, "LicensePlate"},
	{ecFieldId::TABLE_PARKING_SPOT_STATUS, "Status"}
};

DB_ParkingSpot::DB_ParkingSpot(const std::string& _tableName) :
	IDBTable(_tableName)
{
	m_tableId = ecTableID::DB_PARKING_SPOTS;
}

std::string DB_ParkingSpot::createQuery(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal)
{
	auto iter = g_mParkingSpotIndex.begin();
	if (_filterIndex == DWORD_MAX)
	{
			
	}
	else
	{
		iter = g_mParkingSpotIndex.find(static_cast<ecFieldId>(_filterIndex));
		if (iter == g_mParkingSpotIndex.end())
		{
			LOG_ERROR("Filter index is invalid");
			return "";
		}
	}

	std::string queryContent = "";

	if (_queryIndex == DWORD_MAX)
	{
		// Select all Fields
		queryContent = "*";
	}
	else
	{
		for (int i = (int)ecFieldId::TABLE_PARKING_SPOT_PARKING_SPOT_ID; i <= (int)ecFieldId::TABLE_PARKING_SPOT_STATUS; i *= 2)
		{
			if (_queryIndex & BIT(i))
			{
				// Make content need to query
				queryContent.append(g_mParkingSpotIndex[static_cast<ecFieldId>(i)].c_str()).append(",");
			}
		}
		// Remove the last comma (',')
		queryContent.pop_back();
	}

	// Make query
	QString queryStr = "";
	if (_filterIndex == DWORD_MAX)
	{
		queryStr = QString("SELECT %1 FROM %2").arg(QString(queryContent.c_str())).arg(QString(m_tableName.c_str()));
	}
	else
	{
		queryStr = QString("SELECT %1 FROM %2 WHERE %3='%4'").arg(QString(queryContent.c_str())).arg(QString(m_tableName.c_str()))\
			.arg(QString((*iter).second.c_str())).arg(QString(_filterVal.c_str()));
	}

	return queryStr.toStdString();
}

std::string DB_ParkingSpot::createQuery(const int& _queryIndex, const int& _filterIndex, const QList<std::string>& _filterVal)
{
	// Create Query Condition
	std::string queryCondition = "";
	int idx = 0;
	QString condition = "";
	for (int i = (int)ecFieldId::TABLE_PARKING_SPOT_PARKING_SPOT_ID; i <= (int)ecFieldId::TABLE_PARKING_SPOT_STATUS; i *= 2)
	{
		if (_filterIndex & i)
		{
			condition.append(QString(" AND %1 = '%2'").arg(g_mParkingSpotIndex[(ecFieldId)i].c_str()).arg(_filterVal.at(idx++).c_str()));
		}
	}

	// Trim first ' AND '
	std::string sCondition = condition.toStdString().substr(5);

	// Create Query content
	std::string queryContent = "";
	if (_queryIndex == DWORD_MAX)
	{
		// Select all Fields
		queryContent = "*";
	}
	else
	{
		for (int i = (int)ecFieldId::TABLE_PARKING_SPOT_PARKING_SPOT_ID; i <= (int)ecFieldId::TABLE_PARKING_SPOT_STATUS; i *= 2)
		{
			if (_queryIndex & BIT(i))
			{
				// Make content need to query
				queryContent.append(g_mParkingSpotIndex[static_cast<ecFieldId>(i)].c_str()).append(",");
			}
		}
		// Remove the last comma (',')
		queryContent.pop_back();
	}

	// Make query
	QString queryStr = QString("SELECT %1 FROM %2 WHERE %3").arg(QString(queryContent.c_str())).arg(QString(m_tableName.c_str()))\
		.arg(QString(sCondition.c_str()));

	return queryStr.toStdString();
}


std::string DB_ParkingSpot::createQueryUpdateAccount(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal, const std::string& _value, const std::string& _fieldName)
{
	auto iter = g_mParkingSpotIndex.find(static_cast<ecFieldId>(_filterIndex));
	if (iter == g_mParkingSpotIndex.end())
	{
		LOG_ERROR("Filter index is invalid");
		return "";
	}

	// Make query
	QString queryStr = QString("UPDATE %1 SET %2='%3' WHERE %4='%5'").arg(QString(m_tableName.c_str()))\
		.arg(QString((*iter).second.c_str())).arg(QString(_value.c_str())).arg(QString(_fieldName.c_str())).arg(QString(_filterVal.c_str()));

	return queryStr.toStdString();
}

std::string DB_ParkingSpot::createQueryInsertAcount(const int& _queryIndex, const std::unordered_map<ecFieldId, std::string>& _accountField, const stSignUpInfo& _signUpInfor)
{
	std::string queryColumns = "";
	std::string queryValues = "";

	for (int i = (int)ecFieldId::TABLE_PARKING_SPOT_PARKING_SPOT_ID; i <= (int)ecFieldId::TABLE_PARKING_SPOT_STATUS; i *= 2)
	{

		auto colIter = _accountField.find(static_cast<ecFieldId>(i));
		if (colIter == _accountField.end())
		{
			LOG_ERROR("Missing column mapping for field index: " + std::to_string(i));
		}

		queryColumns.append(colIter->second).append(",");
		switch (static_cast<ecFieldId>(i))
		{
		case ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID:
			queryValues.append("'").append((_signUpInfor.mPhoneNumber)).append("',");
			break;
		case ecFieldId::TABLE_ACCOUNT_PASSWORD:
			queryValues.append("'").append(_signUpInfor.mPassWord).append("',");
			break;
		case ecFieldId::TABLE_ACCOUNT_FULL_NAME:
			queryValues.append("'").append(_signUpInfor.mFullName).append("',");
			break;
		case ecFieldId::TABLE_ACCOUNT_APPROVED_STATUS:
			queryValues.append("'").append(_signUpInfor.mIsApproved ? "1" : "0").append("',");
			break;
		default:
			LOG_ERROR("Unhandled field in SignUpInfo");
			break;
		}

	}


	if (!queryColumns.empty())
		queryColumns.pop_back();
	if (!queryValues.empty())
		queryValues.pop_back();


	QString queryStr = QString("INSERT INTO %1 (%2) VALUES (%3)")
		.arg(QString(m_tableName.c_str()))
		.arg(QString(queryColumns.c_str()))
		.arg(QString(queryValues.c_str()));

	return queryStr.toStdString();
}

std::string DB_ParkingSpot::createQueryInsert(QList<std::string> _insertVals)
{
	std::string queryColumns = "";
	std::string queryValues = "";

	int idx = 0;
	for (int i = (int)ecFieldId::TABLE_PARKING_SPOT_PARKING_SPOT_ID; i <= (int)ecFieldId::TABLE_PARKING_SPOT_STATUS; i *= 2)
	{
		auto colIter = g_mParkingSpotIndex.find(static_cast<ecFieldId>(i));
		if (colIter == g_mParkingSpotIndex.end())
		{
			LOG_ERROR("Missing column mapping for field index: " + std::to_string(i));
		}

		queryColumns.append(colIter->second).append(",");
		queryValues.append("'").append(_insertVals.at(idx++)).append("',");
	}


	if (!queryColumns.empty())
		queryColumns.pop_back();
	if (!queryValues.empty())
		queryValues.pop_back();


	QString queryStr = QString("INSERT INTO %1 (%2) VALUES (%3)")
		.arg(QString(m_tableName.c_str()))
		.arg(QString(queryColumns.c_str()))
		.arg(QString(queryValues.c_str()));

	return queryStr.toStdString();
}

// For DB Vehicle -> Update follow key (LicensePlate) field
std::string DB_ParkingSpot::createQueryUpdate(QList<std::string> _updateVals, const int& _filterIdx, std::string& _filterVal)
{
	QString sUpdateContent = "";
	int idx = 0;
	for (int i = (int)ecFieldId::TABLE_PARKING_SPOT_PARKING_SPOT_ID; i <= (int)ecFieldId::TABLE_PARKING_SPOT_STATUS; i *= 2)
	{
		sUpdateContent.append(QString(" AND %1='%2'").arg(g_mParkingSpotIndex[(ecFieldId)i].c_str()).arg(_updateVals.at(idx++).c_str()));
	}

	std::string updateContent = sUpdateContent.toStdString().substr(5);

	QString queryStr = QString("UPDATE %1 SET %2 WHERE %3='%4'").arg(m_tableName.c_str())\
		.arg(updateContent.c_str())\
		.arg(g_mParkingSpotIndex[(ecFieldId)_filterIdx].c_str())\
		.arg(_filterVal.c_str());

	return queryStr.toStdString();
}

std::string DB_ParkingSpot::createQueryDelete(const int& _filterIdx, const std::string& _filterVal)
{
	QString condition = QString("%1='%2'").arg(g_mParkingSpotIndex[(ecFieldId)_filterIdx].c_str()).arg(_filterVal.c_str());

	QString queryStr = QString("DELETE FROM %1 WHERE %3'").arg(m_tableName.c_str()).arg(condition);

	return queryStr.toStdString();
}

SCPS_Err DB_ParkingSpot::query(const QString& _queryStr, CallBack_Muliple _callBack)
{
	SCPS_Err err = Err_OK;

	// If select all fields
	if (_queryStr.toStdString().find('*') != std::string::npos)
	{
		QSqlQuery query(_queryStr);
		// If there is more than 1 phone number exist
		if (query.size() > 1)
		{
			LOG_WARNING("There is more than one account with same phonenumber");
			err = Err_DB_INFO_INVALID;
		}
		else
		{
			QSqlRecord record = query.record();
			int fieldNum = record.count();
			std::vector<QList<std::string>> queryResult;
			while (query.next())
			{
				QList<std::string> queryInfo;
				for (int i = 0; i < fieldNum; i++)
				{
					queryInfo.emplace_back(query.value(i).toString().toStdString());
				}
				queryResult.emplace_back(queryInfo);
			}
			// Call Back to update accountInfo get from DataBase

			if (queryResult.size()) {
				if (_callBack)
				{
					_callBack(queryResult);
				}
			}
			else
			{
				LOG_WARNING("Infor is not exist in DB");
				err = Err_DB_INFO_NOT_EXIST;
			}
		}
	}
	else
	{
		LOG_INFO("Search by contain does not support yet!");
		err = Err_DB_INFO_NOT_SUPPORTED;
	}

	return err;
}

SCPS_Err DB_ParkingSpot::queryNonCallBack(const QString& _queryStr)
{
	SCPS_Err err = Err_OK;

	// Insert to table
	QSqlQuery query(_queryStr);

	return err;
}