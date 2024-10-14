#pragma once
#include <SCPSScene/SCPSScene.h>
#include <SCPSStartUpScene.h>

class SCPSBaseScene;

class SCPS_API SCPSInitScene
{
public:
    SCPSBaseScene* InitScene(SCPSScene Scene);
    ~SCPSInitScene() = default;
};
