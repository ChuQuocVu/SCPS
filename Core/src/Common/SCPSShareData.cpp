#include<Common/SCPSShareData.h>

SharedData* SharedData::m_Instance = nullptr;

SharedData* SharedData::getInstance()
{
    if (!m_Instance)
    {
        m_Instance = new SharedData();
    }

    return m_Instance;
}
