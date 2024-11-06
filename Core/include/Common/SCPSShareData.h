#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

class WidgetBase;
class SCPS_API SharedData
{
public:
	~SharedData() = default;
	static SharedData* getInstance();

    ecSCPSScene getCurrentScene();
    void setCurrentScene(const ecSCPSScene&);

private:
    SharedData() = default;
	static SharedData* m_Instance;

    // Scene Control
    ecSCPSScene m_currentScene {ecSCPSScene::None};
};
