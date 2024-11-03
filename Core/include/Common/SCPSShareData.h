#pragma once
#include<pch.h>

class WidgetBase;
class SCPS_API SharedData
{
public:
	~SharedData() = default;
	static SharedData* getInstance();


private:
    SharedData() = default;
	static SharedData* m_Instance;
};
