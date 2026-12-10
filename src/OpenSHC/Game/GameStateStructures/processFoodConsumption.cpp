#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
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
        if (DAT_GameCore::instance.gameMode_2 == GM_EDITOR) {
            return;
        }
        if (DAT_GameCore::instance.gameMode_2 == GM_SIEGE_THAT) {
            return;
        }
        if (DAT_GameCore::instance.gameMode_2 == GM_BUILDERUnk
            && DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
            return;
        }
        MACRO_CALL_MEMBER(GameStateStructures_Func::updateFoodTypesInStockForAllPlayers, this)();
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
            int clockSpeed = this->playerDataArray[playerID].currentPopulation * 3;
            this->playerDataArray[playerID].foodClockSpeed = clockSpeed;
            if (DAT_GameSynchronyState::instance.currentGameMode != GM_SOLITARY
                && MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::isAIPlayer, DAT_GameSynchronyState::ptr)(
                       playerID)
                    != FALSE) {
                // AI players eat at 60% speed
                this->playerDataArray[playerID].foodClockSpeed = (clockSpeed * 60) / 100;
            }
            switch (this->playerDataArray[playerID].rationsSetting) {
            case Player::Enums::RSE_NO_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed = 0;
                this->playerDataArray[playerID].foodTypesCurrentlyEaten = 0;
                break;
            case Player::Enums::RSE_SMALL_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed = this->playerDataArray[playerID].foodClockSpeed / 2;
                break;
            case Player::Enums::RSE_EXTRA_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed
                    = (this->playerDataArray[playerID].foodClockSpeed * 3) / 2;
                break;
            case Player::Enums::RSE_DOUBLE_RATIONS:
                this->playerDataArray[playerID].foodClockSpeed = this->playerDataArray[playerID].foodClockSpeed * 2;
            }
            if (this->playerDataArray[playerID].foodClockSpeed != 0) {
                this->playerDataArray[playerID].foodStorageLevel
                    = ((15000 / this->playerDataArray[playerID].foodClockSpeed)
                          * this->playerDataArray[playerID].totalFood)
                    / 800;
            }
            if (DAT_GameState::instance.mapAndTime.monthChanged != 0) {
                // the food storage level (stock in 800-tick steps), kept as a short like the two stored levels;
                // the warnings below fire when it drops to 1 or 0 and differs from two months ago
                short const leftover = this->playerDataArray[playerID].foodStorageLevel;
                this->playerDataArray[playerID].foodStorageLevelLastLastMonth
                    = this->playerDataArray[playerID].foodStorageLevelLastMonth;
                this->playerDataArray[playerID].foodStorageLevelLastMonth = leftover;
                if (playerID == DAT_GameSynchronyState::instance.currentPlayerSlotID
                    && DAT_GameState::instance.mapAndTime.singlePlayerHasKeepAndGranary != FALSE) {
                    if (this->playerDataArray[playerID].totalFood == 0) {
                        if (DAT_CounterFoodWarningInterval::instance == 0
                            && MACRO_CALL_MEMBER(
                                   Audio::MSS::SoundSystem_Func::shouldSoundXNotBePlaying, DAT_SoundSystemState::ptr)()
                                == FALSE) {
                            // "No food distributed this month"
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playWAVSFX, DAT_SFXState::ptr)(
                                s_food_warning4_wav_005a509c);
                        }
                        ++DAT_CounterFoodWarningInterval::instance;
                        if (DAT_CounterFoodWarningInterval::instance > 2) {
                            DAT_CounterFoodWarningInterval::instance = 0;
                        }
                    } else if (leftover < 2 && leftover != this->playerDataArray[playerID].foodStorageLevelLastLastMonth
                        && this->playerDataArray[playerID].rationsSetting != Player::Enums::RSE_NO_RATIONS) {
                        if (leftover == 1) {
                            if (MACRO_CALL_MEMBER(
                                    Audio::MSS::SoundSystem_Func::shouldSoundXNotBePlaying, DAT_SoundSystemState::ptr)()
                                == FALSE) {
                                // "Granary stocks are very low sire"
                                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playWAVSFX, DAT_SFXState::ptr)(
                                    s_food_warning2_wav_005a5088);
                            }
                        } else if (MACRO_CALL_MEMBER(Audio::MSS::SoundSystem_Func::shouldSoundXNotBePlaying,
                                       DAT_SoundSystemState::ptr)()
                            == FALSE) {
                            // "We are almost out of food sire"
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playWAVSFX, DAT_SFXState::ptr)(
                                s_food_warning3_wav_005a5074);
                        }
                    }
                }
            }
            this->playerDataArray[playerID].foodClock += this->playerDataArray[playerID].foodClockSpeed;
            // one food item is eaten each time the food clock passes 15000
            if (this->playerDataArray[playerID].foodClock > 15000) {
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
                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::processResourceLoss,
                            DAT_BuildingsState::ptr)(playerID, Resources::RT_BREAD, 1, 0);
                        break;
                    }
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext == Resources::FTE_CHEESE
                        && this->playerDataArray[playerID].cheeseCount > 0) {
                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::processResourceLoss,
                            DAT_BuildingsState::ptr)(playerID, Resources::RT_CHEESE, 1, 0);
                        break;
                    }
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext == Resources::FTE_MEAT
                        && this->playerDataArray[playerID].meatCount > 0) {
                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::processResourceLoss,
                            DAT_BuildingsState::ptr)(playerID, Resources::RT_MEAT, 1, 0);
                        break;
                    }
                    if (this->playerDataArray[playerID].foodTypeToBeEatenNext == Resources::FTE_APPLE
                        && this->playerDataArray[playerID].appleCount > 0) {
                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::processResourceLoss,
                            DAT_BuildingsState::ptr)(playerID, Resources::RT_APPLE, 1, 0);
                        break;
                    }
                }
            }
        }
    }

}
}
