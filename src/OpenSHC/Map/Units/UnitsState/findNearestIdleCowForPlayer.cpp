#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537E20
        // FUNCTION: STRONGHOLDCRUSADER 0x00537A00
        int UnitsState::findNearestIdleCowForPlayer(int playerID, int x, int y)
        {
            int _bestDistance = 10000;
            int _bestUnitID = 0;
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[unitID].dying) {
                    continue;
                }
                if (this->units[unitID].owner != playerID) {
                    continue;
                }
                if (this->units[unitID].unitType != OpenSHC::Map::Units::UT_COW) {
                    continue;
                }
                if (this->units[unitID].state.cow != OpenSHC::Map::Units::States::USCW_GRAZING) {
                    continue;
                }
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    x, y, this->units[unitID].x, this->units[unitID].y);
                if (DAT_DirectionAlgorithmState.distanceHigh < _bestDistance) {
                    _bestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    _bestUnitID = unitID;
                }
            }
            return _bestUnitID;
        }

    }
}
}
