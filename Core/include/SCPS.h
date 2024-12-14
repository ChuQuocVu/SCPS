#pragma once
#include<pch.h>
#include<SceneService.h>
#include<Common/SCPSDef.h>
#include<Factory/Creator.h>

namespace SCPS
{
    namespace Scene
    {
        bool action(const int& _actionID, const int& _arg1 = -1);
    }

    namespace Common
    {
        bool action(const int& _actionID, const ecServiceId&, const int& _arg1 = -1);
    }

    namespace Search
    {
        bool action(const int& _actionID, const int& _arg1 = -1);
    }

    namespace Booking
    {
        bool action(const int& _actionID, const int& _arg1 = -1);
    }
}
