#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A88F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A8780
        int PathFindingState::findUnitPreferredOrientationBasedConnectedTile(int unitID, int tile)
        {
            int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(
                x, y, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y);
            int const orientation = DAT_DirectionAlgorithmState.orientation;
            int const area = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            for (int i = 0; i < 4; ++i) {
                // x and y as two locals: in one expression the sum is associated the other way
                int const candidateY
                    = DAT_ClimbLogicDefinedData.OrderedOrientationBasedCardinalDirectionList[orientation][i].y + y;
                int const candidateX
                    = DAT_ClimbLogicDefinedData.OrderedOrientationBasedCardinalDirectionList[orientation][i].x + x;
                int const candidate = DAT_ViewportRenderState.translationMatrix[candidateY].addXgetTile + candidateX;
                int const candidateArea = DAT_TileMapState.PathConnectionLayer[candidate];
                if (area == candidateArea
                    || DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                           DAT_UnitsState.units[unitID].owner, area, candidateArea, 0)
                        != 0) {
                    return candidate;
                }
            }
            return 0;
        }

    }
}
}
