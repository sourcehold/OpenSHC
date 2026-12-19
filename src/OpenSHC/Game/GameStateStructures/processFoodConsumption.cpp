#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Player/Enums/RationsSettingEnum.hpp"
#include "OpenSHC/Game/Resources/FoodTypeEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CounterFoodWarningInterval.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Game {

    /**
     * The original walks a pointer to foodClockSpeed and reaches every other PlayerData field by its distance from it.
     * This form matches 100% (proven with this file on /GL next to updateFoodTypesInStockForAllPlayers):
     *
     *   #define PLAYER_FIELD(type, field)
     *       (*(type*)((char*)foodClockSpeed + offsetof(PlayerData, field) - offsetof(PlayerData, foodClockSpeed)))
     *
     *   int playerID = 1;
     *   int* foodClockSpeed = &this->playerDataArray[1].foodClockSpeed;
     *   for (; playerID < 9; ++playerID, foodClockSpeed += sizeof(PlayerData) / sizeof(int)) {
     *       if (PLAYER_FIELD(int, buildingEntryInfos[Player::Enums::BEIE_KEEP].id) <= 0 ...
     *
     * The original developers are unlikely to have written that, so the function indexes playerDataArray[playerID]
     * instead. MSVC then bases the loop on another field, which shifts every displacement and costs the match.
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x00458AD0
    void GameStateStructures::processFoodConsumption()
    {
        if (DAT_GameCore.gameMode_2 == GM_EDITOR) {
            return;
        }
        if (DAT_GameCore.gameMode_2 == GM_SIEGE_THAT) {
            return;
        }
        if (DAT_GameCore.gameMode_2 == GM_CUSTOM_MAP && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
            return;
        }
        this->updateFoodTypesInStockForAllPlayers();
        for (int playerID = 1; playerID < countof(this->playerDataArray); ++playerID) {
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id <= 0
                || this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id <= 0) {
                continue;
            }
            this->playerDataArray[playerID].foodStorageLevel = -1;
            if (this->playerDataArray[playerID].foodTypesInStock <= 0) {
                this->playerDataArray[playerID].foodTypesCurrentlyEaten = 0;
                continue;
            }
            int clockSpeed = this->playerDataArray[playerID].currentPopulation * FDC_CLOCK_SPEED_PER_PEASANT;
            this->playerDataArray[playerID].foodClockSpeed = clockSpeed;
            if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY
                && DAT_GameSynchronyState.isAIPlayer(playerID) != FALSE) {
                // AI players eat slower
                this->playerDataArray[playerID].foodClockSpeed = (clockSpeed * FDC_AI_SPEED_PERCENTAGE) / 100;
            }
            switch (this->playerDataArray[playerID].rationsSetting) {
            case Player::Enums::RSE_NO_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed = 0;
                this->playerDataArray[playerID].foodTypesCurrentlyEaten = 0;
                break;
            case Player::Enums::RSE_SMALL_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed /= FDC_SMALL_RATIONS_DIVISOR;
                break;
            case Player::Enums::RSE_EXTRA_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed
                    = (this->playerDataArray[playerID].foodClockSpeed * FDC_EXTRA_RATIONS_NUMERATOR)
                    / FDC_EXTRA_RATIONS_DENOMINATOR;
                break;
            case Player::Enums::RSE_DOUBLE_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed *= FDC_DOUBLE_RATIONS_MULTIPLIER;
            }
            if (this->playerDataArray[playerID].foodClockSpeed != 0) {
                this->playerDataArray[playerID].foodStorageLevel
                    = ((FDC_CLOCK_PER_FOOD_ITEM / this->playerDataArray[playerID].foodClockSpeed)
                          * this->playerDataArray[playerID].totalFood)
                    / FDC_TICKS_PER_STORAGE_LEVEL;
            }
            if (DAT_GameState.mapAndTime.monthChanged != 0) {
                // the food storage level (the stock in storage level steps), kept as a short like the two stored
                // levels; the warnings below fire when it drops to 1 or 0 and differs from two months ago
                short const leftover = this->playerDataArray[playerID].foodStorageLevel;
                this->playerDataArray[playerID].foodStorageLevelLastLastMonth
                    = this->playerDataArray[playerID].foodStorageLevelLastMonth;
                this->playerDataArray[playerID].foodStorageLevelLastMonth = leftover;
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_GameState.mapAndTime.singlePlayerHasKeepAndGranary != FALSE) {
                    if (this->playerDataArray[playerID].totalFood == 0) {
                        if (DAT_CounterFoodWarningInterval == 0
                            && DAT_SoundSystemState.shouldSoundXNotBePlaying() == FALSE) {
                            // "No food distributed this month"
                            DAT_SFXState.playWAVSFX(s_food_warning4_wav_005a509c);
                        }
                        ++DAT_CounterFoodWarningInterval;
                        if (DAT_CounterFoodWarningInterval > 2) {
                            DAT_CounterFoodWarningInterval = 0;
                        }
                    } else if (leftover < 2 && leftover != this->playerDataArray[playerID].foodStorageLevelLastLastMonth
                        && this->playerDataArray[playerID].rationsSetting != Player::Enums::RSE_NO_RATIONS) {
                        if (leftover == 1) {
                            if (DAT_SoundSystemState.shouldSoundXNotBePlaying() == FALSE) {
                                // "Granary stocks are very low sire"
                                DAT_SFXState.playWAVSFX(s_food_warning2_wav_005a5088);
                            }
                        } else if (DAT_SoundSystemState.shouldSoundXNotBePlaying() == FALSE) {
                            // "We are almost out of food sire"
                            DAT_SFXState.playWAVSFX(s_food_warning3_wav_005a5074);
                        }
                    }
                }
            }
            this->playerDataArray[playerID].foodClock += this->playerDataArray[playerID].foodClockSpeed;
            // one food item is eaten each time the food clock passes FDC_CLOCK_PER_FOOD_ITEM
            if (this->playerDataArray[playerID].foodClock > FDC_CLOCK_PER_FOOD_ITEM) {
                this->playerDataArray[playerID].foodClock = 0;
                this->playerDataArray[playerID].foodTypesCurrentlyEaten
                    = this->playerDataArray[playerID].foodTypesInStock;
                for (;;) {
                    ++this->playerDataArray[playerID].foodTypeToBeEatenNext;
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext > Resources::FTE_APPLE) {
                        this->playerDataArray[playerID].foodTypeToBeEatenNext = Resources::FTE_BREAD;
                    }
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext == Resources::FTE_BREAD
                        && this->playerDataArray[playerID].breadCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_BREAD, 1, 0);
                        break;
                    }
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext == Resources::FTE_CHEESE
                        && this->playerDataArray[playerID].cheeseCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_CHEESE, 1, 0);
                        break;
                    }
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext == Resources::FTE_MEAT
                        && this->playerDataArray[playerID].meatCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_MEAT, 1, 0);
                        break;
                    }
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext == Resources::FTE_APPLE
                        && this->playerDataArray[playerID].appleCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_APPLE, 1, 0);
                        break;
                    }
                }
            }
        }
    }

}
}
