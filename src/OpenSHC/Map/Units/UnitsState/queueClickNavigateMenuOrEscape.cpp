#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005370E0
        // FUNCTION: STRONGHOLDCRUSADER 0x00536CC0
        void UnitsState::queueClickNavigateMenuOrEscape(undefined4 commandParam1)
        {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = -2;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = commandParam1;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ESCAPE);
        }

    }
}
}
