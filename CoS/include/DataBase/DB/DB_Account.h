#pragma once
#include <DataBase/Interface/IDBTable.h>
#include <Common/SCPSShareData.h>

// Struct to contain each account information query from Table Account
struct stAccountInfo_Str
{
	QString mAccountId_Str;
	QString mPassWord_Str;
	QString mFullName_Str;
	QString mApprovedStatus_Str;
};

class SCPS_API DB_Account : public IDBTable
{
public:
	DB_Account(const std::string&);
	~DB_Account() = default;

	virtual SCPS_Err query(const QString& _queryStr, CallBack _callBack) override;      // Perform query to current table
	virtual SCPS_Err queryInsert(const QString& _queryStr, CallBack _callBack) override;
	virtual SCPS_Err queryUpdate(const QString& _queryStr, CallBack _callBack) override;
	virtual std::string createQuery(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal) override; // Create Query to get value base on filterIndex
	virtual std::string createQueryUpdateAccount(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal, const std::string& _value, const std::string& _fieldName) override;
	virtual std::string createQueryInsertAcount(const int& _queryIndex, const std::unordered_map<ecFieldId, std::string> & _accountField, const stSignUpInfo& _signUpInfor) override;
private:
	QList<stAccountInfo_Str> m_infos;
};

extern std::unordered_map<ecFieldId, std::string> g_mAccountIndex;