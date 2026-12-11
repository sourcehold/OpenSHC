#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00536CC0
        void UnitsState::queueClickNavigateMenuOrEscape(undefined4 commandParam1)
        {
            DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = -2;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = commandParam1;
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                OpenSHC::Synchrony::GCT_ESCAPE);
        }

    }
}
}
