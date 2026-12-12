#include "../WildlifeState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052E120
    void WildlifeState::updateNofFpoints()
    {
        uint const signX = DAT_GameState::instance.mapAndTime
                               .signpostEntryData[DAT_TroopValueState::instance.attackInfo.field_0x469d4]
                               .x;
        uint const signY = DAT_GameState::instance.mapAndTime
                               .signpostEntryData[DAT_TroopValueState::instance.attackInfo.field_0x469d4]
                               .y;
        if (signX > MC_MAP_XY_LIMIT_MIN_1 || signY > MC_MAP_XY_LIMIT_MIN_1) {
            return;
        }
        if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[signY * MC_MAP_XY_LIMIT + signX] == 0) {
            return;
        }
        int const separateAreaID
            = (short)DAT_TileMapState::instance
                  .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[signY].addXgetTile + signX];
        if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY) {
            return;
        }
        MACRO_CALL_MEMBER(Map::WildlifeState_Func::floodFillCasDisFromSignpost, this)();
        DAT_TroopValueState::instance.attackInfo.nof_fpoints = 0;
        for (int i = 0; i < countof(DAT_TroopValueState::instance.attackInfo.nof_fpointsArray); i++) {
            DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i][3] = 0;
            DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i][2] = 0;
            DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i][1] = 0;
            DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i][0] = 0;
        }
        // one candidate point per grid sector, at the centre tile of the sector
        for (int gridY = 0, y = MC_MAP_SECTOR_SIZE / 2; y < MC_MAP_XY_LIMIT + MC_MAP_SECTOR_SIZE / 2;
            y += MC_MAP_SECTOR_SIZE, gridY++) {
            // named outside the x loop: written inline, the map's address is folded into this induction variable
            int const rowIndex = y * MC_MAP_XY_LIMIT;
            for (int gridX = 0; gridX < countof(this->grid); gridX++) {
                int const x = gridX * MC_MAP_SECTOR_SIZE + MC_MAP_SECTOR_SIZE / 2;
                if (!this->grid[gridX][gridY].field_0x6c || this->grid[gridX][gridY].firstMember <= 0) {
                    continue;
                }
                int const areaID
                    = (short)DAT_TileMapState::instance
                          .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x];
                if (separateAreaID != areaID || x < 0 || x > MC_MAP_XY_LIMIT_MIN_1 || y < 0 || y > MC_MAP_XY_LIMIT_MIN_1
                    || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[rowIndex + x] == 0) {
                    continue;
                }
                DAT_TroopValueState::instance.attackInfo
                    .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][0] = (short)x;
                DAT_TroopValueState::instance.attackInfo
                    .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][1] = (short)y;
                DAT_TroopValueState::instance.attackInfo
                    .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][2] = 0;
                DAT_TroopValueState::instance.attackInfo
                    .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][3] = (short)areaID;
                DAT_TroopValueState::instance.attackInfo
                    .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][4]
                    = (short)this->grid[gridX][gridY].field_0x70;
                DAT_TroopValueState::instance.attackInfo
                    .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][5]
                    = (short)this->grid[gridX][gridY].casDisRelated2;
                DAT_TroopValueState::instance.attackInfo
                    .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][6]
                    = (DAT_TroopValueState::instance.attackInfo
                              .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][5]
                          + 4)
                        * 50
                    - DAT_TroopValueState::instance.attackInfo
                          .nof_fpointsArray[DAT_TroopValueState::instance.attackInfo.nof_fpoints][4];
                ++DAT_TroopValueState::instance.attackInfo.nof_fpoints;
            }
        }
        // bubble sort by column 6
        for (BOOLEnum swapped = TRUE; swapped;) {
            swapped = FALSE;
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.nof_fpoints - 1; i++) {
                if (DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i + 1][6]
                    < DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i][6]) {
                    swapped = TRUE;
                    MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::copyData, DAT_LowLevelMemory::ptr)(
                        sizeof(DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i]),
                        DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i],
                        DAT_TroopValueState::instance.attackInfo.nof_fpointsArrayCopy);
                    MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::copyData, DAT_LowLevelMemory::ptr)(
                        sizeof(DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i]),
                        DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i + 1],
                        DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i]);
                    MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::copyData, DAT_LowLevelMemory::ptr)(
                        sizeof(DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i]),
                        DAT_TroopValueState::instance.attackInfo.nof_fpointsArrayCopy,
                        DAT_TroopValueState::instance.attackInfo.nof_fpointsArray[i + 1]);
                }
            }
        }
    }

}
}
