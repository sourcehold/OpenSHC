#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CF530
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF2E0
    void AICState::aiCommandTribe12AggressiveApproach(int playerID)
    {
        int tribeIndex = OpenSHC::AI::Tribes::AITI_BREACH_BASIC_02_01;
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;
        int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeIndex];
        if (tribeID == 0)
            return;
        if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[tribeIndex])
            return;
        int targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
        if (targetUnitID == 0)
            return;

        DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(
            DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, -1, -1, 10000, FALSE);
        DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;

        if (DAT_PathFindingState.findSearchedTileInCastleDistance40To45(
                DAT_GameState.playerDataArray[playerID].attackedPlayerID, AAAD_FIRST)) {
            DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_PathFindingState.ALG_ResultX,
                DAT_PathFindingState.ALG_ResultY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
        } else if (DAT_PathFindingState.findSearchedTileInCastleDistance40To45(
                       DAT_GameState.playerDataArray[playerID].attackedPlayerID, AAAD_SECOND)) {
            DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_PathFindingState.ALG_ResultX,
                DAT_PathFindingState.ALG_ResultY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
        } else if (DAT_PathFindingState.findSearchedTileInCastleDistance40To45(
                       DAT_GameState.playerDataArray[playerID].attackedPlayerID, AAAD_THIRD)) {
            DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_PathFindingState.ALG_ResultX,
                DAT_PathFindingState.ALG_ResultY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
        } else if (DAT_PathFindingState.findSearchedTileInCastleDistance40To45(
                       DAT_GameState.playerDataArray[playerID].attackedPlayerID, AAAD_LAST)) {
            DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_PathFindingState.ALG_ResultX,
                DAT_PathFindingState.ALG_ResultY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
        }
    }

}
}
