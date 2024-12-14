#include<Controller/SCPSMethod.h>

bool SCPSMethod::onInitialize()
{
    m_bSceneChanged = false;
    return true;
}

void SCPSMethod::onFinalize()
{
    // Do nothing at this time
}

void SCPSMethod::onUpdate()
{
    if (m_bSceneChanged)
    {
        m_bSceneChanged = false;
    }
}

void SCPSMethod::onSceneChanged()
{
    m_bSceneChanged = true;
}

bool SCPSMethod::runMethod(const ecMethodId& _methodId,WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2)
{
    // Get current method's information
    MethodInfo currentMethodInfo;
    currentMethodInfo.set(_methodId, _objectName, _keyword, _arg1, _arg2);
    bool bRtn = true;

    if (m_prevMethodInfo != currentMethodInfo)
    {
        m_prevMethodInfo = currentMethodInfo;
        bRtn = runInternalMethod(_methodId, _object, _objectName, _keyword, _arg1, _arg2);
        // Reset Previous method info to ready for new method (Can be the same if current method is finished)
        m_prevMethodInfo = MethodInfo();
    }
    else
    {
        LOG_WARNING ("MethodId is requested again with too short interval!");
        bRtn = false;
    }

    return bRtn;
}

bool SCPSMethod::runInternalMethod(const ecMethodId& _methodId,WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2)
{
    bool bRtn = true;

    // Run all methodId  in SCPS
    bRtn |= scene_method(_methodId, _object, _objectName, _keyword, _arg1, _arg2);
    bRtn |= common_method(_methodId, _object, _objectName, _keyword, _arg1, _arg2);
    bRtn |= booking_method(_methodId, _object, _objectName, _keyword, _arg1, _arg2);

    return bRtn;
}
