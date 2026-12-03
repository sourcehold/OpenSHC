#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::Instructions::UnitMatchSpeedEnum;

        /*
          Returns nothing: the value left in EAX is the quotient of the idiv on the early
          exit, the y coordinate or the path test's 0 at the end of the search, and the
          only caller (updateTribeCombatStanceBehavior, 0x52AC9A) ignores it.

          The candidate count is a variable, not a literal: with `% 40` MSVC emits a
          reciprocal multiply, while the original divides with `mov ecx, 0x28; idiv ecx`.

          Remaining gap (98.6%): MSVC turns the index into a pointer and ends the loop at
          `&field_0xcc4[40].y`, a relocation against our data, where the original has the
          plain address 0xb4df44. Writing that address as a literal matches, but it is
          only right while the data stays at the original address, so the index stays.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x0052A700
        void TribesState::moveTribeToIndexedNearbyTile(int tribeID)
        {
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int const x = DAT_UnitsState::instance.units[targetUnitID].x;
            int const y = DAT_UnitsState::instance.units[targetUnitID].y;
            int const someIndex = this->tribes[tribeID].someIndex;
            int count = 40;
            int index = someIndex % count;
            if (index <= 0) {
                index = 0;
            } else if (index >= count) {
                return;
            }
            do {
                uint const x1 = DAT_UnitSelectionDefinedData::instance.field_0xcc4[index].x + x;
                uint const y1 = DAT_UnitSelectionDefinedData::instance.field_0xcc4[index].y + y;
                if (x1 <= 399 && y1 <= 399
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y1 * 400 + x1] != 0) {
                    if (MACRO_CALL_MEMBER(Map::Units::TribesState_Func::isTribePathToDestinationClear, this)(
                            tribeID, x, y, x1, y1)) {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(
                            tribeID, x1, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                        return;
                    }
                }
                ++index;
            } while (index < count);
        }

    }
}
}
