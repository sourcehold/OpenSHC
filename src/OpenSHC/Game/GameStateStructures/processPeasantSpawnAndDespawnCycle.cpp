#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B6D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045B4A0
    void GameStateStructures::processPeasantSpawnAndDespawnCycle()
    {
        // handle peasant (de)spawning
        if (DAT_GameCore.gameMode_2 == GM_CUSTOM_MAP && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
            return;
        }
        for (int playerID = 1; playerID < countof(this->playerDataArray); ++playerID) {
            if (this->playerDataArray[playerID].lordKilledByPlayerID != 0) {
                continue;
            }
            if (this->playerDataArray[playerID].gameEndState != 0
                && DAT_GameSynchronyState.currentGameMode == GM_SOLITARY) {
                continue;
            }
            if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY) {
                this->playerDataArray[playerID].vclockIncrement
                    = DAT_TroopDefinedData
                          .PeasantSpawnClockIncrementSkirmish[this->playerDataArray[playerID].popularity / 500];
            } else {
                if (this->playerDataArray[playerID].currentPopulation > PSCL_SOLITARY_LARGE_POPULATION) {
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
            if (this->playerDataArray[playerID].vclock >= PSCL_FULL) {
                this->playerDataArray[playerID].vclock = PSCL_FULL;
            } else if (this->playerDataArray[playerID].vclock < 0) {
                this->playerDataArray[playerID].vclock = 0;
            }
            if (this->playerDataArray[playerID].vclockIncrement == 0) {
                this->playerDataArray[playerID].vclock = PSCL_RESET;
            }
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id <= 0) {
                continue;
            }
            int campgroundID = this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id;
            if (campgroundID <= 0) {
                continue;
            }
            if (this->playerDataArray[playerID].vclock >= PSCL_FULL) {
                if (this->playerDataArray[playerID].currentPopulation < this->playerDataArray[playerID].populationCap
                    && this->playerDataArray[playerID].availablePeasantsOrHousedPeasants < PSCL_MAX_WAITING_PEASANTS) {
                    // the population cap is not reached and not too many peasants wait at the campfire
                    this->playerDataArray[playerID].vclock = PSCL_RESET;
                    int const height = DAT_BuildingsState.buildings[campgroundID].terrainHeight;
                    int peasantUnitID = DAT_UnitsState.spawnUnit(playerID, playerID,
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].xEntry * 8,
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].yEntry * 8,
                        height, Map::Units::UT_PEASANT);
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
                    if (this->playerDataArray[playerID].isEmigrationAnnounced == 1) {
                        this->playerDataArray[playerID].isEmigrationAnnounced = 0;
                        if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
                            && !DAT_SoundSystemState.shouldSoundXNotBePlaying()) {
                            // people are coming to the castle
                            DAT_SFXState.playSpeechSFX(Audio::SFX::SEID_POP_IMMIGRATE);
                        }
                    }
                }
            } else if (this->playerDataArray[playerID].vclock <= 0
                && this->playerDataArray[playerID].availablePeasantsOrHousedPeasants
                        + this->playerDataArray[playerID].workingPopulation
                    > PSCL_MIN_PEOPLE_TO_LEAVE) {
                this->playerDataArray[playerID].vclock = PSCL_RESET;
                // let a peasant disappear?
                this->despawnPeasantOrWorker(playerID);
                if (this->playerDataArray[playerID].isEmigrationAnnounced == 0) {
                    this->playerDataArray[playerID].isEmigrationAnnounced = 1;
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
