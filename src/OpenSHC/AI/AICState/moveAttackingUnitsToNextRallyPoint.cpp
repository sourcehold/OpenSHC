#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3330
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2F80
    void AICState::moveAttackingUnitsToNextRallyPoint(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;

        for (int i = 0; i < 2; i++) {
            int const tribeID
                = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_BREACH_10_01 + i];
            if (tribeID == 0)
                continue;
            if (DAT_TribesState.tribes[tribeID].uid
                != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[i + OpenSHC::AI::Tribes::AITI_BREACH_10_01])
                continue;

            DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
            if (!DAT_TribesState.allUnitsReachedTheirDestination(tribeID))
                continue;

            DAT_TribesState.tribes[tribeID].behaviorTickCounter = 0;
            this->addRallyPointForTribe(tribeID);

            short const rallyPointCount = DAT_TribesState.tribes[tribeID].rallyPointCount;
            int rallyPointIndex = DAT_TribesState.tribes[tribeID].currentRallyPointIndex + 1;
            if (rallyPointIndex >= rallyPointCount)
                rallyPointIndex = 0;

            int const x = DAT_TribesState.tribes[tribeID].rallyPointArray[rallyPointIndex][0];
            int const y = DAT_TribesState.tribes[tribeID].rallyPointArray[rallyPointIndex][1];
            int const targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            DAT_TribesState.tribes[tribeID].currentRallyPointIndex = rallyPointIndex;

            if (rallyPointCount <= 0)
                continue;

            if (rallyPointCount <= 1) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, x, y);
                if (DAT_DirectionAlgorithmState.distanceHigh <= AARD_RALLY_POINT_REACHED)
                    continue;
            } else {
                if (DAT_UnitsState.units[targetUnitID].closestEnemyMicroDistance <= AARD_ENEMY_NEAR)
                    continue;
            }

            DAT_TribesState.giveTribeMoveInstruction(tribeID, x, y, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
        }
    }

}
}
