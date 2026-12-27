#include "../UnitsState.func.hpp"

#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00536820
        // FUNCTION: STRONGHOLDCRUSADER 0x00536400
        undefined4 UnitsState::countSelectedCatapultsAndTrebuchets()
        {
            int _currentPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
            this->unitIDSelectedCatapultOrTrebuchet = 0;
            if (DAT_GameState.playerDataArray[_currentPlayerSlotID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                    .id
                <= 0) {
                return 0;
            }
            int _count = 0;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].dying) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].isSelected == 0) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].owner != _currentPlayerSlotID) {
                    return 0;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                    || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                    ++_count;
                    this->unitIDSelectedCatapultOrTrebuchet = DAT_CurrentUnitSlotID;
                }
            }
            if (_count == 1) {
                return 1;
            }
            if (_count > 1) {
                return 2;
            }
            return 0;
        }

    }
}
}
