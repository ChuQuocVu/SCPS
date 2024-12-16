#include <SCPSControl/SearchControl.h>
#include <CoS.h>

bool SearchControl::onInitialize()
{
	return true;
}

void SearchControl::onFinalize()
{

}

SCPS_Err SearchControl::searchAccountByPhone(const std::string& _phoneNumber)
{
	SCPS_Err err = Err_OK;
	
	// Set call back
	CallBack callBack = std::bind(&SearchControl::onUpdateQueryResult, this, std::placeholders::_1);
	// Perform Query
	err = CoS::DB::requestQuery(ecTableID::DB_ACCOUNT, static_cast<int>(ecFieldId::TABLE_ACCOUNT_ACCOUNT_ID), _phoneNumber, eCreateQueryType::QuerySeach, callBack);
	return err;
}

SCPS_Err SearchControl::updateNewAccount(const stSignUpInfo& _signUpInfo)
{
	SCPS_Err err = Err_OK;
	err = CoS::DB::requestQuery(ecTableID::DB_ACCOUNT,_signUpInfo);
	return err;
}

SCPS_Err SearchControl::UpdateNameToAccount(const std::string& _phoneNumber)
{
	SCPS_Err err = Err_OK;
	// Perform Query
	err = CoS::DB::requestQuery(ecTableID::DB_ACCOUNT, static_cast<int>(ecFieldId::TABLE_ACCOUNT_FULL_NAME), _phoneNumber, eCreateQueryType::QueryUpdateName, nullptr);
	return err;
}

SCPS_Err SearchControl::UpdatePassWordtoAccount(const std::string& _phoneNumber)
{
	SCPS_Err err = Err_OK;
	// Perform Query
	err = CoS::DB::requestQuery(ecTableID::DB_ACCOUNT, static_cast<int>(ecFieldId::TABLE_ACCOUNT_PASSWORD), _phoneNumber, eCreateQueryType::QueryUpdatePassWord, nullptr);
	return err;
}

void SearchControl::onUpdateQueryResult(QList<std::string> _queryResult)
{
	SharedData* pSharedData = SharedData::getInstance();

	stQueryAccountInfo accountInfo = pSharedData->getQueryAccountInfo();
	accountInfo.mAccountId = _queryResult.at(0);
	accountInfo.mPassWord = _queryResult.at(1);
	accountInfo.mFullName = _queryResult.at(2);
	accountInfo.mApproveStatus = _queryResult.at(5) == "1";

	// Update QueryAccountInfo
	pSharedData->setQueryAccountInfo(accountInfo);
}

SCPS_Err SearchControl::SearchOTPbyPhone(const std::string& _phoneNumber)
{
	SCPS_Err err = Err_OK;
	CallBack_Mulitple callBack = std::bind(&SearchControl::onUpdateOTPResult, this, std::placeholders::_1);
	// Perform Query
	QList<std::string> filterVals;
	filterVals.emplace_back(_phoneNumber);
	// Reqest to check if this car exist in DB before -> No need to callBack
	err = CoS::DB::requestQuery(ecTableID::DB_OTP, (int)ecFieldId::TABLE_OTP_ACCOUNT_ID, filterVals, eCreateQueryType::QuerySeach, callBack);
	return err;
}

void SearchControl::onUpdateOTPResult(std::vector<QList<std::string>> _otpCode)
{
	if (_otpCode.size())
	{
		std::string OtpGet = _otpCode.at(0).at(1);
		SharedData::getInstance()->setDBOTP(OtpGet);
	}
	else
	{
		LOG_ERROR("Otp code emty");
	}

}