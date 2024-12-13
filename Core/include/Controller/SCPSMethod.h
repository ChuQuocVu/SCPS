#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>
#include<Interface/WidgetBase.h>

class SCPSMethod
{
public:
    struct MethodInfo
    {
        MethodInfo() :
            m_id(ecMethodId::None), m_objectName(""), m_keyword(""), m_arg1((int)DWORD_MAX), m_arg2((int)DWORD_MAX) {}

        void set(const ecMethodId& _id = ecMethodId::None, const std::string& _objectName = "", const std::string& _keyword = "", const int& _arg1 = (int)DWORD_MAX, const int& _arg2 = (int)DWORD_MAX)
        {
            m_id = _id;
            m_objectName = _objectName;
            m_keyword = _keyword;
            m_arg1 = _arg1;
            m_arg2 = _arg2;
        }

        void clear()
        {
            m_id = ecMethodId::None;
            m_objectName = "";
            m_keyword = "";
            m_arg1 = (int)DWORD_MAX;
            m_arg2 = (int)DWORD_MAX;
        }

        // Get information APIs
        SCPS_FORCE_INLINE ecMethodId getId() { return m_id; }
        SCPS_FORCE_INLINE std::string getObjectName() { return m_objectName; }
        SCPS_FORCE_INLINE std::string getKeyword() { return m_keyword; }
        SCPS_FORCE_INLINE int getArg1() { return m_arg1; }
        SCPS_FORCE_INLINE int getArg2() { return m_arg2; }

        // Opeator overloading
        MethodInfo& operator=(const MethodInfo& _methodInfo)
        {
            m_id = _methodInfo.m_id;
            m_objectName = _methodInfo.m_objectName;
            m_keyword = _methodInfo.m_keyword;
            m_arg1 = _methodInfo.m_arg1;
            m_arg2 = _methodInfo.m_arg2;
            return *this;
        }

        bool operator==(const MethodInfo& _methodInfo) const
        {
            return ((m_id == _methodInfo.m_id)
                    && (m_objectName == _methodInfo.m_objectName)
                    && (m_keyword == _methodInfo.m_keyword)
                    && (m_arg1 == _methodInfo.m_arg1)
                    && (m_arg2 == _methodInfo.m_arg2));
        }

        bool operator!=(const MethodInfo& _methodInfo) const
        {
            return ((m_id != _methodInfo.m_id)
                    || (m_objectName != _methodInfo.m_objectName)
                    || (m_keyword != _methodInfo.m_keyword)
                    || (m_arg1 != _methodInfo.m_arg1)
                    || (m_arg2 != _methodInfo.m_arg2));
        }

    private:
        ecMethodId m_id;
        std::string m_objectName;
        std::string m_keyword;
        int m_arg1;
        int m_arg2;
    };

    SCPSMethod() = default;
    virtual ~SCPSMethod() = default;
    virtual bool onInitialize();
    virtual void onFinalize();
    virtual void onUpdate();
    SCPS_FORCE_INLINE void onSceneChanged();

    bool runMethod(const ecMethodId& _methodId, WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1 = (int)DWORD_MAX, const int& _arg2 = (int)DWORD_MAX);

protected:
    bool runInternalMethod(const ecMethodId& _methodId,WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1 = (int)DWORD_MAX, const int& _arg2 = (int)DWORD_MAX);
    bool scene_method(const ecMethodId& _methodId,WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1 = (int)DWORD_MAX, const int& _arg2 = (int)DWORD_MAX);
    bool common_method(const ecMethodId& _methodId,WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1 = (int)DWORD_MAX, const int& _arg2 = (int)DWORD_MAX);
    bool booking_method(const ecMethodId& _methodId,WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1 = (int)DWORD_MAX, const int& _arg2 = (int)DWORD_MAX);

protected:
    MethodInfo m_prevMethodInfo;
    bool m_bSceneChanged;
};
