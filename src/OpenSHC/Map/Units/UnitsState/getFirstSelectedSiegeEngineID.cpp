#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00536AB0
        // FUNCTION: STRONGHOLDCRUSADER 0x00536690
        uint UnitsState::getFirstSelectedSiegeEngineID()
        {
            int _currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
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
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                    return DAT_CurrentUnitSlotID;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                    return DAT_CurrentUnitSlotID;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                    return DAT_CurrentUnitSlotID;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_BALLISTA) {
                    return DAT_CurrentUnitSlotID;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA) {
                    return DAT_CurrentUnitSlotID;
                }
            }
            return 0;
        }

    }
}
}
