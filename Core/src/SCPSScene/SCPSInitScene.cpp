#include <SCPSScene/SCPSInitScene.h>
#include <SCPSScene/SCPSScene.h>

SCPSBaseScene* SCPSInitScene::InitScene(SCPSScene Scene)
{
	switch (Scene)
	{
		case SCPSScene::StartUpScene:
			return new SCPSStartUpScene();
		case SCPSScene::SignUpScene:
			return new SCPSSSignUpScene();
		default:
			return nullptr;

	}
}
