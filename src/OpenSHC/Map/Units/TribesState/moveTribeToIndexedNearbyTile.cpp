#include "../TribesState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x0052A700
        void TribesState::moveTribeToIndexedNearbyTile(int tribeID)
        {
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int const x = DAT_UnitsState::instance.units[targetUnitID].x;
            int const y = DAT_UnitsState::instance.units[targetUnitID].y;
            int const someIndex = this->tribes[tribeID].someIndex;
            int candidateCount = 40;
            int index = someIndex % candidateCount;
            if (index <= 0) {
                index = 0;
            } else if (index >= candidateCount) {
                return;
            }
            for (; index < candidateCount; ++index) {
                uint const candidateX = DAT_UnitSelectionDefinedData::instance.field_0xcc4[index].x + x;
                uint const candidateY = DAT_UnitSelectionDefinedData::instance.field_0xcc4[index].y + y;
                if (candidateX <= Map::MC_MAP_XY_LIMIT_INCLUSIVE && candidateY <= Map::MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState::instance
                            .DAT_BinaryTileMap400x400[candidateY * Map::MC_MAP_XY_LIMIT + candidateX]
                        != 0) {
                    if (MACRO_CALL_MEMBER(Map::Units::TribesState_Func::isTribePathToDestinationClear, this)(
                            tribeID, x, y, candidateX, candidateY)) {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(
                            tribeID, candidateX, candidateY, 0, 0, Map::Units::Instructions::UMSE_0);
                        return;
                    }
                }
            }
        }

    }
}
}
