#include "../TroopValueState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B2F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051AF70
        void TroopValueState::pruneStaleArcherPoints()
        {
            for (int slot = 1; slot < countof(DAT_TroopValueState.attackInfo.archerPointArray) - 1; ++slot) {
                if (DAT_TroopValueState.attackInfo.archerPointArray[slot].lastSeenCounter
                    != DAT_TroopValueState.attackInfo.attackStageCounter) {
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        sizeof(DAT_TroopValueState.attackInfo.archerPointArray[slot]), 0,
                        &DAT_TroopValueState.attackInfo.archerPointArray[slot]);
                } else {
                    if (DAT_TroopValueState.attackInfo.archerPointArray[slot].tribeID != 0) {
                        int const tribeUID = DAT_TroopValueState.attackInfo.archerPointArray[slot].tribeUID;
                        if (DAT_TribesState.tribeCorrespondsWithUID(
                                DAT_TroopValueState.attackInfo.archerPointArray[slot].tribeID, tribeUID)
                            == FALSE) {
                            DAT_LowLevelMemory.fillMemory_ByteValue(
                                sizeof(DAT_TroopValueState.attackInfo.archerPointArray[slot]), 0,
                                &DAT_TroopValueState.attackInfo.archerPointArray[slot]);
                        }
                    }
                    if (DAT_TroopValueState.attackInfo.archerPointArray[slot].claimCooldown > 0) {
                        DAT_TroopValueState.attackInfo.archerPointArray[slot].claimCooldown--;
                    }
                }
            }
        }

    }
}
}
