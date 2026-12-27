#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00535AA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00535680
        uint UnitsState::getSelectedEngineerCarryingResource()
        {
            /* Does not dirty EDX. -TheRedDaemon */
            if (this->selectionContainsEngineersOnly()) {
                int _currentPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
                for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                    if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].dying) {
                        continue;
                    }
                    if (!this->units[DAT_CurrentUnitSlotID].isSelected) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].owner != _currentPlayerSlotID) {
                        break;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_E_ENGINEER
                        && DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                        return DAT_CurrentUnitSlotID;
                    }
                }
            }
            return 0;
        }

    }
}
}
