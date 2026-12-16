#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TroopDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADER 0x0045B4A0
    void GameStateStructures::processPeasantSpawnAndDespawnCycle()
    {
        // handle peasant (de)spawning
        if (DAT_GameCore.gameMode_2 == GM_BUILDERUnk && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
            return;
        }
        for (int playerID = 1; playerID < countof(this->playerDataArray); ++playerID) {
            if (this->playerDataArray[playerID].lordKilledByPlayerID != 0) {
                continue;
            }
            if (this->playerDataArray[playerID].playerDeathRelated != 0
                && DAT_GameSynchronyState.currentGameMode == GM_SOLITARY) {
                continue;
            }
            if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY) {
                this->playerDataArray[playerID].vclockIncrement
                    = DAT_TroopDefinedData
                          .PeasantSpawnClockIncrementSkirmish[this->playerDataArray[playerID].popularity / 500];
            } else {
                if (this->playerDataArray[playerID].currentPopulation > 100) {
                    this->playerDataArray[playerID].vclockIncrement
                        = DAT_TroopDefinedData.PeasantSpawnClockIncrementSolitaryPopMoreThan100
                              [this->playerDataArray[playerID].popularity / 500];
                } else {
                    this->playerDataArray[playerID].vclockIncrement
                        = DAT_TroopDefinedData.PeasantSpawnClockIncrementSolitaryPopLessThan101
                              [this->playerDataArray[playerID].popularity / 500];
                }
            }
            this->playerDataArray[playerID].vclock += this->playerDataArray[playerID].vclockIncrement;
            if (this->playerDataArray[playerID].vclock >= 4000) {
                this->playerDataArray[playerID].vclock = 4000;
            } else if (this->playerDataArray[playerID].vclock < 0) {
                this->playerDataArray[playerID].vclock = 0;
            }
            if (this->playerDataArray[playerID].vclockIncrement == 0) {
                this->playerDataArray[playerID].vclock = 2000;
            }
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id <= 0) {
                continue;
            }
            int campgroundID = this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id;
            if (campgroundID <= 0) {
                continue;
            }
            if (this->playerDataArray[playerID].vclock >= 4000) {
                if (this->playerDataArray[playerID].currentPopulation < this->playerDataArray[playerID].populationCap
                    && this->playerDataArray[playerID].availablePeasantsOrHousedPeasants < 24) {
                    // the population cap is not reached and fewer than 24 peasants wait at the campfire
                    int x = this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].xEntry;
                    int y = this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].yEntry;
                    this->playerDataArray[playerID].vclock = 2000;
                    int peasantUnitID = DAT_UnitsState.spawnUnit(playerID, playerID, x * 8, y * 8,
                        DAT_BuildingsState.buildings[campgroundID].terrainHeightUnk, Map::Units::UT_PEASANT);
                    if (peasantUnitID != 0) {
                        // Successfully spawned peasant.
                        DAT_UnitsState.units[peasantUnitID].animationCycleNumber
                            = DAT_UnitsState.units[peasantUnitID].fixedRng & 0xf;
                        DAT_UnitsState.units[peasantUnitID].isDisappearingUnk = 1;
                        if (DAT_GameCore.gameMode_2 == GM_CRUSADER_TUTORIAL) {
                            OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(9, Map::Buildings::BT_HOVEL);
                        }
                    }
                    // field_0x42 remembers that the last speech was about peasants leaving
                    if (this->playerDataArray[playerID].field_0x42 == 1) {
                        this->playerDataArray[playerID].field_0x42 = 0;
                        if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
                            && !DAT_SoundSystemState.shouldSoundXNotBePlaying()) {
                            // people are coming to the castle
                            DAT_SFXState.playSpeechSFX(Audio::SFX::SEID_POP_IMMIGRATE);
                        }
                    }
                }
            } else if (this->playerDataArray[playerID].vclock <= 0
                && this->playerDataArray[playerID].availablePeasantsOrHousedPeasants
                        + this->playerDataArray[playerID].populationRelatedCrowdingCountUnk
                    > 4) {
                this->playerDataArray[playerID].vclock = 2000;
                // let a peasant disappear?
                this->despawnPeasantOrWorker(playerID);
                if (this->playerDataArray[playerID].field_0x42 == 0) {
                    this->playerDataArray[playerID].field_0x42 = 1;
                    if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
                        && !DAT_SoundSystemState.shouldSoundXNotBePlaying()) {
                        // sound is probably about peasants leaving the castle
                        DAT_SFXState.playSpeechSFX(Audio::SFX::SEID_POP_EMIGRATE);
                    }
                }
            }
        }
    }

}
}
