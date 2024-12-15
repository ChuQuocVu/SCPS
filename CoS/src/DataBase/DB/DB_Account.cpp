#include <DataBase/DB/DB_Account.h>

// Mapping field index with field name in database
std::unordered_map<ecFieldId, std::string> g_mAccountIndex = {
	{ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID, "AccountId"},
	{ecFieldId::TABLE_ACCOUNT_PASSWORD, "Password"},
	{ecFieldId::TABLE_ACCOUNT_FULL_NAME, "FullName"},
	{ecFieldId::TABLE_ACCOUNT_ROLE, "Role"},
	{ecFieldId::TABLE_ACCOUNT_REGISTRATION_DATE, "RegistrationDate"},
	{ecFieldId::TABLE_ACCOUNT_APPROVED_STATUS, "IsApproved"}
};

DB_Account::DB_Account(const std::string& _tableName) :
	IDBTable(_tableName)
{
	m_tableId = ecTableID::DB_ACCOUNT;
}

std::string DB_Account::createQuery(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal)
{
	auto iter = g_mAccountIndex.find(static_cast<ecFieldId>(_filterIndex));
	if (iter == g_mAccountIndex.end())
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
		for (int i = (int)ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID; i <= (int)ecFieldId::TABLE_ACCOUNT_APPROVED_STATUS; i*=2)
		{
			if (_queryIndex & BIT(i))
			{
				// Make content need to query
				queryContent.append(g_mAccountIndex[static_cast<ecFieldId>(i)].c_str()).append(",");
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

std::string DB_Account::createQueryUpdateAccount(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal, const std::string& _value, const std::string& _fieldName)
{
	auto iter = g_mAccountIndex.find(static_cast<ecFieldId>(_filterIndex));
	if (iter == g_mAccountIndex.end())
	{
		LOG_ERROR("Filter index is invalid");
		return "";
	}

	// Make query
	QString queryStr = QString("UPDATE %1 SET %2='%3' WHERE %4='%5'").arg(QString(m_tableName.c_str()))\
		.arg(QString((*iter).second.c_str())).arg(QString(_value.c_str())).arg(QString(_fieldName.c_str())).arg(QString(_filterVal.c_str()));

	return queryStr.toStdString();
}

std::string DB_Account::createQueryInsertAcount(const int& _queryIndex, const std::unordered_map<ecFieldId, std::string>& _accountField, const stSignUpInfo& _signUpInfor)
{
	std::string queryColumns = "";
	std::string queryValues = "";

	for (int i = (int)ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID; i <= (int)ecFieldId::TABLE_ACCOUNT_APPROVED_STATUS; i*=2)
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
		case ecFieldId::TABLE_ACCOUNT_ROLE:
			queryValues.append("'").append(_signUpInfor.mRole).append("',");
			break;
		case ecFieldId::TABLE_ACCOUNT_REGISTRATION_DATE:
			queryValues.append("'").append(_signUpInfor.mRegistrationDate).append("',");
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

SCPS_Err DB_Account::query(const QString& _queryStr, CallBack _callBack)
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
		//else if (query.size() < 0)
		//{
		//	LOG_WARNING("There is no account with specific phonenumber exist!");
		//	err = Err_DB_INFO_NOT_EXIST;
		//}
		else
		{
			QList<std::string> accountInfo;
			QSqlRecord record = query.record();
			int fieldNum = record.count();
			while (query.next())
			{
				for (int i = 0; i < fieldNum; i++)
				{
					accountInfo.emplace_back(query.value(i).toString().toStdString());
				}
			}
			// Call Back to update accountInfo get from DataBase
			if (_callBack) {
				if (accountInfo.size()) {
					_callBack(accountInfo);
				}
				else
				{
					LOG_WARNING("Infor is not exist in DB");
					err = Err_DB_INFO_NOT_EXIST;
				}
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

SCPS_Err DB_Account::queryInsert(const QString& _queryStr, CallBack _callBack)
{
	SCPS_Err err = Err_OK;

	// Insert to table
	QSqlQuery query(_queryStr);

	return err;
}

SCPS_Err DB_Account::queryUpdate(const QString& _queryStr, CallBack _callBack)
{
	SCPS_Err err = Err_OK;

	// Insert to table
	QSqlQuery query(_queryStr);

	return err;
}