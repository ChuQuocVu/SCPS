#include <DataBase/DB/DB_Account.h>

// Mapping field index with field name in database
std::unordered_map<ecFieldId, std::string> g_mAccountIndex = {
	{ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID, "AccountId"},
	{ecFieldId::TABLE_ACCOUNT_PASSWORD, "Password"},
	{ecFieldId::TABLE_ACCOUNT_FULL_NAME, "FullName"},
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
		for (int i = (int)ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID; i <= (int)ecFieldId::TABLE_ACCOUNT_APPROVED_STATUS; i++)
		{
			if (_queryIndex & BIT(i))
			{
				// Make content need to query
				queryContent.append(g_mAccountIndex[static_cast<ecFieldId>(i)].c_str()).append(",");
			}
		}
	}
	
	// Remove the last comma (',')
	queryContent.pop_back();

	// Make query
	QString queryStr = QString("SELECT %1 FROM %2 WHERE %3='%4'").arg(QString(queryContent.c_str())).arg(QString(m_tableName.c_str()))\
																	.arg(QString((*iter).second.c_str())).arg(QString(_filterVal.c_str()));
	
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
		if (query.exec())
		{
			if (query.size() > 1)
			{
				LOG_WARNING("There is more than one account with same phonenumber");
				err = Err_DB_INFO_INVALID;
			}
			else if (query.size() < 0)
			{
				LOG_WARNING("There is no account with specific phonenumber exist!");
				err = Err_DB_INFO_NOT_EXIST;
			}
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
				_callBack(accountInfo);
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