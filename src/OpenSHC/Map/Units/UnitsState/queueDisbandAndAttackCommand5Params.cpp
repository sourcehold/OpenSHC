#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005371A0
        void UnitsState::queueDisbandAndAttackCommand5Params(
            int tribeID, UnitInstructionType instruction, int targetID, int targetUID, int instructionParamUnk)
        {
            DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = tribeID;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = instruction;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = targetID;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = targetUID;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = instructionParamUnk;
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                OpenSHC::Synchrony::GCT_DISBAND_AND_ATTACK_UNITS);
        }

    }
}
}
