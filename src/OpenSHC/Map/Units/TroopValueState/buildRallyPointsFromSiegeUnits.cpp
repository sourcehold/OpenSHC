#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00519A10
        // FUNCTION: STRONGHOLDCRUSADER 0x00519690
        void TroopValueState::buildRallyPointsFromSiegeUnits(int tribeID)
        {
            DAT_TribesState.tribes[tribeID].rallyPointCount = 0;
            for (int siegeTribeID = 1; siegeTribeID < countof(DAT_TribesState.tribes); ++siegeTribeID) {
                if (!DAT_TribesState.tribes[siegeTribeID].tribeState) {
                    continue;
                }
                BOOLEnum const fullIDIsMinus1
                    = DAT_GameState.isNonHumanPlayer(DAT_TribesState.tribes[siegeTribeID].owner);
                if (!fullIDIsMinus1) {
                    continue;
                }
                if (DAT_TribesState.tribes[siegeTribeID].tribeType != AI::Tribes::AITT_CATAPULT
                    && DAT_TribesState.tribes[siegeTribeID].tribeType != AI::Tribes::AITT_TREBUCHET) {
                    continue;
                }
                int const unitID = DAT_TribesState.tribes[siegeTribeID].selectionTargetUnitID;
                if (DAT_UnitsState.units[unitID].stoneAmmunition <= 0) {
                    continue;
                }
                DAT_PathFindingState.computeNextRallyPointDestination(
                    -1, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y);
                DAT_TribesState.tribes[tribeID].rallyPointArray[DAT_TribesState.tribes[tribeID].rallyPointCount][0]
                    = DAT_PathFindingState.ALG_ResultX;
                DAT_TribesState.tribes[tribeID].rallyPointArray[DAT_TribesState.tribes[tribeID].rallyPointCount][1]
                    = DAT_PathFindingState.ALG_ResultY;
                ++DAT_TribesState.tribes[tribeID].rallyPointCount;
            }
            if (DAT_TribesState.tribes[tribeID].currentRallyPointIndex < 0) {
                DAT_TribesState.tribes[tribeID].currentRallyPointIndex = 0;
            }
            if (DAT_TribesState.tribes[tribeID].currentRallyPointIndex
                >= DAT_TribesState.tribes[tribeID].rallyPointCount) {
                DAT_TribesState.tribes[tribeID].currentRallyPointIndex = 0;
            }
        }

    }
}
}
