#include<SCPSControl/SceneControl.h>
#include<Common/SCPSDef.h>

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
