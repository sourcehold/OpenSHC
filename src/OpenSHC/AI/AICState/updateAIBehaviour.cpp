#include "../AICState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/AI/AIRecruitUnitChoice.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D5770
    // FUNCTION: STRONGHOLDCRUSADER 0x004D53E0
    void AICState::updateAIBehaviour()
    {
        if (DAT_GameState.mapAndTime.dayTicks == 10)
            this->makeOutpostTribesAttack();

        // every AI gets its own tick of the day, week and month, so the work is spread out
        for (int playerID = 1; playerID < countof(DAT_GameState.playerDataArray); playerID++) {
            if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
                continue;
            if (DAT_GameState.playerDataArray[playerID].gameEndState != 0)
                continue;
            if (DAT_GameState.playerDataArray[playerID].lordKilledByPlayerID != 0)
                continue;
            int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;

            if (DAT_GameState.mapAndTime.dayTicks == playerID) {
                if (DAT_GameState.mapAndTime.skirmishNoRushTicks == 0) {
                    this->aiRecruitSortieRangedUnits(playerID);
                    this->aiRecruitSortieMeleeUnits(playerID);
                    this->aiRecruitUnits(playerID);
                    this->recruitHarrassingSiegeEngines(playerID);
                    this->aiAssignMoatDiggers(playerID);
                    this->aiCreateSiegeUnits(playerID);
                    this->aiRecruitEngineers(playerID);
                }
                this->aiBuyAndSellGoods(playerID);
                this->aiGiveRaidInstructions(playerID);
            }

            if (DAT_GameState.mapAndTime.weekTicks == playerID) {
                if (DAT_GameState.mapAndTime.skirmishNoRushTicks == 0)
                    this->aiRecruitEngineerForOilDuty(playerID);
                this->updateTribeLocations(playerID);
                this->updateAIPlayerState(playerID);
                this->aiUpdateTaxesAndRations(playerID);
                this->setFoodBuyPlan(playerID);

                // on the month tick the strength update happens below, with the nervousness handling enabled
                if (DAT_GameState.mapAndTime.monthTicks != playerID)
                    this->updateAIStrengthState(playerID, false);

                if (DAT_GameState.playerDataArray[playerID].aiRequestDelay != 0)
                    DAT_GameState.playerDataArray[playerID].aiRequestDelay--;
                if (DAT_GameState.playerDataArray[playerID].nervousBikCountdown != 0)
                    DAT_GameState.playerDataArray[playerID].nervousBikCountdown--;
                if (DAT_GameState.playerDataArray[playerID].anger2BikCooldown != 0)
                    DAT_GameState.playerDataArray[playerID].anger2BikCooldown--;
                if (DAT_GameState.playerDataArray[playerID].victory2BikCooldown != 0)
                    DAT_GameState.playerDataArray[playerID].victory2BikCooldown--;
                if (DAT_GameState.playerDataArray[playerID].nervous1BikCooldown != 0)
                    DAT_GameState.playerDataArray[playerID].nervous1BikCooldown--;
                if (DAT_GameState.playerDataArray[playerID].requestHelpBikCooldown != 0)
                    DAT_GameState.playerDataArray[playerID].requestHelpBikCooldown--;
            }

            if (DAT_GameState.mapAndTime.monthTicks == playerID) {
                DAT_TileMapState.countMoatsOwnedByEachPlayer();
                this->commandSortieRangedTribe(playerID);
                this->giveMoveCommandToSortieUnits(playerID);
                this->updateAIStrengthState(playerID, true);
                this->selectAttackTarget(playerID);

                if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState == OpenSHC::AI::AIRUC_RAIDING) {
                    DAT_GameState.playerDataArray[playerID].canStartSpending = TRUE;
                } else {
                    // only spend on recruiting while gold is above the AIC's threshold
                    DAT_GameState.playerDataArray[playerID].canStartSpending
                        = DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
                        > this->aics[aicIndex].recruitGoldThreshold;
                }
            }
        }
    }

}
}
