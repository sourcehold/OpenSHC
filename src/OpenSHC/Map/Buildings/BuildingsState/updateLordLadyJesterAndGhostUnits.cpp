#include "../BuildingsState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::AI::AIType;
        using OpenSHC::Game::GameMode;
        using OpenSHC::Game::GameMode2;
        using OpenSHC::Map::MapType2;
        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::Map::Units::UnitLogicState;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::Map::Units::States::UnitState;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040FC50
        // FUNCTION: STRONGHOLDCRUSADER 0x0040FC40
        void BuildingsState::updateLordLadyJesterAndGhostUnits(int playerID)
        {
            DAT_GameState.validateBuildingCategoryReference(playerID, 0);
            int keepID = DAT_GameState.playerDataArray[playerID]
                             .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                             .id;
            int campgroundX = DAT_GameState.playerDataArray[playerID]
                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                  .xEntry;
            int campgroundY = DAT_GameState.playerDataArray[playerID]
                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                  .yEntry
                - 1;
            if (keepID != 0 && DAT_BuildingsState.buildings[keepID].buildingType == BT_MANORHOUSE) {
                ++campgroundY;
            }

            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                if (keepID <= 0 || DAT_GameState.playerDataArray[playerID].gameEndState != 0) {
                    // Without a keep the lord and his court die
                    int ladyID = DAT_GameState.playerDataArray[playerID].ladyID;
                    if (ladyID != 0) {
                        DAT_UnitsState.units[ladyID].dying = 1;
                        DAT_UnitsState.units[ladyID].animationCycleNumber = 0;
                        DAT_UnitsState.units[ladyID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                        DAT_UnitsState.units[ladyID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                        DAT_GameState.playerDataArray[playerID].ladyID = 0;
                    }
                    int lordID = DAT_GameState.playerDataArray[playerID].lordID;
                    if (lordID != 0) {
                        DAT_UnitsState.units[lordID].dying = 1;
                        DAT_UnitsState.units[lordID].animationCycleNumber = 0;
                        DAT_UnitsState.units[lordID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                        DAT_UnitsState.units[lordID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                        DAT_GameState.playerDataArray[playerID].lordID = 0;
                    }
                    int jesterID = DAT_GameState.playerDataArray[playerID].jesterID;
                    if (jesterID != 0) {
                        DAT_UnitsState.units[jesterID].dying = 1;
                        DAT_UnitsState.units[jesterID].animationCycleNumber = 0;
                        DAT_UnitsState.units[jesterID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                        DAT_UnitsState.units[jesterID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                        DAT_GameState.playerDataArray[playerID].jesterID = 0;
                    }
                    int ghostID = DAT_GameState.playerDataArray[playerID].ghostID;
                    if (ghostID == 0) {
                        return;
                    }
                    DAT_GameState.playerDataArray[playerID].ghostID = 0;
                    DAT_UnitsState.units[ghostID].animationCycleNumber = 0;
                    DAT_UnitsState.units[ghostID].dying = 1;
                    DAT_UnitsState.units[ghostID].state.ghost = OpenSHC::Map::Units::States::USGH_VANISHING;
                    return;
                }
            } else if (DAT_GameCore.mapU4Int0 != 0 && playerID == DAT_GameState.mapAndTime.neutralKeepPlayerID) {
                return;
            }

            // The lady, lord and jester stay at the keep
            int ladyID = DAT_GameState.playerDataArray[playerID].ladyID;
            if (ladyID == 0 && DAT_GameState.mapAndTime.isLadyEnabled != 0) {
                ladyID = DAT_UnitsState.spawnUnit(playerID, playerID, campgroundX * 8, campgroundY * 8,
                    this->buildings[keepID].terrainHeight, OpenSHC::Map::Units::UT_LADY);
                if (ladyID != 0) {
                    DAT_GameState.playerDataArray[playerID].ladyUID = DAT_UnitsState.units[ladyID].uid;
                    DAT_GameState.playerDataArray[playerID].ladyID = ladyID;
                    DAT_UnitsState.commitUnitLocation(ladyID);
                    DAT_UnitsState.units[ladyID].state.lady = OpenSHC::Map::Units::States::USLA_RESTING_IN_KEEP;
                }
            }
            if (ladyID != 0) {
                if (DAT_GameState.playerDataArray[playerID].ladyUID != DAT_UnitsState.units[ladyID].uid) {
                    DAT_GameState.playerDataArray[playerID].ladyID = 0;
                    DAT_GameState.playerDataArray[playerID].ladyUID = 0;
                } else {
                    DAT_UnitsState.units[ladyID].workplaceBuildingID_1 = keepID;
                    DAT_UnitsState.units[ladyID].targetX_2 = campgroundX;
                    DAT_UnitsState.units[ladyID].targetY_2 = campgroundY;
                }
            }

            int lordID = DAT_GameState.playerDataArray[playerID].lordID;
            if (lordID == 0) {
                lordID = DAT_UnitsState.spawnUnit(playerID, playerID, campgroundX * 8, campgroundY * 8,
                    this->buildings[keepID].terrainHeight, OpenSHC::Map::Units::UT_LORD);
                if (lordID != 0) {
                    DAT_GameState.playerDataArray[playerID].lordUID = DAT_UnitsState.units[lordID].uid;
                    DAT_GameState.playerDataArray[playerID].lordID = lordID;
                    DAT_UnitsState.commitUnitLocation(lordID);
                    DAT_UnitsState.units[lordID].state.lord = OpenSHC::Map::Units::States::USLO_RESTING_AT_KEEP;
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                        if (DAT_GameSynchronyState.getLordTypeForPlayer(playerID) == 1) {
                            DAT_UnitsState.units[lordID].isArabLord = 1;
                        }
                        if (DAT_GameSynchronyState.isAIPlayer(playerID) != FALSE) {
                            // The health of AI lords depends on the AI character
                            DAT_UnitsState.units[lordID].maxHealthRatingLord
                                = DAT_SkirmishDefinedData
                                      .MaxLordHealthMapping[DAT_GameState.playerDataArray[playerID].aiType - 1]
                                      .aiTypeA;
                            DAT_UnitsState.units[lordID].health = DAT_UnitsState.units[lordID].health
                                * DAT_SkirmishDefinedData
                                      .MaxLordHealthMapping[DAT_GameState.playerDataArray[playerID].aiType - 1]
                                      .maxHealthMultiplier
                                / 100;
                            DAT_UnitsState.units[lordID].maxHealth = DAT_UnitsState.units[lordID].maxHealth
                                * DAT_SkirmishDefinedData
                                      .MaxLordHealthMapping[DAT_GameState.playerDataArray[playerID].aiType - 1]
                                      .maxHealthMultiplier
                                / 100;
                        }
                    } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP
                        && DAT_GameCore.missionLordType == 1) {
                        DAT_UnitsState.units[lordID].isArabLord = 1;
                    }
                }
            }
            if (lordID != 0) {
                if (DAT_GameState.playerDataArray[playerID].lordUID != DAT_UnitsState.units[lordID].uid) {
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP
                        && DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_JUST_BUILD) {
                        DAT_GameState.playerDataArray[playerID].lordID = 0;
                        DAT_GameState.playerDataArray[playerID].lordUID = 0;
                    }
                } else {
                    DAT_UnitsState.units[lordID].workplaceBuildingID_1 = keepID;
                    DAT_UnitsState.units[lordID].targetX_2 = campgroundX;
                    DAT_UnitsState.units[lordID].targetY_2 = campgroundY;
                }
            }

            int jesterID = DAT_GameState.playerDataArray[playerID].jesterID;
            if (jesterID == 0 && DAT_GameState.mapAndTime.isJesterEnabled != 0) {
                jesterID = DAT_UnitsState.spawnUnit(playerID, playerID, campgroundX * 8, campgroundY * 8,
                    this->buildings[keepID].terrainHeight, OpenSHC::Map::Units::UT_JESTER);
                if (jesterID != 0) {
                    DAT_GameState.playerDataArray[playerID].jesterID = jesterID;
                    DAT_GameState.playerDataArray[playerID].jesterUID = DAT_UnitsState.units[jesterID].uid;
                    DAT_UnitsState.commitUnitLocation(jesterID);
                    DAT_UnitsState.units[jesterID].state.jester = OpenSHC::Map::Units::States::USJE_RESTING_IN_KEEP;
                }
            }
            if (jesterID != 0) {
                if (DAT_GameState.playerDataArray[playerID].jesterUID != DAT_UnitsState.units[jesterID].uid) {
                    DAT_GameState.playerDataArray[playerID].jesterID = 0;
                    DAT_GameState.playerDataArray[playerID].jesterUID = 0;
                } else {
                    DAT_UnitsState.units[jesterID].workplaceBuildingID_1 = keepID;
                    DAT_UnitsState.units[jesterID].targetX_2 = campgroundX;
                    DAT_UnitsState.units[jesterID].targetY_2 = campgroundY;
                }
            }

            // In solitary a ghost haunts the shrine of a populated castle
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                || playerID != DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            int shrineID = this->findFirstBuildingIDForPlayerAndType(playerID, BT_SHRINE);
            if (shrineID <= 0 || DAT_GameState.playerDataArray[playerID].currentPopulation < SGH_MIN_POPULATION) {
                return;
            }
            int ghostID = DAT_GameState.playerDataArray[playerID].ghostID;
            if (ghostID == 0) {
                ghostID = DAT_UnitsState.spawnUnit(playerID, playerID, this->buildings[shrineID].buildingEntryX * 8,
                    this->buildings[shrineID].buildingEntryY * 8, this->buildings[shrineID].terrainHeight,
                    OpenSHC::Map::Units::UT_GHOST);
                if (ghostID == 0) {
                    return;
                }
                DAT_GameState.playerDataArray[playerID].ghostID = ghostID;
                DAT_GameState.playerDataArray[playerID].ghostUID = DAT_UnitsState.units[ghostID].uid;
                DAT_UnitsState.units[ghostID].state.ghost = OpenSHC::Map::Units::States::USGH_FADING_IN;
                DAT_UnitsState.units[ghostID].disappearFadeAlphaCountdown = 32;
            }
            if (DAT_GameState.playerDataArray[playerID].ghostUID != DAT_UnitsState.units[ghostID].uid) {
                DAT_GameState.playerDataArray[playerID].ghostID = 0;
                DAT_GameState.playerDataArray[playerID].ghostUID = 0;
                return;
            }
            DAT_UnitsState.units[ghostID].workplaceBuildingID_1 = shrineID;
            DAT_UnitsState.units[ghostID].targetX_2 = this->buildings[shrineID].buildingEntryX;
            DAT_UnitsState.units[ghostID].targetY_2 = this->buildings[shrineID].buildingEntryY;
        }

    }
}
}
