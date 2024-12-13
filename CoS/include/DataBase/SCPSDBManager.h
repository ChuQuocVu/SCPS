#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>

// Booking Service callBack
using CallBack = std::function<void(QList<std::string>)>;
using CallBack_Mulitple = std::function<void(std::vector<QList<std::string>>)>;

// Class to manage Main DataBase and all Tables exist
class IDBTable;
class SCPS_API SCPSDBManager
{
public:

	SCPSDBManager() = default;
	virtual ~SCPSDBManager() = default;
	bool onInitialize(std::string _connectionStr = "");
	void onUpdate();
	void onFinalize();

public:
	virtual SCPS_Err requestQuery(const ecTableID&, const int&, const std::string&,const eCreateQueryType&, CallBack _callBack);
	virtual SCPS_Err requestQuery(const ecTableID&, const int&, const QList<std::string>&,const eCreateQueryType&, CallBack_Mulitple _callBack);
	virtual SCPS_Err requestQuery(const ecTableID&, const stSignUpInfo&);
	virtual SCPS_Err requestQuery(const ecTableID&, QList<std::string>);
	bool isAlive();

protected:
	// Create DB Tables after connect successfully
	virtual void createTables();

private:
	std::unordered_map<ecTableID, IDBTable*> m_DBTables;
	QSqlDatabase m_dataBase;
	bool m_bConnected{ false };	// Flag to check database is connected successfully at first time
	std::string m_connectionString;
	std::mutex m_heartBeatLock;
};