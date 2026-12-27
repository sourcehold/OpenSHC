#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537520
        // FUNCTION: STRONGHOLDCRUSADER 0x00537100
        void UnitsState::queueDisbandAndAttackCommand2Params(undefined4 commandParam0, undefined4 commandParam1)
        {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = commandParam0;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = commandParam1;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_DISBAND_AND_ATTACK_UNITS);
        }

    }
}
}
