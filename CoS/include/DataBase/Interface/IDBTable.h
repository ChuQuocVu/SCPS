#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>

// Booking Service callBack
using CallBack = std::function<void(QList<std::string>)>;

// This Abstract class is Common for all Database table
class SCPS_API IDBTable
{
public:
	IDBTable(const std::string &_tableName = "") : m_tableName(_tableName) {}
	virtual ~IDBTable() = default;

	virtual std::string getTableName() { return m_tableName; }
	virtual ecTableID getTableId() { return m_tableId; }

	virtual SCPS_Err query(const QString &_queryStr, CallBack _callBack) = 0; // Perform query to current table
	virtual SCPS_Err queryInsert(const QString &_queryStr, CallBack _callBack) = 0;
	virtual SCPS_Err queryUpdate(const QString &_queryStr, CallBack _callBack) = 0;
	virtual std::string createQuery(const int &_queryIndex, const int &_filterIndex, const std::string &_filterVal) = 0;
	virtual std::string createQueryUpdateAccount(const int &_queryIndex, const int &_filterIndex, const std::string &_filterVal, const std::string &_value, const std::string &_fieldName) = 0;
	virtual std::string createQueryInsertAcount(const int &_queryIndex, const std::unordered_map<ecFieldId, std::string> &_accountField, const stSignUpInfo &_signUpInfor) = 0; // Create Query to get value base on filterIndex

protected:
	std::string m_tableName;
	ecTableID m_tableId;
};