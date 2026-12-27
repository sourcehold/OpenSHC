#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051FCD0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051F950
        void TroopValueState::processSpottedEnemyTiles()
        {
            for (int i = 0; i < countof(DAT_TroopValueState.attackInfo.spottedEnemyTiles); ++i) {
                int const tile = DAT_TroopValueState.attackInfo.spottedEnemyTiles[i].tile;
                if (tile <= 0) {
                    continue;
                }
                if (MC_MAP_TILES_COUNT <= tile) {
                    DAT_TroopValueState.attackInfo.spottedEnemyTiles[i].tile = 0;
                }
                if (DAT_TroopValueState.attackInfo.spottedEnemyTiles[i].value == SETL_COUNTDOWN) {
                    BOOLEnum const shouldLightPitch = this->shouldLightPitchBasedOnTroopValue(tile,
                        DAT_TroopValueState.attackInfo.defendingPlayerID,
                        DAT_TroopValueState.attackInfo.attackingPlayerID);
                    if (shouldLightPitch) {
                        this->giveLightPitchInstructionToUnitClosestToPitch(tile);
                    }
                    DAT_TroopValueState.attackInfo.spottedEnemyTiles[i].value = SETL_COUNTDOWN - 1;
                } else {
                    int const countdown = DAT_TroopValueState.attackInfo.spottedEnemyTiles[i].value - 1;
                    DAT_TroopValueState.attackInfo.spottedEnemyTiles[i].value = countdown;
                    if (countdown <= 0) {
                        DAT_TroopValueState.attackInfo.spottedEnemyTiles[i].tile = 0;
                    }
                }
            }
        }

    }
}
}
