#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADER 0x004A8780
        int PathFindingState::findUnitPreferredOrientationBasedConnectedTile(int unitID, int tile)
        {
            int const y = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            int const x = tile - DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile;
            MACRO_CALL_MEMBER(
                OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::calculatePreferredRelativeOrientation,
                DAT_DirectionAlgorithmState::ptr)(
                x, y, DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y);
            int const orientation = DAT_DirectionAlgorithmState::instance.orientation;
            int const area
                = DAT_TileMapState::instance.PathConnectionLayer[DAT_UnitsState::instance.units[unitID].tile];
            for (int i = 0; i < 4; ++i) {
                // the candidate's x and y as two locals; written into one expression the sum is associated the other
                // way
                int const candidateY
                    = DAT_ClimbLogicDefinedData::instance.OrderedOrientationBasedCardinalDirectionList[orientation][i].y
                    + y;
                int const candidateX
                    = DAT_ClimbLogicDefinedData::instance.OrderedOrientationBasedCardinalDirectionList[orientation][i].x
                    + x;
                int const candidate
                    = DAT_ViewportRenderState::instance.translationMatrix[candidateY].addXgetTile + candidateX;
                int const candidateArea = DAT_TileMapState::instance.PathConnectionLayer[candidate];
                if (area == candidateArea
                    || MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                             calculateCanPlayerUnitsNavigateToAreaFromArea,
                           DAT_PathFindingState::ptr)(
                           DAT_UnitsState::instance.units[unitID].owner, area, candidateArea, 0)
                        != 0) {
                    return candidate;
                }
            }
            return 0;
        }

    }
}
}
