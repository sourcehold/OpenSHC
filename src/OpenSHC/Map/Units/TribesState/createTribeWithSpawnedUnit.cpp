#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523510
        // FUNCTION: STRONGHOLDCRUSADER 0x00523190
        int TribesState::createTribeWithSpawnedUnit(
            int someIndex, AITribeType tribeType, int x, int y, int playerID, UnitType unitType, int count)
        {
            if (x <= 0 && y <= 0) {
                return 0;
            }
            int const _tribeID = this->createTribe(playerID, 0);
            if (_tribeID <= 0) {
                return 0;
            }
            this->tribes[_tribeID].tribeType = tribeType;
            this->tribes[_tribeID].destinationIndex = someIndex;
            this->tribes[_tribeID].attackWave = DAT_TroopValueState.attackInfo.inv_count;
            DAT_PathFindingState.findLinkageBasedPathThroughFreeTiles(x, y, -1, -1, 2000, 0);
            DAT_PathFindingState.spawnUnitAndAddToTribe(playerID, playerID, count, unitType, _tribeID);
            this->tribes[_tribeID].pendingScatterMove = 1;
            return _tribeID;
        }

    }
}
}
