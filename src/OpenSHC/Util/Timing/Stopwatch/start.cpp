#include "../Stopwatch.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Util {
    namespace Timing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046D0F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0046CED0
        void Stopwatch::start()
        {
            this->startTime_0x8 = timeGetTime();
            this->running_0x4 = TRUE;
        }

    }
}
}
