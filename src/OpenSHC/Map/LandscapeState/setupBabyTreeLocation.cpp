#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LandscapeStateConstants.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3190
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2E00
    BOOLEnum LandscapeState::setupBabyTreeLocation(uint treeID, int treeType, uint x, uint y)
    {
        int direction = (byte)SEC_RNG.currentNumber2 & 7;
        int climbValueUnk = 3;
        if (treeID & 1) {
            climbValueUnk = 4;
        }
        DAT_PathFindingState.ALG_ResultTile = 0;
        DAT_PathFindingState.ALG_ResultY = 0;
        DAT_PathFindingState.ALG_ResultX = 0;
        bool const onMap = DAT_ViewportRenderState.xyAreValid(x, y);
        if (!onMap) {
            return FALSE;
        }
        int const height = DAT_TileMapState.HeightLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x];
        for (int i = 0; i < 8; ++i) {
            uint const babyX = DAT_OrganismDefinedData.TreeSpreadOffsets[direction].x + x;
            uint const babyY = DAT_OrganismDefinedData.TreeSpreadOffsets[direction].y + y;
            direction += 1;
            if (direction >= 8) {
                direction = 0;
            }
            if (!DAT_ViewportRenderState.xyAreValid(babyX, babyY)) {
                continue;
            }
            int const tile = DAT_ViewportRenderState.translationMatrix[babyY].addXgetTile + babyX;
            int const logic2 = DAT_TileMapState.Logic2Layer[tile];
            if (DAT_TileMapState.OrganismLayer[tile] != 0) {
                continue;
            }
            if (DAT_TileMapState.LogicLayer[tile]
                & (LogicHelpers::L_SEA | LogicHelpers::L_PLAIN1_AND_FARM | LogicHelpers::L_BORDER
                    | LogicHelpers::L_BORDER_EDGE | LogicHelpers::L_ROCKY | LogicHelpers::L_WALL_OR_GATEHOUSE
                    | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE_VARIATION | LogicHelpers::L_BOULDERS
                    | LogicHelpers::L_PEBBLES | LogicHelpers::L_IRON | LogicHelpers::L_RIVER | LogicHelpers::L_FORD
                    | LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_MARSH | LogicHelpers::L_MOAT)) {
                continue;
            }
            if (DAT_TileMapState.UnitLayer[tile] != 0) {
                continue;
            }
            if (DAT_TileMapState.BuildingLayer[tile] != 0) {
                continue;
            }
            if (treeType == 1) {
                if (logic2 & 0x90) {
                    continue;
                }
            } else if (!(logic2 & 0x90)) {
                continue;
            }
            int const babyHeight = DAT_TileMapState.HeightLayer[tile];
            if (babyHeight > height + TSDH_MAX_HEIGHT_DIFFERENCE || babyHeight < height - TSDH_MAX_HEIGHT_DIFFERENCE) {
                continue;
            }
            if (DAT_PathFindingState.setupBabyTreeLocationInfo(climbValueUnk, treeType, babyX, babyY)) {
                DAT_PathFindingState.ALG_ResultTile = tile;
                DAT_PathFindingState.ALG_ResultX = babyX;
                DAT_PathFindingState.ALG_ResultY = babyY;
                return TRUE;
            }
        }
        return FALSE;
    }

}
}
