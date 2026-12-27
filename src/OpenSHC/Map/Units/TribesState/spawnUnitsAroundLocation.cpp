#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005235C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523240
        int TribesState::spawnUnitsAroundLocation(
            AITribeType tribeType, int aroundX, int aroundY, int playerID, UnitType unitType, int count)
        {
            if (aroundX <= 0 && aroundY <= 0) {
                return 0;
            }
            int const _tribeID = this->createTribe(playerID, 0);
            if (_tribeID <= 0) {
                return 0;
            }
            this->tribes[_tribeID].destinationIndex = 0;
            this->tribes[_tribeID].attackWave = 0;
            this->tribes[_tribeID].tribeType = tribeType;
            DAT_PathFindingState.findLinkageBasedPathThroughFreeTiles(aroundX, aroundY, -1, -1, 2000, 0);
            DAT_PathFindingState.spawnUnitAndAddToTribe(playerID, playerID, count, unitType, _tribeID);
            this->tribes[_tribeID].pendingScatterMove = 1;
            return _tribeID;
        }

    }
}
}
