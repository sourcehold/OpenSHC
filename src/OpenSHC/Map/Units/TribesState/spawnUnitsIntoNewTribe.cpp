#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005233B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523030
        dword TribesState::spawnUnitsIntoNewTribe(undefined4 counter, int tribeType, int x, int y, int playerID,
            UnitType unitType, UnitType unitType2, int unitType1Count, int unitType2Count)
        {
            if (x <= 0 && y <= 0) {
                return 0;
            }
            int const tribeID = this->createTribe(playerID, 0);
            if (tribeID <= 0) {
                return 0;
            }
            this->tribes[tribeID].tribeType = (AITribeTypeShort)tribeType;
            this->tribes[tribeID].destinationIndex = (short)counter;
            this->tribes[tribeID].attackWave = (short)DAT_TroopValueState.attackInfo.inv_count;
            for (int i = 0; i < unitType1Count; ++i) {
                int const unitID = DAT_UnitsState.spawnUnit(playerID, playerID, x * 8, y * 8, 8, unitType);
                if (unitID != 0) {
                    this->addUnitToTribe(unitID, tribeID);
                    DAT_UnitsState.units[unitID].aiUnitBehaviourType = 0;
                }
            }
            for (int i = 0; i < unitType2Count; ++i) {
                int const unitID = DAT_UnitsState.spawnUnit(playerID, playerID, x * 8, y * 8, 8, unitType2);
                if (unitID != 0) {
                    this->addUnitToTribe(unitID, tribeID);
                    DAT_UnitsState.units[unitID].aiUnitBehaviourType = 0;
                }
            }
            this->tribes[tribeID].pendingScatterMove = 1;
            return tribeID;
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
