#include <DataBase/DB/DB_BookingRecord.h>

// Mapping field index with field name in database
std::unordered_map<ecFieldId, std::string> g_mBookingRecordIndex = {
	{ecFieldId::TABLE_BOOKING_RECORD_BOOKING_ID, "BookingID"},
	{ecFieldId::TABLE_BOOKING_RECORD_PARKING_SPOT_ID, "ParkingSpotID"},
	{ecFieldId::TABLE_BOOKING_RECORD_LICENSE_PLATE, "LicensePlate"},
	{ecFieldId::TABLE_BOOKING_RECORD_START_TIME, "StartTime"},
	{ecFieldId::TABLE_BOOKING_RECORD_BOOKING_PERIOD, "BookingPeriod"},
	{ecFieldId::TABLE_BOOKING_RECORD_PRICE, "Price"}
};

DB_BookingRecord::DB_BookingRecord(const std::string& _tableName) :
	IDBTable(_tableName)
{
	m_tableId = ecTableID::DB_BOOKING_RECORDS;
}

void DB_BookingRecord::onUpdate()
{

}

std::string DB_BookingRecord::createQuery(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal)
{
	auto iter = g_mBookingRecordIndex.find(static_cast<ecFieldId>(_filterIndex));
	if (iter == g_mBookingRecordIndex.end())
	{
		LOG_ERROR("Filter index is invalid");
		return "";
	}

	std::string queryContent = "";

	if (_queryIndex == DWORD_MAX)
	{
		// Select all Fields
		queryContent = "*";
	}
	else
	{
		for (int i = (int)ecFieldId::TABLE_BOOKING_RECORD_BOOKING_ID; i <= (int)ecFieldId::TABLE_BOOKING_RECORD_PRICE; i *= 2)
		{
			if (_queryIndex & BIT(i))
			{
				// Make content need to query
				queryContent.append(g_mBookingRecordIndex[static_cast<ecFieldId>(i)].c_str()).append(",");
			}
		}
		// Remove the last comma (',')
		queryContent.pop_back();
	}

	// Make query
	QString queryStr = QString("SELECT %1 FROM %2 WHERE %3='%4'").arg(QString(queryContent.c_str())).arg(QString(m_tableName.c_str()))\
		.arg(QString((*iter).second.c_str())).arg(QString(_filterVal.c_str()));

	return queryStr.toStdString();
}

std::string DB_BookingRecord::createQuery(const QList<std::string>& _filterVal)
{
	// Make query
	QString queryStr = "";
	if (_filterVal.size())
	{
		queryStr = QString("SELECT * FROM %1 WHERE LicensePlate='%2'").arg(QString(m_tableName.c_str()))\
			.arg(QString(_filterVal.at(0).c_str()));
	}
	else
	{
		// No action
	}

	return queryStr.toStdString();
}


std::string DB_BookingRecord::createQueryUpdateAccount(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal, const std::string& _value, const std::string& _fieldName)
{
	auto iter = g_mBookingRecordIndex.find(static_cast<ecFieldId>(_filterIndex));
	if (iter == g_mBookingRecordIndex.end())
	{
		LOG_ERROR("Filter index is invalid");
		return "";
	}

	// Make query
	QString queryStr = QString("UPDATE %1 SET %2='%3' WHERE %4='%5'").arg(QString(m_tableName.c_str()))\
		.arg(QString((*iter).second.c_str())).arg(QString(_value.c_str())).arg(QString(_fieldName.c_str())).arg(QString(_filterVal.c_str()));

	return queryStr.toStdString();
}

std::string DB_BookingRecord::createQueryInsertAcount(const int& _queryIndex, const std::unordered_map<ecFieldId, std::string>& _accountField, const stSignUpInfo& _signUpInfor)
{
	std::string queryColumns = "";
	std::string queryValues = "";

	for (int i = (int)ecFieldId::TABLE_BOOKING_RECORD_BOOKING_ID; i <= (int)ecFieldId::TABLE_BOOKING_RECORD_PRICE; i *= 2)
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

std::string DB_BookingRecord::createQueryInsert(QList<std::string> _insertVals)
{
	std::string queryColumns = "";
	std::string queryValues = "";

	int idx = 0;
	for (int i = (int)ecFieldId::TABLE_BOOKING_RECORD_PARKING_SPOT_ID; i <= (int)ecFieldId::TABLE_BOOKING_RECORD_PRICE; i *= 2)
	{
		auto colIter = g_mBookingRecordIndex.find(static_cast<ecFieldId>(i));
		if (colIter == g_mBookingRecordIndex.end())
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
std::string DB_BookingRecord::createQueryUpdate(QList<std::string> _updateVals, const int& _filterIdx, std::string& _filterVal)
{
	QString sUpdateContent = "";
	int idx = 0;
	for (int i = (int)ecFieldId::TABLE_BOOKING_RECORD_BOOKING_ID; i <= (int)ecFieldId::TABLE_BOOKING_RECORD_PRICE; i *= 2)
	{
		sUpdateContent.append(QString(" AND %1='%2'").arg(g_mBookingRecordIndex[(ecFieldId)i].c_str()).arg(_updateVals.at(idx++).c_str()));
	}

	std::string updateContent = sUpdateContent.toStdString().substr(5);

	QString queryStr = QString("UPDATE %1 SET %2 WHERE %3='%4'").arg(m_tableName.c_str())\
		.arg(updateContent.c_str())\
		.arg(g_mBookingRecordIndex[(ecFieldId)_filterIdx].c_str())\
		.arg(_filterVal.c_str());

	return queryStr.toStdString();
}

std::string DB_BookingRecord::createQueryDelete(const int& _filterIdx, const std::string& _filterVal)
{
	QString condition = QString("%1='%2'").arg(g_mBookingRecordIndex[(ecFieldId)_filterIdx].c_str()).arg(_filterVal.c_str());

	QString queryStr = QString("DELETE FROM %1 WHERE %3").arg(m_tableName.c_str()).arg(condition);

	return queryStr.toStdString();
}

SCPS_Err DB_BookingRecord::query(const QString& _queryStr, CallBack_Muliple _callBack)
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

SCPS_Err DB_BookingRecord::queryNonCallBack(const QString& _queryStr)
{
	SCPS_Err err = Err_OK;

	// Insert to table
	QSqlQuery query(_queryStr);

	return err;
}