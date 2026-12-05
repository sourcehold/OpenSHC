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
        using OpenSHC::Map::Navigation::Algorithms::XYPair;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A8780
        int PathFindingState::findUnitPreferredOrientationBasedConnectedTile(int unitID, int tile)
        {
            int _y = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            int _x = tile - DAT_ViewportRenderState::instance.translationMatrix[_y].addXgetTile;
            MACRO_CALL_MEMBER(
                OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::calculatePreferredRelativeOrientation,
                DAT_DirectionAlgorithmState::ptr)(
                _x, _y, DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y);
            int _area = DAT_TileMapState::instance.PathConnectionLayer[DAT_UnitsState::instance.units[unitID].tile];
            XYPair* _offset
                = DAT_ClimbLogicDefinedData::instance
                      .OrderedOrientationBasedCardinalDirectionList[DAT_DirectionAlgorithmState::instance.orientation];
            for (int _i = 0; _i < 4; ++_i, ++_offset) {
                int _candidate = DAT_ViewportRenderState::instance.translationMatrix[_offset->y + _y].addXgetTile
                    + _offset->x + _x;
                int _toArea = DAT_TileMapState::instance.PathConnectionLayer[_candidate];
                if (_area == _toArea
                    || MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                             calculateCanPlayerUnitsNavigateToAreaFromArea,
                           DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[unitID].owner, _area, _toArea, 0)
                        != 0) {
                    return _candidate;
                }
            }
            return 0;
        }

    }
}
}
