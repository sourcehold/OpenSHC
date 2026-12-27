#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CDB40
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD8F0
    void AICState::giveMoveCommandToSortieUnits(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return;

        int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[167];
        int const aicIndex = aiType - 1;
        if (tribeID == 0)
            return;
        if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[167])
            return;

        if (DAT_TribesState.tribes[tribeID].size < DAT_GameState.playerDataArray[playerID].totalSortieMeleeTroops - 1)
            this->syncBehaviourType7UnitTribes(playerID);

        int const targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
        bool sendToKeep = true;
        if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker <= 0) {
            if (DAT_TribesState.tribes[tribeID].size < this->aics[aicIndex].SortieUnitMeleeMin) {
                sendToKeep = false;
            } else {
                int const unitID = DAT_GameState.playerDataArray[playerID].lastEncounteredTroopUnitID;
                if (unitID != 0
                    && DAT_GameState.playerDataArray[playerID].lastEncounteredTroopUnitUID
                        == DAT_UnitsState.units[unitID].uid
                    && DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(playerID,
                           (short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[targetUnitID].tile],
                           (short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile], 0)
                        != 0) {
                    DAT_TribesState.clearTribeUnitsMoveExclusionFlag(tribeID);
                    DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_UnitsState.units[unitID].x,
                        DAT_UnitsState.units[unitID].y, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                    sendToKeep = false;
                }
            }
        }
        if (sendToKeep) {
            this->sendUnitsToKeep(tribeID, playerID);
        }
        DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
    }
}
}
