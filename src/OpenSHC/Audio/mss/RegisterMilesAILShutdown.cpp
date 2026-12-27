#include "../mss.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // AIL_shutdown_proxy.cpp; a function of its own object, which the linker takes from the library after this one
        void AIL_shutdown_proxy();

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0057E580
        // FUNCTION: STRONGHOLDCRUSADER 0x0057E160
        int RegisterMilesAILShutdown()
        {
            OS::_atexit(AIL_shutdown_proxy);
            return 0;
        }

    }
}
}
