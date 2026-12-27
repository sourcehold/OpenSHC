#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B7A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B420
        BOOLEnum TroopValueState::placeSiegeTentOrTunnelAtSuitableLocationAndAssignEngineers(
            int tribeID, MappersEnum commandBuildingType, uint strategicDistance, UnitInstructionType instruction)
        {
            uint x;
            uint y;
            int const targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            dword targetTile = DAT_PathFindingState.findAppropriateLocationForSiegeTent(100,
                DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, tribeID, strategicDistance,
                DAT_TribesState.tribes[tribeID].owner);
            if (!targetTile) {
                targetTile = DAT_PathFindingState.findAppropriateLocationForSiegeTent(200,
                    DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, tribeID,
                    strategicDistance, DAT_TribesState.tribes[tribeID].owner);
                if (!targetTile) {
                    return FALSE;
                }
            }
            y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[targetTile];
            x = (targetTile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile) - 1;
            --y;
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (y > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (DAT_ViewportRenderState.validTiles[y * MC_MAP_XY_LIMIT + x] == 0) {
                DAT_TileMapState.buildingPlacementFail = TRUE;
                return FALSE;
            } else {
                if (DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x]
                    & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                        | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                        | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON | LogicHelpers::L_FARM_FIELD_HOP
                        | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)) {
                    DAT_TileMapState.buildingPlacementFail = TRUE;
                    return FALSE;
                }
                DAT_TileMapState.placeBuilding(DAT_TribesState.tribes[tribeID].owner, x, y, commandBuildingType, 3, 15);
                if (DAT_TileMapState.buildingPlacementFail) {
                    return FALSE;
                }
                int const buildingID = DAT_TileMapState.placedBuildingID;
                DAT_BuildingsState.buildings[buildingID].attackWave = DAT_TribesState.tribes[tribeID].attackWave;
                DAT_BuildingsState.buildings[buildingID].unknownSiegeTentRelated01 = 2;
                DAT_TribesState.giveTribeAnInstruction(
                    tribeID, instruction, buildingID, DAT_BuildingsState.buildings[buildingID].uid, 0);
                return TRUE;
            }
            DAT_TileMapState.buildingPlacementFail = TRUE;
            return FALSE;
        }

    }
}
}
