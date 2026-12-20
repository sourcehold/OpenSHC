#include "../mss.func.hpp"

// Mss32.h imports AIL_shutdown with __declspec(dllimport); mss32.lib's MSS_auto_cleanup, whose atexit function this
// is, calls it through the import thunk (jmp [__imp__AIL_shutdown@0]), so it is declared here without.
extern "C" void __stdcall AIL_shutdown();

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0057E170
        void AIL_shutdown_proxy() { AIL_shutdown(); }

    }
}
}
