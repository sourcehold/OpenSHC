#include "../Timing.func.hpp"

#include "OpenSHC/Globals/DAT_HasNoQueryPerformanceFrequency.hpp"
#include "OpenSHC/Globals/DAT_PerformanceCounterFrequency.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"
#include "OpenSHC/Globals/FLOAT_Between1and0dot2.hpp"
#include "OpenSHC/Globals/TIME_PreviousQuery.hpp"
#include "OpenSHC/Globals/TIME_QueryMargin.hpp"

namespace OpenSHC {
namespace Util {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046D130
    // FUNCTION: STRONGHOLDCRUSADER 0x0046CF10
    void Timing::TicksStartCounter()
    {
        if (!QueryPerformanceFrequency(&DAT_PerformanceCounterFrequency)) {
            DAT_HasNoQueryPerformanceFrequency = TRUE;
            TIME_QueryMargin = 16;
            TIME_PreviousQuery = timeGetTime();
            FLOAT_Between1and0dot2 = 1.0;
            FLOAT_Between1And5 = 1.0;
            return;
        }
        TIME_QueryMargin = DAT_PerformanceCounterFrequency.LowPart / 60;
        DAT_HasNoQueryPerformanceFrequency = FALSE;
        QueryPerformanceCounter(&DAT_PerformanceCounterFrequency);
        TIME_PreviousQuery = DAT_PerformanceCounterFrequency.LowPart;
        FLOAT_Between1and0dot2 = 1.0;
        FLOAT_Between1And5 = 1.0;
    }

}
}
