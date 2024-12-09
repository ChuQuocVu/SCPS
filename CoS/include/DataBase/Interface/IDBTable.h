#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>

// Booking Service callBack
using CallBack = std::function<void(QList<std::string>)>;

// This Abstract class is Common for all Database table
class SCPS_API IDBTable
{
public:
	IDBTable(const std::string& _tableName="") : m_tableName (_tableName) {}
	virtual ~IDBTable() = default;

	virtual std::string getTableName() { return m_tableName; }
	virtual ecTableID getTableId() { return m_tableId; }

	virtual SCPS_Err query(const QString& _queryStr, CallBack _callBack) = 0;	// Perform query to current table
	virtual std::string createQuery(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal) = 0; // Create Query to get value base on filterIndex

protected:
	std::string m_tableName;
	ecTableID m_tableId;
};