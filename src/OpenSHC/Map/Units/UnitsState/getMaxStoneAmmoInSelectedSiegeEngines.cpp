#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00536790
        // FUNCTION: STRONGHOLDCRUSADER 0x00536370
        int UnitsState::getMaxStoneAmmoInSelectedSiegeEngines()
        {
            int _currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
            int _maxStoneAmmunition = 0;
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
                if (this->units[DAT_CurrentUnitSlotID].owner != _currentPlayer) {
                    return 0;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType != OpenSHC::Map::Units::UT_S_CATAPULT
                    && this->units[DAT_CurrentUnitSlotID].unitType != OpenSHC::Map::Units::UT_S_TREBUCHET) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].stoneAmmunition > _maxStoneAmmunition) {
                    _maxStoneAmmunition = this->units[DAT_CurrentUnitSlotID].stoneAmmunition;
                }
            }
            return _maxStoneAmmunition;
        }

    }
}
}
