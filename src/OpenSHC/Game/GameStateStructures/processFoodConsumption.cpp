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
 * With playerDataArray[playerID] the compiler bases the loop on foodStorageLevel instead (it does so as soon as
 * both month-change stores are there), which shifts every displacement: 63.2%. The original developers are
 * unlikely to have written the pointer; on this branch the matching form is kept.
 */
#define PLAYER (*(Player::PlayerData*)((char*)foodClockSpeed - offsetof(Player::PlayerData, foodClockSpeed)))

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
        int playerID = 1;
        int* foodClockSpeed = &this->playerDataArray[1].foodClockSpeed;
        for (; playerID < countof(this->playerDataArray);
             ++playerID, foodClockSpeed += sizeof(Player::PlayerData) / sizeof(int)) {
            if (PLAYER.buildingEntryInfos[Player::Enums::BEIE_KEEP].id <= 0
                || PLAYER.buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id <= 0) {
                continue;
            }
            PLAYER.foodStorageLevel = -1;
            if (PLAYER.foodTypesInStock <= 0) {
                PLAYER.foodTypesCurrentlyEaten = 0;
                continue;
            }
            int clockSpeed = PLAYER.currentPopulation * FDC_CLOCK_SPEED_PER_PEASANT;
            PLAYER.foodClockSpeed = clockSpeed;
            if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY
                && DAT_GameSynchronyState.isAIPlayer(playerID) != FALSE) {
                // AI players eat slower
                PLAYER.foodClockSpeed = (clockSpeed * FDC_AI_SPEED_PERCENTAGE) / 100;
            }
            switch (PLAYER.rationsSetting) {
            case Player::Enums::RSE_NO_RATIONS:
                PLAYER.foodClockSpeed = 0;
                PLAYER.foodTypesCurrentlyEaten = 0;
                break;
            case Player::Enums::RSE_SMALL_RATIONS:
                PLAYER.foodClockSpeed /= FDC_SMALL_RATIONS_DIVISOR;
                break;
            case Player::Enums::RSE_EXTRA_RATIONS:
                PLAYER.foodClockSpeed
                    = (PLAYER.foodClockSpeed * FDC_EXTRA_RATIONS_NUMERATOR)
                    / FDC_EXTRA_RATIONS_DENOMINATOR;
                break;
            case Player::Enums::RSE_DOUBLE_RATIONS:
                PLAYER.foodClockSpeed *= FDC_DOUBLE_RATIONS_MULTIPLIER;
            }
            if (PLAYER.foodClockSpeed != 0) {
                PLAYER.foodStorageLevel
                    = ((FDC_CLOCK_PER_FOOD_ITEM / PLAYER.foodClockSpeed)
                          * PLAYER.totalFood)
                    / FDC_TICKS_PER_STORAGE_LEVEL;
            }
            if (DAT_GameState.mapAndTime.monthChanged != 0) {
                // the food storage level (the stock in storage level steps), kept as a short like the two stored
                // levels; the warnings below fire when it drops to 1 or 0 and differs from two months ago
                short const leftover = PLAYER.foodStorageLevel;
                PLAYER.foodStorageLevelLastLastMonth
                    = PLAYER.foodStorageLevelLastMonth;
                PLAYER.foodStorageLevelLastMonth = leftover;
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_GameState.mapAndTime.singlePlayerHasKeepAndGranary != FALSE) {
                    if (PLAYER.totalFood == 0) {
                        if (DAT_CounterFoodWarningInterval == 0
                            && DAT_SoundSystemState.shouldSoundXNotBePlaying() == FALSE) {
                            // "No food distributed this month"
                            DAT_SFXState.playWAVSFX(s_food_warning4_wav_005a509c);
                        }
                        ++DAT_CounterFoodWarningInterval;
                        if (DAT_CounterFoodWarningInterval > 2) {
                            DAT_CounterFoodWarningInterval = 0;
                        }
                    } else if (leftover < 2 && leftover != PLAYER.foodStorageLevelLastLastMonth
                        && PLAYER.rationsSetting != Player::Enums::RSE_NO_RATIONS) {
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
            PLAYER.foodClock += PLAYER.foodClockSpeed;
            // one food item is eaten each time the food clock passes FDC_CLOCK_PER_FOOD_ITEM
            if (PLAYER.foodClock > FDC_CLOCK_PER_FOOD_ITEM) {
                PLAYER.foodClock = 0;
                PLAYER.foodTypesCurrentlyEaten
                    = PLAYER.foodTypesInStock;
                for (;;) {
                    ++PLAYER.foodTypeToBeEatenNext;
                    if (PLAYER.foodTypeToBeEatenNext > Resources::FTE_APPLE) {
                        PLAYER.foodTypeToBeEatenNext = Resources::FTE_BREAD;
                    }
                    if (PLAYER.foodTypeToBeEatenNext == Resources::FTE_BREAD
                        && PLAYER.breadCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_BREAD, 1, 0);
                        break;
                    }
                    if (PLAYER.foodTypeToBeEatenNext == Resources::FTE_CHEESE
                        && PLAYER.cheeseCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_CHEESE, 1, 0);
                        break;
                    }
                    if (PLAYER.foodTypeToBeEatenNext == Resources::FTE_MEAT
                        && PLAYER.meatCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_MEAT, 1, 0);
                        break;
                    }
                    if (PLAYER.foodTypeToBeEatenNext == Resources::FTE_APPLE
                        && PLAYER.appleCount > 0) {
                        DAT_BuildingsState.processResourceLoss(playerID, Resources::RT_APPLE, 1, 0);
                        break;
                    }
                }
            }
        }
    }

}
}
