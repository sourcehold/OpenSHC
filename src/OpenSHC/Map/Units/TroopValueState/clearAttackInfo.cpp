#include "../TroopValueState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005184B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00518130
        void TroopValueState::clearAttackInfo()
        {
            DAT_LowLevelMemory.fillMemory_IntegerValue(
                sizeof(DAT_TroopValueState.attackInfo), 0, &DAT_TroopValueState.attackInfo);
            DAT_TroopValueState.attackInfo.nof_fpoints = 0;
            DAT_TroopValueState.attackInfo.aiTickPhase = 0;
            DAT_TroopValueState.attackInfo.pendingAttackWaveCount = 0;
            DAT_TroopValueState.attackInfo.currentSignpostIndex = 0;
            DAT_TroopValueState.attackInfo.tilemapOffset = 0;
            DAT_TroopValueState.attackInfo.inv_count = 1;
            DAT_TroopValueState.attackInfo.aiTroops = -1;
        }

    }
}
}
