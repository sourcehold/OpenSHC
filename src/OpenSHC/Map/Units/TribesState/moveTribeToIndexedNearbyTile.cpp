#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        /*
          Returns nothing: the value left in EAX is the quotient of the idiv on the early
          exit, the y coordinate or the path test's 0 at the end of the search, and the
          only caller (updateTribeCombatStanceBehavior, 0x52AC9A) ignores it.

          The candidate count is a variable, not a literal: with `% 40` MSVC emits a
          reciprocal multiply, while the original divides with `mov ecx, 0x28; idiv ecx`.

          reccmp shows 98.6% only because of the loop end: MSVC turns the index into a
          pointer and ends the loop at `&field_0xcc4[40].y` (0xb4df44, 4 bytes past the
          struct), which reccmp names after the next global in ours and leaves unnamed in
          the original. The code is identical.
         */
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
                if (candidateX <= 399 && candidateY <= 399
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[candidateY * 400 + candidateX] != 0) {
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
