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

        using AI::Tribes::AITribeType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00519B10
        // FUNCTION: STRONGHOLDCRUSADER 0x00519790
        void TroopValueState::setRallyPointForLaddermenTribe(int laddermenTribeID)
        {
            int laddermenTribeCount = 0;
            for (int tribeID = 1; tribeID < countof(DAT_TribesState.tribes); ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState != 0) {
                    if (DAT_GameState.isNonHumanPlayer(DAT_TribesState.tribes[tribeID].owner)
                        && DAT_TribesState.tribes[tribeID].tribeType == AI::Tribes::AITT_LADDERMEN) {
                        ++laddermenTribeCount;
                        if (laddermenTribeCount
                            == DAT_TribesState.tribes[laddermenTribeID].behaviorAssignmentIndex + 1) {
                            int const _unitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
                            DAT_PathFindingState.computeNextRallyPointDestination(
                                -1, DAT_UnitsState.units[_unitID].x, DAT_UnitsState.units[_unitID].y);
                            short const _rallyPointY = DAT_PathFindingState.ALG_ResultY;
                            DAT_TribesState.tribes[laddermenTribeID].rallyPointArray[0][0]
                                = DAT_PathFindingState.ALG_ResultX;
                            DAT_TribesState.tribes[laddermenTribeID].rallyPointArray[0][1] = _rallyPointY;
                            return;
                        }
                    }
                }
            }
        }

    }
}
}
