#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005363F0
        // FUNCTION: STRONGHOLDCRUSADER 0x00535FD0
        void UnitsState::makeSelectionBasedOnShortcut(int section1099ID)
        {
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                    && !this->units[DAT_CurrentUnitSlotID].dying) {
                    this->units[DAT_CurrentUnitSlotID].isSelected = 0;
                }
            }
            this->totalUnitsInSelection = 0;
            for (int i = 0; i < countof(DAT_GameState.hotkeyTribes[section1099ID].units); ++i) {
                int _unitID = DAT_GameState.hotkeyTribes[section1099ID].units[i].id;
                if (_unitID == -1) {
                    continue;
                }
                if (this->units[_unitID].uid == DAT_GameState.hotkeyTribes[section1099ID].units[i].uid
                    && !this->units[_unitID].isHidden && this->units[_unitID].disappearFadeAlphaCountdown == 0) {
                    this->units[_unitID].isSelected = 1;
                    this->totalUnitsInSelection += 1;
                } else {
                    DAT_GameState.hotkeyTribes[section1099ID].units[i].id = -1;
                }
            }
            if (this->totalUnitsInSelection > 0) {
                this->createTribeFromSelectedUnits();
            }
        }

    }
}
}
