#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040E910
        // FUNCTION: STRONGHOLDCRUSADER 0x0040E900
        BOOLEnum BuildingsState::isEngineerNotAtAssignedWorkTile(int param_1, int param_2, int param_3)
        {
            int tileIndex;
            if (DAT_UnitsState.units[param_2].isHeatingOil != 0) {
                tileIndex = 0;
            } else if (DAT_UnitsState.units[param_2].resourceToDeposit != 0) {
                tileIndex = 15 - param_3;
            } else {
                tileIndex = param_3;
            }
            int const tile = this->buildings[param_1].tileRefs[tileIndex];
            int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            this->DAT_TempXOffset = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            this->DAT_TempYOffset = y;
            if (this->DAT_TempXOffset == DAT_UnitsState.units[param_2].x && y == DAT_UnitsState.units[param_2].y) {
                return FALSE;
            }
            return TRUE;
        }

    }
}
}
