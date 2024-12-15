#pragma once
#include <DataBase/Interface/IDBTable.h>
#include <Common/SCPSShareData.h>

using CallBack_Muliple = std::function<void(std::vector<QList<std::string>>)>;
class SCPS_API DB_ParkingSpot : public IDBTable
{
public:
	DB_ParkingSpot(const std::string&);
	~DB_ParkingSpot() = default;

	virtual std::string createQuery(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal) override; // Create Query to get value base on filterIndex
	virtual std::string createQueryUpdateAccount(const int& _queryIndex, const int& _filterIndex, const std::string& _filterVal, const std::string& _value, const std::string& _fieldName) override;
	virtual std::string createQueryInsertAcount(const int& _queryIndex, const std::unordered_map<ecFieldId, std::string>& _accountField, const stSignUpInfo& _signUpInfor) override;

	// New Design
	virtual std::string createQuery(const int& _queryIndex, const int& _filterIndex, const QList<std::string>& _filterVals); // Create Query to get value base on multiple filterIndex
	virtual std::string createQueryInsert(QList<std::string>);
	virtual std::string createQueryUpdate(QList<std::string>, const int&, std::string&);
	virtual std::string createQueryDelete(const int&, const std::string&);
	virtual SCPS_Err query(const QString& _queryStr, CallBack_Muliple _callBack);      // Perform query to current table
	virtual SCPS_Err queryNonCallBack(const QString& _queryStr);
};

extern std::unordered_map<ecFieldId, std::string> g_mParkingSpotIndex;