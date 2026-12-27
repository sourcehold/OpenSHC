#include "../TroopValueState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B610
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B290
        void TroopValueState::pruneStaleTentPoints()
        {
            // The original walks slots 1..1999 (end 0x17A52B4): the tent point table really has 2000 entries,
            // tentPointsValues is declared with only 216.
            for (int slot = 1; slot < countof(DAT_TroopValueState.attackInfo.tentPointsValues) - 1; ++slot) {
                if (DAT_TroopValueState.attackInfo.tentPointsValues[slot].lastSeenCounter
                    != DAT_TroopValueState.attackInfo.attackStageCounter) {
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        sizeof(DAT_TroopValueState.attackInfo.tentPointsValues[slot]), 0,
                        &DAT_TroopValueState.attackInfo.tentPointsValues[slot]);
                } else {
                    if (DAT_TroopValueState.attackInfo.tentPointsValues[slot].tribeID != 0) {
                        int const tribeUID = DAT_TroopValueState.attackInfo.tentPointsValues[slot].tribeUID;
                        if (DAT_TribesState.tribeCorrespondsWithUID(
                                DAT_TroopValueState.attackInfo.tentPointsValues[slot].tribeID, tribeUID)
                            == FALSE) {
                            DAT_LowLevelMemory.fillMemory_ByteValue(
                                sizeof(DAT_TroopValueState.attackInfo.tentPointsValues[slot]), 0,
                                &DAT_TroopValueState.attackInfo.tentPointsValues[slot]);
                        }
                    }
                    if (DAT_TroopValueState.attackInfo.tentPointsValues[slot].claimCooldown > 0) {
                        DAT_TroopValueState.attackInfo.tentPointsValues[slot].claimCooldown--;
                    }
                }
            }
        }

    }
}
}
