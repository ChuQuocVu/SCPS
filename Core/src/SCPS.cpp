#include<SCPS.h>

namespace SCPS
{
    namespace Scene
    {
        bool action(const int& _actionID, const int& _arg1)
        {
            bool bRtn = false;
            ServiceBase* pServicePtr = g_pCreator->getServicePtr(ecServiceId::Scene);
            if (pServicePtr)
            {
                bRtn = pServicePtr->action(_actionID, _arg1);
            }
            else
            {
                LOG_ERROR("Service pointer is NULL or invalid!");
            }

            return bRtn;
        }
    }

    namespace Common
    {
        bool action(const int& _actionID, const ecServiceId& _serviceId, const int& _arg1)
        {
            bool bRtn = false;
            ServiceBase* pServicePtr = g_pCreator->getServicePtr(_serviceId);
            if (pServicePtr)
            {
                bRtn = pServicePtr->action(_actionID, _arg1);
            }
            else
            {
                LOG_ERROR("Service pointer is NULL or invalid!");
            }

            return bRtn;
        }
    }

    namespace Search
    {
        bool action(const int& _actionID, const int& _arg1)
        {
            bool bRtn = false;
            ServiceBase* pServicePtr = g_pCreator->getServicePtr(ecServiceId::Search);
            if (pServicePtr)
            {
                bRtn = pServicePtr->action(_actionID, _arg1);
            }
            else
            {
                LOG_ERROR("Service pointer is NULL or invalid!");
            }

            return bRtn;
        }
    }

    namespace Booking
    {
        bool action(const int& _actionID, const int& _arg1)
        {
            bool bRtn = false;
            ServiceBase* pServicePtr = g_pCreator->getServicePtr(ecServiceId::Booking);
            if (pServicePtr)
            {
                bRtn = pServicePtr->action(_actionID, _arg1);
            }
            else
            {
                LOG_ERROR("Service pointer is NULL or invalid!");
            }

            return bRtn;
        }
    }

}
