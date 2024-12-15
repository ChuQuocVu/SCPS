#include <DataBase/DB/DB_Invoices.h>

// Mapping field index with field name in database
std::unordered_map<ecFieldIdInvoice, std::string> g_mInvoiceIndex = {
	{ecFieldIdInvoice::TABLE_INVOICE_INVOICE_ID, "InvoiceID"},
	{ecFieldIdInvoice::TABLE_INVOICE_BOOKING_ID, "BookingID"},
	{ecFieldIdInvoice::TABLE_INVOICE_BOOKING_PERIOD, "BookingPeriod"},
	{ecFieldIdInvoice::TABLE_INVOICE_PRICE, "Price"},
	{ecFieldIdInvoice::TABLE_INVOICE_AMOUNT, "Amount"},
	{ecFieldIdInvoice::TABLE_INVOICE_QR_CODE_URL, "QRCodeURL"},
	{ecFieldIdInvoice::TABLE_INVOICE_VNPAY_TRANSACTION_ID, "VNPayTransactionID"},
	{ecFieldIdInvoice::TABLE_INVOICE_PAYMENT_STATUS, "PaymentStatus"}
};

DB_Invoices::DB_Invoices(const std::string& _tableName) :
	IDBTable(_tableName)
{
	m_tableId = ecTableID::DB_INVOICES;
}

void DB_Invoices::onUpdate()
{

}

std::string DB_Invoices::createQuery(const QList<std::string>& _filterVal)
{
	// Make query
	QString queryStr = "";
	if (_filterVal.size())
	{
		queryStr = QString("SELECT * FROM %1 WHERE BookingID='%2'").arg(QString(m_tableName.c_str()))\
			.arg(QString(_filterVal.at(0).c_str()));
	}
	else
	{
		// No action
	}

	return queryStr.toStdString();
}

std::string DB_Invoices::createQueryInsert(QList<std::string> _insertVals)
{
	std::string queryColumns = "";
	std::string queryValues = "";

	int idx = 0;
	for (int i = (int)ecFieldIdInvoice::TABLE_INVOICE_BOOKING_ID; i <= (int)ecFieldIdInvoice::TABLE_INVOICE_PAYMENT_STATUS; i *= 2)
	{
		auto colIter = g_mInvoiceIndex.find(static_cast<ecFieldIdInvoice>(i));
		if (colIter == g_mInvoiceIndex.end())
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
std::string DB_Invoices::createQueryUpdate(QList<std::string> _updateVals, const int& _filterIdx, const std::string& _filterVal)
{
	QString sUpdateContent = "";
	std::string updateContent = "";
	QString queryStr = "";
	if (_filterIdx == DWORD_MAX)
	{
		queryStr = QString("UPDATE %1 SET %2='%3' WHERE BookingID='%4'").arg(m_tableName.c_str())\
			.arg(_updateVals.at(0).c_str())\
			.arg(_updateVals.at(1).c_str())\
			.arg(_filterVal.c_str());
	}
	else
	{
		int idx = 0;
		for (int i = (int)ecFieldIdInvoice::TABLE_INVOICE_INVOICE_ID; i <= (int)ecFieldIdInvoice::TABLE_INVOICE_PAYMENT_STATUS; i *= 2)
		{
			sUpdateContent.append(QString(" , %1='%2'").arg(g_mInvoiceIndex[(ecFieldIdInvoice)i].c_str()).arg(_updateVals.at(idx++).c_str()));
		}

		updateContent = sUpdateContent.toStdString().substr(5);
		queryStr = QString("UPDATE %1 SET %2 WHERE %3='%4'").arg(m_tableName.c_str())\
			.arg(updateContent.c_str())\
			.arg(g_mInvoiceIndex[(ecFieldIdInvoice)_filterIdx].c_str())\
			.arg(_filterVal.c_str());
	}


	return queryStr.toStdString();
}

std::string DB_Invoices::createQueryDelete(const int& _filterIdx, const std::string& _filterVal)
{
	QString condition = QString("%1='%2'").arg(g_mInvoiceIndex[(ecFieldIdInvoice)_filterIdx].c_str()).arg(_filterVal.c_str());

	QString queryStr = QString("DELETE FROM %1 WHERE %3").arg(m_tableName.c_str()).arg(condition);

	return queryStr.toStdString();
}

SCPS_Err DB_Invoices::query(const QString& _queryStr, CallBack_Muliple _callBack)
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

SCPS_Err DB_Invoices::queryNonCallBack(const QString& _queryStr)
{
	SCPS_Err err = Err_OK;

	// Insert to table
	QSqlQuery query(_queryStr);

	return err;
}