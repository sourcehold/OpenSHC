#include "../mss.func.hpp"

// Mss32.h imports AIL_shutdown with __declspec(dllimport); mss32.lib's MSS_auto_cleanup, whose atexit function this
// is, calls it through the import thunk (jmp [__imp__AIL_shutdown@0]), so it is declared here without.
extern "C" void __stdcall AIL_shutdown();

namespace OpenSHC {
namespace Audio {
    namespace MSS {

#ifdef OPEN_SHC_EXE
#define NOPS_4 __asm nop __asm nop __asm nop __asm nop
        // naked: the original's object was built by Visual C++ 6, which fills a function up to 16 bytes with nops; the
        // runtime's code follows right behind them
        // clang-format off
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0057E590
        // FUNCTION: STRONGHOLDCRUSADER 0x0057E170
        __declspec(naked) void AIL_shutdown_proxy()
        {
            __asm jmp AIL_shutdown
            NOPS_4 NOPS_4
            __asm nop
            __asm nop
            __asm nop
        }
        // clang-format on
#undef NOPS_4
#else
        void AIL_shutdown_proxy() { AIL_shutdown(); }
#endif

    }
}
}
