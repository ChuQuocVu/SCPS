#include <DataBase/SCPSDBManager.h>
#include <Timer/SCPSTimerMonitor.h>
#include <DataBase/DB/DB_Account.h>
#include <DataBase/DB/DB_Vehicles.h>
#include <DataBase/DB/DB_Barriers.h>
#include <DataBase/DB/DB_BookingRecord.h>
#include <DataBase/DB/DB_Invoices.h>
#include <DataBase/DB/DB_ParkingSpot.h>
#include <DataBase/DB/DB_RequestOTP.h>
#include <DataBase/DB/DB_OTP.h>

bool SCPSDBManager::onInitialize(std::string _connectionStr)
{
	bool bRtn = true;

	// If connection string is empty -> Create default connection string
	if (_connectionStr.compare("") == 0)
	{
		QString connectStr = QString("DRIVER={%1};").arg(DB_DRIVER_NAME);
		connectStr.append(QString("SERVER=%1,%2;").arg(DB_SERVER).arg(DB_PORT_PRIMARY));
		connectStr.append(QString("DATABASE=%1;").arg(DB_NAME));
		connectStr.append(QString("UID=%1;").arg(DB_USERID));
		connectStr.append(QString("PWD=%1;").arg(DB_PASSWORD));

		// Update connection String
		_connectionStr = connectStr.toStdString();
	}

	// Set local connection String
	m_connectionString = _connectionStr;
	
	m_dataBase = QSqlDatabase::addDatabase(DB_DRIVER_TYPE);

	// Set DataBase name
	m_dataBase.setDatabaseName(QString(m_connectionString.c_str()));

	// Open DataBase
	m_bConnected = m_dataBase.open();
	if (m_bConnected)
	{
		// Create all Database 's tables
		createTables();
	}
	else
	{
		std::string errMsg = "Faield to open DataBase: " + m_dataBase.lastError().text().toStdString();
		LOG_ERROR(errMsg);
	}

	// Callback function to reconnect database
	auto heartBeatFunc = [=]()
	{
		if (!m_dataBase.open())
		{
			LOG_ERROR("Database connection lost. Attempting to reconnect...");
			if (m_dataBase.isOpen()) m_dataBase.close();
			if (m_dataBase.open())
			{
				LOG_INFO("Reconnected to the database.");
				// If Database have not connected before -> Create all Tables
				if (!m_bConnected)
				{
					m_bConnected = true;
					LOG_INFO("Connected database at the first time -- Creating Tables....");
					createTables();
				}
			}
			else
			{
				std::string errMsg = "Failed to reconnect to the database: " + m_dataBase.lastError().text().toStdString();
				LOG_ERROR(errMsg);
			}
		}
	};

	// Create hearbeat lifecycle for Database after 30s
	SCPSTimerMonitor::getInstance()->createTimer(DB_HEARBEAT_TIMER_ID, 30000, heartBeatFunc);
	SCPSTimerMonitor::getInstance()->startTimer(DB_HEARBEAT_TIMER_ID);

	return bRtn;
}

bool SCPSDBManager::isAlive()
{
	std::lock_guard<std::mutex> lock(m_heartBeatLock);
	return m_bConnected;
}

void SCPSDBManager::onFinalize()
{
	// Close database
	if (m_dataBase.isOpen())
	{
		m_dataBase.close();
	}

	// Destroy all tables
	for (auto table : m_DBTables)
	{
		SCPS_FREE_MEMORY(table.second)
	}
	m_DBTables.clear();
	std::unordered_map<ecTableID, IDBTable*>().swap(m_DBTables);

	// Destroy timer
	SCPSTimerMonitor::getInstance()->destroyTimer(DB_HEARBEAT_TIMER_ID);
}

void SCPSDBManager::createTables()
{
	QStringList tableList = m_dataBase.tables();
	for (auto tableName : tableList)
	{
		IDBTable* pTable = nullptr;

		auto iter = g_DBTableMap.find(tableName.toStdString());
		if (iter != g_DBTableMap.end())
		{
			ecTableID tableId = iter->second;
			switch (tableId)
			{
			case ecTableID::DB_ACCOUNT:
			{
				pTable = new DB_Account(tableName.toStdString());
				break;
			}
			case ecTableID::DB_REQUEST_OTP:
				pTable = new DB_RequestOTP(tableName.toStdString());
				break;
			case ecTableID::DB_VEHICLES:
				pTable = new DB_Vehicle(tableName.toStdString());
				break;
			case ecTableID::DB_PARKING_SPOTS:
				pTable = new DB_ParkingSpot(tableName.toStdString());
				break;
			case ecTableID::DB_PARKING_RECORDS:
				break;
			case ecTableID::DB_BOOKING_RECORDS:
				pTable = new DB_BookingRecord(tableName.toStdString());
				break;
			case ecTableID::DB_BARRIERS:
				pTable = new DB_Barriers(tableName.toStdString());
				break;
			case ecTableID::DB_INVOICES:
				pTable = new DB_Invoices(tableName.toStdString());
				break;
			case ecTableID::DB_OTP:
				pTable = new DB_OTP(tableName.toStdString());
				break;
			default:
				LOG_WARNING("TableId is invalid!");
				break;
			}

			// If table is valid --> Add into DBtable Map
			if (pTable)
			{
				m_DBTables.emplace(tableId, pTable);
			}
		}
	}
}

void SCPSDBManager::onUpdate()
{
	for (auto table : m_DBTables)
	{
		// Update all tables exist
		if (table.second)
		{
			table.second->onUpdate();
		}
	}
}

SCPS_Err SCPSDBManager::requestQuery(const ecTableID& _tableId, const int& _filterIndex, const std::string& _filterVal,const eCreateQueryType& _queryType, CallBack _callBack)
{
	SCPS_Err err = Err_OK;
	if (_tableId == ecTableID::None || _tableId == ecTableID::MAX)
	{
		LOG_WARNING("TableId is invalid");
		err = Err_DB_INFO_INVALID;
	}
	else
	{
		IDBTable* pTable = m_DBTables[_tableId];
		if (!pTable)
		{
			LOG_ERROR("DBTable is NULL of Invalid!");
			return Err_DB_INFO_INVALID;
		}

		switch (_tableId)
		{
		case ecTableID::DB_ACCOUNT:
		{
			switch (_queryType)
			{
			case eCreateQueryType::QuerySeach:
			{
				auto iter = m_DBTables.find(_tableId);
				if (iter != m_DBTables.end())
				{
					DB_Account* pAccountTable = dynamic_cast<DB_Account*>(iter->second);
					std::string query = pAccountTable->createQuery(DWORD_MAX, _filterIndex, _filterVal);
					if (query.compare(""))
					{
						// Perform query
						err = pAccountTable->query(QString(query.c_str()), _callBack);
					}
				}
				break;
			}
			case eCreateQueryType::QueryUpdateName:
			{
				stEditName editNameVal = SharedData::getInstance()->getEditNewName();
				auto iter = m_DBTables.find(_tableId);
				if (iter != m_DBTables.end())
				{
					DB_Account* pAccountTable = dynamic_cast<DB_Account*>(iter->second);
					std::string query = pAccountTable->createQueryUpdateAccount(DWORD_MAX, _filterIndex, _filterVal, editNameVal.mFullNameEdit, g_mAccountIndex.at(ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID));
					if (query.compare(""))
					{
						// Perform query
						err = pAccountTable->queryUpdate(QString(query.c_str()), nullptr);
					}
				}
				stQueryAccountInfo accInfor = SharedData::getInstance()->getQueryAccountInfo();
				accInfor.mFullName = editNameVal.mFullNameEdit;
				SharedData::getInstance()->setQueryAccountInfo(accInfor);
				break;
			}
			case eCreateQueryType::QueryUpdatePassWord:
			{
				stChangePassWord passWordVal = SharedData::getInstance()->getPassWordSceneChanged();
				auto iter = m_DBTables.find(_tableId);
				if (iter != m_DBTables.end())
				{
					DB_Account* pAccountTable = dynamic_cast<DB_Account*>(iter->second);
					std::string query = pAccountTable->createQueryUpdateAccount(DWORD_MAX, _filterIndex, _filterVal, passWordVal.mNewPassWord, g_mAccountIndex.at(ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID));
					if (query.compare(""))
					{
						// Perform query
						err = pAccountTable->queryUpdate(QString(query.c_str()), nullptr);
					}
				}
				stQueryAccountInfo accInfor = SharedData::getInstance()->getQueryAccountInfo();
				accInfor.mPassWord = passWordVal.mNewPassWord;
				SharedData::getInstance()->setQueryAccountInfo(accInfor);
				break;
			}
			default:
				break;
			}
			
			break;
		}
		default:
			break;
		}
	}

	return err;
}

SCPS_Err SCPSDBManager::requestQuery(const ecTableID& _tableId, const int& _filterIndex, const QList<std::string>& _filterVal, const eCreateQueryType& _queryType, CallBack_Muliple _callBack, const int& _queryIndex)
{
	SCPS_Err err = Err_OK;
	if (_tableId == ecTableID::None || _tableId == ecTableID::MAX)
	{
		LOG_WARNING("TableId is invalid");
		err = Err_DB_INFO_INVALID;
	}
	else
	{
		IDBTable* pTable = m_DBTables[_tableId];
		if (!pTable)
		{
			LOG_ERROR("DBTable is NULL of Invalid!");
			return Err_DB_INFO_INVALID;
		}

		switch (_tableId)
		{
		case ecTableID::DB_VEHICLES:
		{
			DB_Vehicle* pVehicleTable = dynamic_cast<DB_Vehicle*>(m_DBTables[_tableId]);
			std::string queryStr = "";
			switch (_queryType)
			{
			case eCreateQueryType::QuerySeach:
			{
				queryStr = pVehicleTable->createQuery(DWORD_MAX, _filterIndex, _filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->query(queryStr.c_str(), _callBack);
				}
				break;
			}
			case eCreateQueryType::QueryInsert:
			{
				queryStr = pVehicleTable->createQueryInsert(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QueryDelete:
			{
				queryStr = pVehicleTable->createQueryDelete(_filterIndex, _filterVal.at(0));
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QueryUpdate:
			{
				queryStr = pVehicleTable->createQueryUpdate(_filterVal, _filterIndex, _filterVal.at(2));
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			default:
				break;
			}
			break;
		}
		case ecTableID::DB_BARRIERS:
		{
			DB_Barriers* pBarriersTable = dynamic_cast<DB_Barriers*>(m_DBTables[_tableId]);
			std::string queryStr = "";
			switch (_queryType)
			{
			case eCreateQueryType::QueryUpdate:
			{
				queryStr = pBarriersTable->createQueryUpdate(_filterVal, _filterIndex, _filterVal.at(0));
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pBarriersTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			default:
				break;
			}
			break;
		}
		case ecTableID::DB_BOOKING_RECORDS:
		{
			DB_BookingRecord* pVehicleTable = dynamic_cast<DB_BookingRecord*>(m_DBTables[_tableId]);
			std::string queryStr = "";
			switch (_queryType)
			{
			case eCreateQueryType::QuerySeach:
			{
				queryStr = pVehicleTable->createQuery(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->query(queryStr.c_str(), _callBack);
				}
				break;
			}
			case eCreateQueryType::QueryInsert:
			{
				queryStr = pVehicleTable->createQueryInsert(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QueryDelete:
			{
				queryStr = pVehicleTable->createQueryDelete(_filterIndex, _filterVal.at(0));
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			//case eCreateQueryType::QueryUpdate:
			//{
			//	queryStr = pVehicleTable->createQueryUpdate(_filterIndex, _filterVal.at(0));
			//	if (queryStr.compare("") != 0)
			//	{
			//		// Perform Query
			//		err = pVehicleTable->queryNonCallBack(queryStr.c_str());
			//	}
			//}
			default:
				break;
			}
			break;
		}
		case ecTableID::DB_INVOICES:
		{
			DB_Invoices* pVehicleTable = dynamic_cast<DB_Invoices*>(m_DBTables[_tableId]);
			std::string queryStr = "";
			switch (_queryType)
			{
			case eCreateQueryType::QuerySeach:
			{
				queryStr = pVehicleTable->createQuery(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->query(queryStr.c_str(), _callBack);
				}
				break;
			}
			case eCreateQueryType::QueryInsert:
			{
				queryStr = pVehicleTable->createQueryInsert(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QueryDelete:
			{
				queryStr = pVehicleTable->createQueryDelete(_filterIndex, _filterVal.at(0));
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QueryUpdate:
			{
				queryStr = pVehicleTable->createQueryUpdate(_filterVal, _filterIndex, _filterVal.at(2));
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			default:
				break;
			}
			break;
		}
		case ecTableID::DB_PARKING_SPOTS:
		{
			DB_ParkingSpot* pVehicleTable = dynamic_cast<DB_ParkingSpot*>(m_DBTables[_tableId]);
			std::string queryStr = "";
			switch (_queryType)
			{
			case eCreateQueryType::QuerySeach:
			{
				queryStr = pVehicleTable->createQuery(DWORD_MAX, _filterIndex, _filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->query(queryStr.c_str(), _callBack);
				}
				break;
			}
			case eCreateQueryType::QueryInsert:
			{
				queryStr = pVehicleTable->createQueryInsert(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QueryDelete:
			{
				queryStr = pVehicleTable->createQueryDelete(_filterIndex, _filterVal.at(0));
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QueryUpdate:
			{
				queryStr = pVehicleTable->createQueryUpdate(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pVehicleTable->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			default:
				break;
			}
			break;
		}
		case ecTableID::DB_OTP:
		{
			DB_OTP* pOTP = dynamic_cast<DB_OTP*>(m_DBTables[_tableId]);
			std::string queryStr = "";
			switch (_queryType)
			{
			case eCreateQueryType::QueryInsert:
			{
				queryStr = pOTP->createQueryInsert(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pOTP->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			case eCreateQueryType::QuerySeach:
			{
				queryStr = pOTP->createQuery(DWORD_MAX, _filterIndex, _filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pOTP->query(queryStr.c_str(), _callBack);
				}
				break;
			}
			default:
				break;
			}
			break;
		}
		case ecTableID::DB_REQUEST_OTP:
		{
			DB_RequestOTP* pRequestOTP = dynamic_cast<DB_RequestOTP*>(m_DBTables[_tableId]);
			std::string queryStr = "";
			switch (_queryType)
			{
			case eCreateQueryType::QueryInsert:
			{
				queryStr = pRequestOTP->createQueryInsert(_filterVal);
				if (queryStr.compare("") != 0)
				{
					// Perform Query
					err = pRequestOTP->queryNonCallBack(queryStr.c_str());
				}
				break;
			}
			default:
				break;
			}
			break;
		}
		default:
			break;
		}
	}

	return err;
}

SCPS_Err SCPSDBManager::requestQuery(const ecTableID& _tableId, const stSignUpInfo& _signUpInfor)
{

	SCPS_Err err = Err_OK;
	if (_tableId == ecTableID::None || _tableId == ecTableID::MAX)
	{
		LOG_WARNING("TableId is invalid");
		err = Err_DB_INFO_INVALID;
	}
	else
	{
		IDBTable* pTable = m_DBTables[_tableId];
		if (!pTable)
		{
			LOG_ERROR("DBTable is NULL of Invalid!");
			return Err_DB_INFO_INVALID;
		}

		switch (_tableId)
		{
		case ecTableID::DB_ACCOUNT:
		{
			auto iter = m_DBTables.find(_tableId);
			if (iter != m_DBTables.end())
			{
				DB_Account* pAccountTable = dynamic_cast<DB_Account*>(iter->second);
				std::string query = pAccountTable->createQueryInsertAcount(DWORD_MAX, g_mAccountIndex, _signUpInfor);
				if (query.compare(""))
				{
					// Perform query
					err = pAccountTable->queryInsert(QString(query.c_str()), nullptr);
				}
			}
			break;
		}
		default:
			break;
		}
	}
	return err;
}
