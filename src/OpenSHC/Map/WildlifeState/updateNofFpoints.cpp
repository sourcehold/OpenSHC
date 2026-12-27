#include "../WildlifeState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/WildlifeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using Game::GameMode;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052E540
    // FUNCTION: STRONGHOLDCRUSADER 0x0052E120
    void WildlifeState::updateNofFpoints()
    {
        uint const signX
            = DAT_GameState.mapAndTime.signpostEntryData[DAT_TroopValueState.attackInfo.currentSignpostIndex].x;
        uint const signY
            = DAT_GameState.mapAndTime.signpostEntryData[DAT_TroopValueState.attackInfo.currentSignpostIndex].y;
        if (signX > MC_MAP_XY_LIMIT_MIN_1 || signY > MC_MAP_XY_LIMIT_MIN_1) {
            return;
        }
        if (DAT_ViewportRenderState.validTiles[signY * MC_MAP_XY_LIMIT + signX] == '\0') {
            return;
        }
        int const separateAreaID
            = (short)DAT_TileMapState
                  .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[signY].addXgetTile + signX];
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
            return;
        }
        this->floodFillCasDisFromSignpost();
        DAT_TroopValueState.attackInfo.nof_fpoints = 0;
        for (int i = 0; i < countof(DAT_TroopValueState.attackInfo.nof_fpointsArray); i++) {
            DAT_TroopValueState.attackInfo.nof_fpointsArray[i][3] = 0;
            DAT_TroopValueState.attackInfo.nof_fpointsArray[i][2] = 0;
            DAT_TroopValueState.attackInfo.nof_fpointsArray[i][1] = 0;
            DAT_TroopValueState.attackInfo.nof_fpointsArray[i][0] = 0;
        }
        for (int gridY = 0, y = MC_MAP_SECTOR_SIZE / 2; y < MC_MAP_XY_LIMIT + MC_MAP_SECTOR_SIZE / 2;
            y += MC_MAP_SECTOR_SIZE, gridY++) {
            // named outside the x loop: written inline, the map's address is folded into this induction variable
            int const rowIndex = y * MC_MAP_XY_LIMIT;
            for (int gridX = 0; gridX < countof(this->grid); gridX++) {
                int const x = gridX * MC_MAP_SECTOR_SIZE + MC_MAP_SECTOR_SIZE / 2;
                if (!this->grid[gridX][gridY].isAttackStagingCandidate || this->grid[gridX][gridY].firstMember <= 0) {
                    continue;
                }
                int const areaID
                    = (short)DAT_TileMapState
                          .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x];
                if (separateAreaID != areaID || x < 0 || x > MC_MAP_XY_LIMIT_MIN_1 || y < 0 || y > MC_MAP_XY_LIMIT_MIN_1
                    || DAT_ViewportRenderState.validTiles[rowIndex + x] == 0) {
                    continue;
                }
                DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][0]
                    = (short)x;
                DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][1]
                    = (short)y;
                DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][2] = 0;
                DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][3]
                    = (short)areaID;
                DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][4]
                    = (short)this->grid[gridX][gridY].averageHeight;
                DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][5]
                    = (short)this->grid[gridX][gridY].floodLevel;
                DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][6]
                    = (DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][5]
                          + STPS_FLOOD_LEVEL_OFFSET)
                        * STPS_FLOOD_LEVEL_WEIGHT
                    - DAT_TroopValueState.attackInfo.nof_fpointsArray[DAT_TroopValueState.attackInfo.nof_fpoints][4];
                DAT_TroopValueState.attackInfo.nof_fpoints++;
            }
        }
        BOOL swapped;
        do {
            swapped = FALSE;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.nof_fpoints - 1; i++) {
                if (DAT_TroopValueState.attackInfo.nof_fpointsArray[i + 1][6]
                    < DAT_TroopValueState.attackInfo.nof_fpointsArray[i][6]) {
                    swapped = TRUE;
                    DAT_LowLevelMemory.copyData(sizeof(DAT_TroopValueState.attackInfo.nof_fpointsArray[i]),
                        DAT_TroopValueState.attackInfo.nof_fpointsArray[i],
                        DAT_TroopValueState.attackInfo.nof_fpointsArrayCopy);
                    DAT_LowLevelMemory.copyData(sizeof(DAT_TroopValueState.attackInfo.nof_fpointsArray[i]),
                        DAT_TroopValueState.attackInfo.nof_fpointsArray[i + 1],
                        DAT_TroopValueState.attackInfo.nof_fpointsArray[i]);
                    DAT_LowLevelMemory.copyData(sizeof(DAT_TroopValueState.attackInfo.nof_fpointsArray[i]),
                        DAT_TroopValueState.attackInfo.nof_fpointsArrayCopy,
                        DAT_TroopValueState.attackInfo.nof_fpointsArray[i + 1]);
                }
            }
        } while (swapped);
    }

}
}
