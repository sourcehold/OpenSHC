#include "../UnitsState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053EBB0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053E790
        void UnitsState::deleteUnit(uint unitID)
        {
            DAT_UnitsState.deselectUnit(unitID);
            DAT_UnitsState.clearOrDeselectUnitFromSelection(DAT_UnitsState.units[unitID].owner, unitID, 0);
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[this->units[unitID].owner] == -1
                && this->units[unitID].isStalked == 0) {
                DAT_PathFindingState.updateUnitDeathHeatmapIn3SpacesAroundTile(
                    this->units[unitID].x, this->units[unitID].y);
            }
            this->setupUnitSharingCurrentTilePosition(unitID);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->units[unitID]), 0, &this->units[unitID]);
        }

    }
}
}
