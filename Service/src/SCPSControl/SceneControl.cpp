#include<SCPSControl/SceneControl.h>
#include<Common/SCPSDef.h>
#include<Common/SCPSShareData.h>
#include<Component/SCPSTextField.h>

bool SceneControl::onInitialize()
{
	return true;
}

void SceneControl::onFinalize()
{

}

void SceneControl::testlog()
{
	LOG_INFO("Clicked on button: Sign-In");
}

bool SceneControl::signUp()
{
	bool bRtn = true;
	SharedData* pSharedData = SharedData::getInstance();

	// Get SignUp information from ShareData
	stSignUpInfo signUpInfo = pSharedData->getSignUpInfomation();

	// Check invalid status of signup info
	
	// Sync Label in Scene Verify with SignUp information

	// Notify change scene to Scene Verify
	return true;
}
