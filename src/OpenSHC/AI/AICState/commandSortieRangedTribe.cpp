#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CDA00
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD7B0
    void AICState::commandSortieRangedTribe(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return;
        int const aicIndex = aiType - 1;

        if (DAT_GameState.playerDataArray[playerID].enemyEncounterCounter > 0)
            DAT_GameState.playerDataArray[playerID].enemyEncounterCounter--;
        if (DAT_GameState.playerDataArray[playerID].enemyEncounterCounter > ASRT_MAX_ENCOUNTER_COUNTER)
            DAT_GameState.playerDataArray[playerID].enemyEncounterCounter = ASRT_MAX_ENCOUNTER_COUNTER;

        int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[166];
        BOOLEnum keepEnclosed = DAT_GameState.checkKeepEnclosed(playerID);
        if (tribeID == 0)
            return;
        if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[166])
            return;

        if (DAT_TribesState.tribes[tribeID].size
            < DAT_GameState.playerDataArray[playerID].totalSortieRangedTroops - ASRT_REGATHER_MARGIN)
            this->gatherSortieRangedUnitsIntoTribe(playerID);

        if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0 && !keepEnclosed) {
            this->sendUnitsToKeep(tribeID, playerID);
        } else if (DAT_TribesState.tribes[tribeID].size >= this->aics[aicIndex].SortieUnitRangedMin) {
            if (DAT_GameState.playerDataArray[playerID].lastEnemyEncounterX <= 0
                || DAT_GameState.playerDataArray[playerID].lastEnemyEncounterY <= 0) {
                this->sendUnitsToKeep(tribeID, playerID);
            } else {
                DAT_TribesState.clearTribeUnitsMoveExclusionFlag(tribeID);
                DAT_TribesState.giveTribeMoveInstruction(tribeID,
                    DAT_GameState.playerDataArray[playerID].lastEnemyEncounterX,
                    DAT_GameState.playerDataArray[playerID].lastEnemyEncounterY, 0, 0,
                    OpenSHC::Map::Units::Instructions::UMSE_0);
            }
        }
        DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
    }
}
}
