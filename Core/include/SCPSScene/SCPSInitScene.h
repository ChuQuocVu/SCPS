#pragma once
#include <SCPSScene/SCPSScene.h>
#include <SCPSStartUpScene.h>
#include <SCPSSignUpScene.h>

class SCPSBaseScene;

class SCPS_API SCPSInitScene
{
public:
    SCPSBaseScene* InitScene(SCPSScene Scene);
    ~SCPSInitScene() = default;
};
