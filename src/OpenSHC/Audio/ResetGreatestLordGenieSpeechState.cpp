#include "../Audio.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentPlayerRanking.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLosses.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLossesHistory.hpp"
#include "OpenSHC/Globals/DAT_DestroyedBuildingsCountHistory.hpp"
#include "OpenSHC/Globals/DAT_IsKeepEnclosed.hpp"
#include "OpenSHC/Globals/DAT_KeepEnclosementCooldown.hpp"
#include "OpenSHC/Globals/DAT_TotalUnitValueLossesEnemyHistory.hpp"
#include "OpenSHC/Globals/DAT_UnitValueLossesPerEnemyPlayer.hpp"
#include "OpenSHC/Globals/DWORD_KeepEnclosementTimer.hpp"
#include "OpenSHC/Globals/DWORD_LatestPLayerStatusMessageTime.hpp"
#include "OpenSHC/Globals/Dat_UnitValueLossesHistoryPerEnemyPlayer.hpp"
#include "OpenSHC/Globals/INT_00b98484.hpp"
#include "OpenSHC/Globals/INT_00b98664.hpp"
#include "OpenSHC/Globals/INT_00b98698.hpp"

namespace OpenSHC {
namespace Audio {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A950
    // FUNCTION: STRONGHOLDCRUSADER 0x0044A720
    void ResetGreatestLordGenieSpeechState()
    {
        DAT_CurrentPlayerRanking = -1;
        INT_00b98698 = -1;
        INT_00b98484 = -1;
        DAT_IsKeepEnclosed = 0;

        unsigned int currentTime = timeGetTime();
        DWORD_KeepEnclosementTimer = currentTime;
        DWORD_LatestPLayerStatusMessageTime = currentTime;
        DAT_KeepEnclosementCooldown = currentTime;

        DAT_CurrentPlayerUnitLosses = 0;
        for (int i = 0; i < 9; i++) {
            DAT_UnitValueLossesPerEnemyPlayer[i] = 0;
        }
        memset(DAT_CurrentPlayerUnitLossesHistory, 0, sizeof(DAT_CurrentPlayerUnitLossesHistory));
        memset(DAT_TotalUnitValueLossesEnemyHistory, 0, sizeof(DAT_TotalUnitValueLossesEnemyHistory));
        OS::_memset(&Dat_UnitValueLossesHistoryPerEnemyPlayer, 0, sizeof(Dat_UnitValueLossesHistoryPerEnemyPlayer));

        INT_00b98664 = 1;

        memset(DAT_DestroyedBuildingsCountHistory, 0, sizeof(DAT_DestroyedBuildingsCountHistory));
    }

}
}
