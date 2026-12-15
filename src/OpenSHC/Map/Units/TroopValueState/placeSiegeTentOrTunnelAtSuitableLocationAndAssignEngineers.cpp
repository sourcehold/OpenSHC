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

        // FUNCTION: STRONGHOLDCRUSADER 0x0051B420
        BOOLEnum TroopValueState::placeSiegeTentOrTunnelAtSuitableLocationAndAssignEngineers(
            int tribeID, MappersEnum commandBuildingType, uint strategicDistance, UnitInstructionType instruction)
        {
            uint x;
            uint y;
            int const targetUnitID = DAT_TribesState::instance.tribes[tribeID].selectionTargetUnitID;
            dword targetTile = MACRO_CALL_MEMBER(
                Map::Navigation::PathFindingState_Func::findAppropriateLocationForSiegeTent, DAT_PathFindingState::ptr)(
                100, DAT_UnitsState::instance.units[targetUnitID].x, DAT_UnitsState::instance.units[targetUnitID].y,
                tribeID, strategicDistance, DAT_TribesState::instance.tribes[tribeID].owner);
            if (!targetTile) {
                targetTile
                    = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findAppropriateLocationForSiegeTent,
                        DAT_PathFindingState::ptr)(200, DAT_UnitsState::instance.units[targetUnitID].x,
                        DAT_UnitsState::instance.units[targetUnitID].y, tribeID, strategicDistance,
                        DAT_TribesState::instance.tribes[tribeID].owner);
                if (!targetTile) {
                    return FALSE;
                }
            }
            y = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[targetTile];
            x = (targetTile - DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile) - 1;
            --y;
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (y > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                DAT_TileMapState::instance.buildingPlacementFail = TRUE;
                return FALSE;
            } else {
                if (DAT_TileMapState::instance
                        .LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x]
                    & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                        | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                        | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_FARM_FIELD_HOP
                        | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)) {
                    DAT_TileMapState::instance.buildingPlacementFail = TRUE;
                    return FALSE;
                }
                MACRO_CALL_MEMBER(Map::TileMapState_Func::placeBuilding, DAT_TileMapState::ptr)(
                    DAT_TribesState::instance.tribes[tribeID].owner, x, y, commandBuildingType, 3, 15);
                if (DAT_TileMapState::instance.buildingPlacementFail) {
                    return FALSE;
                }
                int const buildingID = DAT_TileMapState::instance.placedBuildingID;
                DAT_BuildingsState::instance.buildings[buildingID].attackWave
                    = DAT_TribesState::instance.tribes[tribeID].attackWave;
                DAT_BuildingsState::instance.buildings[buildingID].unknownSiegeTentRelated01 = 2;
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, DAT_TribesState::ptr)(
                    tribeID, instruction, buildingID, DAT_BuildingsState::instance.buildings[buildingID].uid, 0);
                return TRUE;
            }
            DAT_TileMapState::instance.buildingPlacementFail = TRUE;
            return FALSE;
        }

    }
}
}
