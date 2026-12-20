#include "../UnitsState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052EBD0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052E7B0
        void UnitsState::clearAllUnits()
        {
            this->unitCount = 0;
            this->blockedMoveCounter = 0;
            this->totalUnitsInSelection = 0;
            for (int i = 0; i < countof(this->unitCountOfSelection); ++i) {
                this->unitCountOfSelection[i] = 0;
            }
            for (int unitID = 0; unitID < countof(this->units); ++unitID) {
                DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Unit), 0, &this->units[unitID]);
            }
            this->maxUnitCount = OPENSHC_MAX_UNITS;
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.UnitLayer), 0, DAT_TileMapState.UnitLayer);
        }

    }
}
}
