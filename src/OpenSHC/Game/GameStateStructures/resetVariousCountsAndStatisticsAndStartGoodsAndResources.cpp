#include "../GameStateStructures.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00456040
    // FUNCTION: STRONGHOLDCRUSADER 0x00455E10
    void GameStateStructures::resetVariousCountsAndStatisticsAndStartGoodsAndResources()
    {
        for (int playerID = 1; playerID < countof(this->playerDataArray); ++playerID) {
            this->playerDataArray[playerID].weeksWithoutFood = 0;
            this->playerDataArray[playerID].foodTypesCurrentlyEaten = 0;
            this->playerDataArray[playerID].largestPopularityChangeReason = 0;
            this->playerDataArray[playerID].foodStorageLevelLastLastMonth = 0;
            this->playerDataArray[playerID].foodStorageLevelLastMonth = 0;
            this->playerDataArray[playerID].vclock = PSCL_RESET;
            this->playerDataArray[playerID].someCount43 = 0;
            this->playerDataArray[playerID].popularity = this->mapAndTime.startingPopularity * 10;
            this->playerDataArray[playerID].storedPopularityPercent = this->playerDataArray[playerID].popularity;
            // the named copy gives the nervousBikCountdown store below the original's operand order
            int const popularity = this->playerDataArray[playerID].popularity;
            this->playerDataArray[playerID].popularityAtLastSpeech = (short)popularity;
            this->playerDataArray[playerID].taxesSetting = 3;
            this->playerDataArray[playerID].rationsSetting = 2;
            int const currentPlayerRations
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].rationsSetting;
            this->playerDataArray[playerID].rationsSetting2 = currentPlayerRations;
            this->playerDataArray[playerID].rationsSetting3 = currentPlayerRations;
            this->playerDataArray[playerID].goodsPopupType = 1;
            this->playerDataArray[playerID].isSafeFromEnemyTroops = 1;
            this->playerDataArray[playerID].goodsBannerScrollX = 0;
            this->playerDataArray[playerID].textYOffset = 60;
            this->playerDataArray[playerID].goodsDeliveryDelay = 0;
            this->playerDataArray[playerID].gameEndState = 0;
            this->playerDataArray[playerID].previousBlessedPeoplePercentage = 0;
            this->playerDataArray[playerID].popularityReligionBasedDiv25 = 0;
            this->playerDataArray[playerID].eventPlagueCountdown = 0;
            this->playerDataArray[playerID].eventLionsCountdown = 0;
            this->playerDataArray[playerID].eventBanditsCountdown = 0;
            this->playerDataArray[playerID].eventFireCountdown = 0;
            this->playerDataArray[playerID].eventMarriageCountdown = 0;
            this->playerDataArray[playerID].eventJesterCountdown = 0;
            this->playerDataArray[playerID].currentPlaguePenalty = 0;
            this->playerDataArray[playerID].currentLionsPenalty = 0;
            this->playerDataArray[playerID].currentBanditsPenalty = 0;
            this->playerDataArray[playerID].currentFirePenalty = 0;
            this->playerDataArray[playerID].currentMarriageBoost = 0;
            this->playerDataArray[playerID].currentJesterBoost = 0;
            this->playerDataArray[playerID].eventPlagueHealerActivity = 0;
            this->playerDataArray[playerID].keepEnclosementRelatedCountdown = 0;
            this->playerDataArray[playerID].defensesDamagedByPlayer = 0;
            for (int resourceType = 0; resourceType < countof(this->playerDataArray[playerID].startResources);
                ++resourceType) {
                this->playerDataArray[playerID].startResources[resourceType]
                    = this->mapAndTime.startGoods[resourceType];
            }
            OS::_memset(this->playerDataArray[playerID].snoozedBuildings, 0,
                sizeof(this->playerDataArray[playerID].snoozedBuildings));
            this->playerDataArray[playerID].troopsKilled = 0;
            this->playerDataArray[playerID].troopsLost = 0;
            this->playerDataArray[playerID].weightedLosses = 0;
            this->playerDataArray[playerID].isPopularityFallingAnnounced = 0;
            this->playerDataArray[playerID].isEmigrationAnnounced = 0;
            if (this->mapAndTime.editScenarioExtraOptions != 0) {
                this->playerDataArray[playerID].taxesSetting = this->mapAndTime.scenarioTaxesSetting;
                this->playerDataArray[playerID].rationsSetting = this->playerDataArray[playerID].rationsSetting3
                    = this->playerDataArray[playerID].rationsSetting2 = this->mapAndTime.scenarioRationsSetting;
                this->playerDataArray[playerID].currentResources[Resources::RT_GOLD] = this->mapAndTime.scenarioGold;
            }
            if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY) {
                int gameTypeMultiplier = 1;
                if (DAT_GameCore.gameMode_2 == GM_SKIRMISH_AND_MULTIPLAYER && DAT_GameCore.isSkirmishTrail == TRUE
                    && DAT_GameCore.currentTrailType == TT_EXTREME) {
                    gameTypeMultiplier = STGM_EXTREME_TRAIL;
                }
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                    this->playerDataArray[playerID].startResources[Resources::RT_GOLD]
                        = DAT_RenderingDefinedData2
                              .field_0x8[(DAT_GameSynchronyState.skirmishCurrentAdvantageBalance
                                             + DAT_GameSynchronyState.skirmishGameIntensityType * 5)
                                      * 2
                                  + 12]
                        * gameTypeMultiplier;
                } else if (DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                    this->playerDataArray[playerID].startResources[Resources::RT_GOLD]
                        = DAT_RenderingDefinedData2
                              .field_0x8[(DAT_GameSynchronyState.skirmishCurrentAdvantageBalance
                                             + DAT_GameSynchronyState.skirmishGameIntensityType * 5)
                                      * 2
                                  + 13]
                        * gameTypeMultiplier;
                }
            }
            DAT_GameState.mapAndTime.populationIndex = 0;
            this->playerDataArray[playerID].beforeLastMonthsGold
                = (short)this->playerDataArray[playerID].currentResources[Resources::RT_GOLD];
            this->playerDataArray[playerID].lastMonthsGold
                = (short)this->playerDataArray[playerID].currentResources[Resources::RT_GOLD];
            this->playerDataArray[playerID].aiHoldBackTicks = AIPT_HOLD_BACK_TICKS_START;
            for (int foodType = 0; foodType < countof(this->playerDataArray[playerID].isFoodTypeBanned); ++foodType) {
                this->playerDataArray[playerID].isFoodTypeBanned[foodType] = 0;
            }
            DAT_AICState.setCurrentAttackStrength(playerID);
            DAT_AICState.setCurrentAttackRaidParameter(playerID);
            DAT_GameState.playerDataArray[playerID].nervousBikCountdown = AIPT_NERVOUS_BIK_COUNTDOWN_START;
            this->playerDataArray[playerID].tacticalPowersBarLevel = 0;
            this->playerDataArray[playerID].goldDonation = 0;
        }
    }

} // namespace Game
} // namespace OpenSHC
