#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040E130
        // FUNCTION: STRONGHOLDCRUSADER 0x0040E120
        int BuildingsState::findFreeEngineerAssemblyTile(int playerID, int unitID)
        {
            int const laddermenCount = (short)DAT_GameState.playerDataArray[playerID].laddermenRallyCount;
            int index = (int)DAT_GameState.playerDataArray[playerID].engineersGuildRallyCount - laddermenCount;
            BOOLEnum isLadderman = FALSE;
            int assemblyIndex = 0;
            if (DAT_UnitsState.units[unitID].unitType == Units::UT_E_LADDER) {
                isLadderman = TRUE;
                assemblyIndex = 1;
                index = laddermenCount;
            }
            if (DAT_GameState.playerDataArray[playerID].specialBuildingAssemblyPoints[assemblyIndex].x != 0) {
                int const assemblyX
                    = DAT_GameState.playerDataArray[playerID].specialBuildingAssemblyPoints[assemblyIndex].x;
                int const assemblyY
                    = DAT_GameState.playerDataArray[playerID].specialBuildingAssemblyPoints[assemblyIndex].y;
                for (int i = index; i < 49; ++i) {
                    int const x = DAT_BuildingDefinedData.NearbyTileSearchOffsets[i].x + assemblyX;
                    int const y = DAT_BuildingDefinedData.NearbyTileSearchOffsets[i].y + assemblyY;
                    int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
                    int const occupantID = DAT_TileMapState.UnitLayer[tile];
                    if (occupantID != 0 && occupantID != unitID && DAT_UnitsState.units[unitID].stepProgress == 8) {
                        continue;
                    }
                    if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(playerID,
                            DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile],
                            DAT_TileMapState.PathConnectionLayer[tile], 0)
                        != 0) {
                        this->DAT_TempXOffset = x;
                        this->DAT_TempYOffset = y;
                        if (x == DAT_UnitsState.units[unitID].x && y == DAT_UnitsState.units[unitID].y) {
                            return 0;
                        }
                        return 1;
                    }
                }
                return 0;
            }
            for (int i = index; i < 25; ++i) {
                int x;
                int y;
                if (isLadderman) {
                    x = DAT_GameState.playerDataArray[playerID].engineersParadegroundLocations[24 - i].x;
                    y = DAT_GameState.playerDataArray[playerID].engineersParadegroundLocations[24 - i].y;
                } else {
                    x = DAT_GameState.playerDataArray[playerID].engineersParadegroundLocations[i].x;
                    y = DAT_GameState.playerDataArray[playerID].engineersParadegroundLocations[i].y;
                }
                if ((uint)x > 399 || (uint)y > 399 || DAT_ViewportRenderState.validTiles[y * 400 + x] == 0) {
                    continue;
                }
                int const occupantID
                    = DAT_TileMapState.UnitLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x];
                if (occupantID != 0 && occupantID != unitID && DAT_UnitsState.units[unitID].stepProgress == 8) {
                    continue;
                }
                this->DAT_TempXOffset = x;
                this->DAT_TempYOffset = y;
                if (x == DAT_UnitsState.units[unitID].x && y == DAT_UnitsState.units[unitID].y) {
                    return 0;
                }
                return 1;
            }
            return 0;
        }

    }
}
}
