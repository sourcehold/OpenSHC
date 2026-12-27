#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537490
        // FUNCTION: STRONGHOLDCRUSADER 0x00537070
        void UnitsState::giveTribeMoveInstructionHumans(
            int tribeID, uint x, uint y, int rallyBool, MatchSpeedInstructionEnum speedMatching)
        {
            DAT_TribesState.tribes[tribeID].freeUnitSpeeds = 0;
            if ((speedMatching & Instructions::MSIE_FREE_SPEEDS_FLAG) != 0) {
                speedMatching
                    = (Instructions::MatchSpeedInstructionEnum)(speedMatching & ~Instructions::MSIE_FREE_SPEEDS_FLAG);
                DAT_TribesState.tribes[tribeID].freeUnitSpeeds = 1;
            }
            DAT_TribesState.giveTribeMoveInstruction(tribeID, x, y, rallyBool, 1, (UnitMatchSpeedEnum)speedMatching);
        }

    }
}
}
