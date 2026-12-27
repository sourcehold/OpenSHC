#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045BA60
    // FUNCTION: STRONGHOLDCRUSADER 0x0045B830
    void GameStateStructures::updatePopularity()
    {
        // the change of the category currently being applied, reused for every category
        int popularityChange = 0;
        if (this->mapAndTime.weekChanged == 0) {
            return;
        }
        this->recomputeReligionBonuses();
        for (int playerID = 1; playerID < 9; ++playerID) {
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id <= 0
                || this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id <= 0) {
                continue;
            }
            if (DAT_GameCore.gameMode_2 == GM_CUSTOM_MAP && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                this->playerDataArray[playerID].popularity
                    = DAT_GameSynchronyState.currentPlayerSlotID != 2 ? POPL_MAXIMUM : 0;
                continue;
            }
            if (this->playerDataArray[playerID].currentPopulation <= POPL_SMALL_POPULATION
                && this->playerDataArray[playerID].popularity < POPL_SMALL_POPULATION_LOW_POPULARITY) {
                // popularity is stored in hundredths of a percent
                this->playerDataArray[playerID].popularity = POPL_SMALL_POPULATION_POPULARITY;
                continue;
            }
            int currentGold = this->playerDataArray[playerID].currentResources[Resources::RT_GOLD];
            int worstChange = 0;
            int worstChangeReason = 0;
            this->playerDataArray[playerID].storedPopularityPercent = this->playerDataArray[playerID].popularity;
            if (this->playerDataArray[playerID].foodTypesInStock <= 0) {
                ++this->playerDataArray[playerID].weeksWithoutFood;
            } else {
                this->playerDataArray[playerID].weeksWithoutFood = 0;
            }
            if (this->playerDataArray[playerID].currentPopulation <= 0) {
                popularityChange = FPE_NO_POPULATION;
            } else if (this->playerDataArray[playerID].foodTypesInStock <= 0) {
                popularityChange = FPE_NO_FOOD;
            } else if (this->playerDataArray[playerID].rationsSetting == 0) {
                popularityChange = FPE_NO_RATIONS;
            } else if (this->playerDataArray[playerID].rationsSetting == 1) {
                popularityChange = FPE_SMALL_RATIONS;
            } else if (this->playerDataArray[playerID].rationsSetting == 2) {
                popularityChange = 0;
            } else if (this->playerDataArray[playerID].rationsSetting == 4) {
                popularityChange = FPE_DOUBLE_RATIONS;
            } else if (this->playerDataArray[playerID].rationsSetting == 3) {
                popularityChange = FPE_EXTRA_RATIONS;
            }
            if (this->playerDataArray[playerID].foodTypesCurrentlyEaten == 2) {
                popularityChange += FPE_TWO_FOOD_TYPES;
            } else if (this->playerDataArray[playerID].foodTypesCurrentlyEaten == 3) {
                popularityChange += FPE_THREE_FOOD_TYPES;
            } else if (this->playerDataArray[playerID].foodTypesCurrentlyEaten == 4) {
                popularityChange += FPE_FOUR_FOOD_TYPES;
            }
            // sets popularity
            this->playerDataArray[playerID].popularity += popularityChange;
            this->playerDataArray[playerID].popularityChangeBasedOnFood = popularityChange;
            if (popularityChange < 0) {
                worstChange = popularityChange;
                worstChangeReason = 1;
            }
            if (this->playerDataArray[playerID].crowding <= CPE_NOT_CROWDED_LIMIT) {
                popularityChange = 0;
            } else if (this->playerDataArray[playerID].crowding <= CPE_SLIGHTLY_CROWDED_LIMIT) {
                popularityChange = CPE_SLIGHTLY_CROWDED;
            } else if (this->playerDataArray[playerID].crowding <= CPE_CROWDED_LIMIT) {
                popularityChange = CPE_CROWDED;
            } else if (this->playerDataArray[playerID].crowding <= CPE_VERY_CROWDED_LIMIT) {
                popularityChange = CPE_VERY_CROWDED;
            } else if (this->playerDataArray[playerID].crowding <= CPE_OVERCROWDED_LIMIT) {
                popularityChange = CPE_OVERCROWDED;
            } else {
                popularityChange = CPE_EXTREMELY_OVERCROWDED;
            }
            this->playerDataArray[playerID].popularity += popularityChange;
            this->playerDataArray[playerID].popularityChangeBasedOnCrowding = popularityChange;
            if (popularityChange < worstChange) {
                worstChange = popularityChange;
                worstChangeReason = 2;
            }
            if (this->playerDataArray[playerID].taxesSetting < 3 && currentGold <= 0) {
                popularityChange = TXPE_UNPAID_BRIBE;
            } else if (this->playerDataArray[playerID].taxesSetting == 0) {
                popularityChange = TXPE_BRIBE_LEVEL_3;
            } else if (this->playerDataArray[playerID].taxesSetting == 1) {
                popularityChange = TXPE_BRIBE_LEVEL_2;
            } else if (this->playerDataArray[playerID].taxesSetting == 2) {
                popularityChange = TXPE_BRIBE_LEVEL_1;
            } else if (this->playerDataArray[playerID].taxesSetting == 3) {
                popularityChange = TXPE_NO_TAXES;
            } else if (this->playerDataArray[playerID].taxesSetting == 4) {
                popularityChange = TXPE_TAX_LEVEL_1;
            } else if (this->playerDataArray[playerID].taxesSetting == 5) {
                popularityChange = TXPE_TAX_LEVEL_2;
            } else if (this->playerDataArray[playerID].taxesSetting == 6) {
                popularityChange = TXPE_TAX_LEVEL_3;
            } else if (this->playerDataArray[playerID].taxesSetting == 7) {
                popularityChange = TXPE_TAX_LEVEL_4;
            } else if (this->playerDataArray[playerID].taxesSetting == 8) {
                popularityChange = TXPE_TAX_LEVEL_5;
            } else if (this->playerDataArray[playerID].taxesSetting == 9) {
                popularityChange = TXPE_TAX_LEVEL_6;
            } else if (this->playerDataArray[playerID].taxesSetting == 10) {
                popularityChange = TXPE_TAX_LEVEL_7;
            } else {
                popularityChange = TXPE_TAX_LEVEL_8;
            }
            this->playerDataArray[playerID].popularity += popularityChange;
            int const popularityAfterTax = this->playerDataArray[playerID].popularity;
            this->playerDataArray[playerID].popularityChangeBasedOnTax = popularityChange;
            if (popularityChange < worstChange) {
                worstChange = popularityChange;
                worstChangeReason = 4;
            }
            this->playerDataArray[playerID].field_0x2168 = 0;
            if (worstChange > 0) {
                worstChange = 0;
                worstChangeReason = 3;
            }
            popularityChange = this->playerDataArray[playerID].areCarnivalUnitsPresent ? EVPE_FAIR : 0;
            this->playerDataArray[playerID].popularity = popularityAfterTax + popularityChange;
            this->playerDataArray[playerID].popularityChangeBasedOnFair = popularityChange;
            if (popularityChange < worstChange) {
                worstChange = popularityChange;
                worstChangeReason = 5;
            }
            if (this->playerDataArray[playerID].blessedPeoplePercentage <= RLPE_NO_BONUS_LIMIT) {
                popularityChange = 0;
            } else if (this->playerDataArray[playerID].blessedPeoplePercentage <= RLPE_LEVEL_1_LIMIT) {
                popularityChange = RLPE_LEVEL_1;
            } else if (this->playerDataArray[playerID].blessedPeoplePercentage <= RLPE_LEVEL_2_LIMIT) {
                popularityChange = RLPE_LEVEL_2;
            } else if (this->playerDataArray[playerID].blessedPeoplePercentage <= RLPE_LEVEL_3_LIMIT) {
                popularityChange = RLPE_LEVEL_3;
            } else {
                popularityChange = RLPE_LEVEL_4;
            }
            if (DAT_GameState.playerDataArray[playerID].churchCount != 0) {
                popularityChange += RLPE_CHURCH;
            }
            if (DAT_GameState.playerDataArray[playerID].cathedralCount != 0) {
                popularityChange += RLPE_CATHEDRAL;
            }
            if (popularityChange < 0) {
                popularityChange = 0;
            }
            this->playerDataArray[playerID].popularity += popularityChange;
            this->playerDataArray[playerID].popularityReligionBasedDiv25 += popularityChange / 25;
            this->playerDataArray[playerID].popularityChangeBasedOnReligion = popularityChange;
            if (popularityChange < worstChange) {
                worstChange = popularityChange;
                worstChangeReason = 6;
            }
            this->playerDataArray[playerID].beerPercentage = this->computeAleCoverage(playerID);
            if (this->playerDataArray[playerID].beerPercentage < ALPE_LEVEL_1_MINIMUM) {
                popularityChange = 0;
            } else if (this->playerDataArray[playerID].beerPercentage < ALPE_LEVEL_2_MINIMUM) {
                popularityChange = ALPE_LEVEL_1;
            } else if (this->playerDataArray[playerID].beerPercentage < ALPE_LEVEL_3_MINIMUM) {
                popularityChange = ALPE_LEVEL_2;
            } else if (this->playerDataArray[playerID].beerPercentage < ALPE_LEVEL_4_MINIMUM) {
                popularityChange = ALPE_LEVEL_3;
            } else {
                popularityChange = ALPE_LEVEL_4;
            }
            this->playerDataArray[playerID].popularity += popularityChange;
            this->playerDataArray[playerID].popularityChangeAleBased = popularityChange;
            if (popularityChange < worstChange) {
                worstChange = popularityChange;
                worstChangeReason = 7;
            }
            if ((int)this->playerDataArray[playerID].fearFactorLevel >= 1) {
                popularityChange = this->playerDataArray[playerID].fearFactorLevel * FFPE_PER_LEVEL;
            } else if ((int)this->playerDataArray[playerID].fearFactorLevel <= -1) {
                popularityChange = this->playerDataArray[playerID].fearFactorLevel * FFPE_PER_LEVEL;
            } else {
                popularityChange = 0;
            }
            this->playerDataArray[playerID].popularity += popularityChange;
            this->playerDataArray[playerID].popularityChangeFearFactorBased = popularityChange;
            if (popularityChange < worstChange) {
                worstChangeReason = 8;
            }
            if (this->playerDataArray[playerID].eventPlagueCountdown != 0) {
                --this->playerDataArray[playerID].eventPlagueCountdown;
                if (this->playerDataArray[playerID].eventPlagueHealerActivity != 0) {
                    ++this->playerDataArray[playerID].eventPlagueHealerActivity;
                }
                int plaguePenalty;
                if (this->playerDataArray[playerID].eventPlagueHealerActivity <= 0) {
                    plaguePenalty = PLPE_NO_HEALERS;
                } else if (this->playerDataArray[playerID].eventPlagueHealerActivity <= PLPE_ACTIVITY_1_LIMIT) {
                    plaguePenalty = PLPE_ACTIVITY_1;
                } else if (this->playerDataArray[playerID].eventPlagueHealerActivity <= PLPE_ACTIVITY_2_LIMIT) {
                    plaguePenalty = PLPE_ACTIVITY_2;
                } else if (this->playerDataArray[playerID].eventPlagueHealerActivity <= PLPE_ACTIVITY_3_LIMIT) {
                    plaguePenalty = PLPE_ACTIVITY_3;
                } else if (this->playerDataArray[playerID].eventPlagueHealerActivity <= PLPE_ACTIVITY_4_LIMIT) {
                    plaguePenalty = PLPE_ACTIVITY_4;
                } else if (this->playerDataArray[playerID].eventPlagueHealerActivity <= PLPE_ACTIVITY_5_LIMIT) {
                    plaguePenalty = PLPE_ACTIVITY_5;
                } else {
                    plaguePenalty = 0;
                }
                this->playerDataArray[playerID].popularity += plaguePenalty;
                this->playerDataArray[playerID].currentPlaguePenalty = plaguePenalty;
            } else {
                this->playerDataArray[playerID].currentPlaguePenalty = 0;
                this->playerDataArray[playerID].eventPlagueHealerActivity = 0;
            }
            if (this->playerDataArray[playerID].eventLionsCountdown != 0) {
                --this->playerDataArray[playerID].eventLionsCountdown;
                this->playerDataArray[playerID].popularity -= EVPE_LIONS;
                this->playerDataArray[playerID].currentLionsPenalty = -EVPE_LIONS;
            } else {
                this->playerDataArray[playerID].currentLionsPenalty = 0;
            }
            if (this->playerDataArray[playerID].eventBanditsCountdown != 0) {
                --this->playerDataArray[playerID].eventBanditsCountdown;
                this->playerDataArray[playerID].popularity -= EVPE_BANDITS;
                this->playerDataArray[playerID].currentBanditsPenalty = -EVPE_BANDITS;
            } else {
                this->playerDataArray[playerID].currentBanditsPenalty = 0;
            }
            if (this->playerDataArray[playerID].eventFireCountdown != 0) {
                --this->playerDataArray[playerID].eventFireCountdown;
                this->playerDataArray[playerID].popularity -= EVPE_FIRE;
                this->playerDataArray[playerID].currentFirePenalty = -EVPE_FIRE;
            } else {
                this->playerDataArray[playerID].currentFirePenalty = 0;
            }
            if (this->playerDataArray[playerID].eventMarriageCountdown != 0) {
                --this->playerDataArray[playerID].eventMarriageCountdown;
                this->playerDataArray[playerID].popularity += EVPE_MARRIAGE;
                this->playerDataArray[playerID].currentMarriageBoost = EVPE_MARRIAGE;
            } else {
                this->playerDataArray[playerID].currentMarriageBoost = 0;
            }
            if (this->playerDataArray[playerID].eventJesterCountdown != 0) {
                --this->playerDataArray[playerID].eventJesterCountdown;
                this->playerDataArray[playerID].popularity += EVPE_JESTER;
                this->playerDataArray[playerID].currentJesterBoost = EVPE_JESTER;
            } else {
                this->playerDataArray[playerID].currentJesterBoost = 0;
            }
            this->playerDataArray[playerID].largestPopularityChangeReason = worstChangeReason;
            if (this->playerDataArray[playerID].popularity < 0) {
                this->playerDataArray[playerID].popularity = 0;
            }
            if (this->playerDataArray[playerID].popularity > POPL_MAXIMUM) {
                this->playerDataArray[playerID].popularity = POPL_MAXIMUM;
            }
            if (this->playerDataArray[playerID].storedPopularityPercent > this->playerDataArray[playerID].popularity) {
                if ((int)this->playerDataArray[playerID].popularityAtLastSpeech
                        > this->playerDataArray[playerID].popularity + 500
                    && this->playerDataArray[playerID].currentPopulation >= 4
                    && this->playerDataArray[playerID].isPopularityFallingAnnounced == 0) {
                    this->playerDataArray[playerID].isPopularityFallingAnnounced = 1;
                    this->playerDataArray[playerID].popularityAtLastSpeech = this->playerDataArray[playerID].popularity;
                    if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
                        && DAT_SoundSystemState.shouldSoundXNotBePlaying() == 0) {
                        DAT_SFXState.playSpeechSFX(Audio::SFX::SEID_POP_FALLING);
                    }
                }
            } else if (this->playerDataArray[playerID].storedPopularityPercent
                    < this->playerDataArray[playerID].popularity
                && (int)this->playerDataArray[playerID].popularityAtLastSpeech
                    < this->playerDataArray[playerID].popularity - 500
                && this->playerDataArray[playerID].currentPopulation >= 4
                && this->playerDataArray[playerID].isPopularityFallingAnnounced == 1) {
                this->playerDataArray[playerID].isPopularityFallingAnnounced = 0;
                this->playerDataArray[playerID].popularityAtLastSpeech = this->playerDataArray[playerID].popularity;
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_SoundSystemState.shouldSoundXNotBePlaying() == 0) {
                    DAT_SFXState.playSpeechSFX(Audio::SFX::SEID_POP_RISING);
                }
            }
        }
    }

}
}
