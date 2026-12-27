#include "../TroopValueState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B490
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B110
        void TroopValueState::pruneStaleSupportPoints()
        {
            for (int slot = 1; slot < countof(DAT_TroopValueState.attackInfo.supportPointsArray) - 1; ++slot) {
                if (DAT_TroopValueState.attackInfo.supportPointsArray[slot].lastSeenCounter
                    != DAT_TroopValueState.attackInfo.attackStageCounter) {
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        sizeof(DAT_TroopValueState.attackInfo.supportPointsArray[slot]), 0,
                        &DAT_TroopValueState.attackInfo.supportPointsArray[slot]);
                } else {
                    if (DAT_TroopValueState.attackInfo.supportPointsArray[slot].tribeID != 0) {
                        int const tribeUID = DAT_TroopValueState.attackInfo.supportPointsArray[slot].tribeUID;
                        if (DAT_TribesState.tribeCorrespondsWithUID(
                                DAT_TroopValueState.attackInfo.supportPointsArray[slot].tribeID, tribeUID)
                            == FALSE) {
                            DAT_LowLevelMemory.fillMemory_ByteValue(
                                sizeof(DAT_TroopValueState.attackInfo.supportPointsArray[slot]), 0,
                                &DAT_TroopValueState.attackInfo.supportPointsArray[slot]);
                        }
                    }
                    if (DAT_TroopValueState.attackInfo.supportPointsArray[slot].claimCooldown > 0) {
                        DAT_TroopValueState.attackInfo.supportPointsArray[slot].claimCooldown--;
                    }
                }
            }
        }

    }
}
}
