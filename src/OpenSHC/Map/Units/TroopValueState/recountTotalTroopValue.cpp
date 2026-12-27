#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051FD40
        // FUNCTION: STRONGHOLDCRUSADER 0x0051F9C0
        void TroopValueState::recountTotalTroopValue()
        {
            for (int _player = 0; _player < countof(DAT_TroopValueState.attackInfo.playerTotalTroopValueArray);
                ++_player) {
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[_player] = 0;
            }
            for (int _unitID = 1; _unitID < DAT_UnitsState.maxUnitCount; ++_unitID) {
                if (DAT_UnitsState.units[_unitID].logicalState != Map::Units::ULS_INVISIBLE
                    && !DAT_UnitsState.units[_unitID].dying && DAT_UnitsState.units[_unitID].isSelectable_OR_matchTime
                    && DAT_UnitsState.units[_unitID].unitType != Map::Units::UT_E_ENGINEER
                    && DAT_UnitsState.units[_unitID].unitType != Map::Units::UT_TUNNELER
                    && DAT_UnitsState.units[_unitID].unitType != Map::Units::UT_E_LADDER) {
                    int const _playerID = DAT_UnitsState.units[_unitID].owner;
                    DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[_playerID]
                        += this->getValueOfTroopType((Map::Units::UnitType)DAT_UnitsState.units[_unitID].unitType);
                }
            }
        }

    }
}
}
