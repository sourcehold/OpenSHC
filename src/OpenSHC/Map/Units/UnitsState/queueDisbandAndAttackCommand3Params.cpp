#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537550
        // FUNCTION: STRONGHOLDCRUSADER 0x00537130
        void UnitsState::queueDisbandAndAttackCommand3Params(int tribeID, UnitInstructionType instruction, int targetID)
        {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = tribeID;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = instruction;
            DAT_GameSynchronyState.DAT_GameCommandParam2 = targetID;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_DISBAND_AND_ATTACK_UNITS);
        }

    }
}
}
