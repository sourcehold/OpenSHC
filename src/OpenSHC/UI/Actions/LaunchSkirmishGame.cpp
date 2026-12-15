// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../Actions.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Game/Skirmish/SkirmishLobbySetupStructure.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_00b960f8.hpp"
#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_AIVPlacementFit.hpp"
#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00b95b1c.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/INT_00b960f0.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_2.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x00441270
    void Actions::LaunchSkirmishGame(int* whichCastle)
    {
        struct KeepPosition {
            int x;
            int y;
        };

        char mapFileName[1008];
        // the counter of the human and AI keep loop below, declared first as in the original (its register)
        int playerID = 1;

        MACRO_CALL_MEMBER(Game::Skirmish::SkirmishLobbySetupStructure_Func::commitSkirmishSettings,
            SEC_SkirmishLobbySetupStructure::ptr)();
        Game::Skirmish::SkirmishLobbySetupStructure lobbySetup;
        memcpy(&lobbySetup, &SEC_SkirmishLobbySetupStructure::instance, sizeof(lobbySetup));
        int const autoSaveMinutes = DAT_GameSynchronyState::instance.skirmishAutoSaveEveryMinutes;
        int const skirmishPoints = DAT_GameSynchronyState::instance.skirmishPoints;
        int const fogOfWar = DAT_GameState::instance.mapAndTime.skirmishFogOfWar;
        for (int i = 0; i < countof(DAT_AIVPlacementFit::instance); ++i) {
            DAT_AIVPlacementFit::instance[i] = -10;
        }
        Game::GameModeInt const gameMode = DAT_GameSynchronyState::instance.currentGameMode;
        DAT_GameCore::instance.missionNumber1to20 = 1;
        strcpy(mapFileName, DAT_GameSynchronyState::instance.mapName);
        strcat(mapFileName, s__map_005a2294);
        MACRO_CALL_MEMBER(IO::ResourceManager_Func::resolveResourceFileName, DAT_ResourceManager::ptr)(
            IO::FRT_MAPS, mapFileName);
        MACRO_CALL_MEMBER(Map::TileMapState_Func::setupAllMapSections, DAT_TileMapState::ptr)();

        // the lobby's teams; players without one get a team of their own
        int lastTeam = 0;
        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            char const group = DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[playerID];
            DAT_GameState::instance.mapAndTime.playerGroupArray[playerID] = group;
            if (group > 0) {
                DAT_GameState::instance.mapAndTime.playerTeams[playerID] = group;
                if (group > lastTeam) {
                    lastTeam = group;
                }
            }
        }
        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[playerID] == 0) {
                ++lastTeam;
                DAT_GameState::instance.mapAndTime.playerTeams[playerID] = lastTeam;
            }
        }

        int const advantageBalance = DAT_GameSynchronyState::instance.skirmishCurrentAdvantageBalance;
        int const currentPlayerSlotID = DAT_GameSynchronyState::instance.currentPlayerSlotID;
        int const seed = SEC_RNG::instance.seed;
        int const intensity = DAT_GameSynchronyState::instance.skirmishGameIntensityType;
        BOOLEnum const isSkirmishTrail = DAT_GameCore::instance.isSkirmishTrail;
        Game::TrailTypeInt const trailType = DAT_GameCore::instance.currentTrailType;
        int trailProgress = DAT_GameCore::instance.skirmishTrailProgress;
        if (trailType == Game::TT_WARCHEST) {
            trailProgress = DAT_GameCore::instance.warchestTrailProgress;
        } else if (trailType == Game::TT_EXTREME) {
            trailProgress = DAT_GameCore::instance.extremeTrailProgress;
        }

        // what the map file would overwrite is saved around reading it
        int savedTeams[9];
        int savedGroups[9];
        int savedAIs[9];
        int savedAIVariations[9];
        int savedLordTypes[9];
        for (int i = 0; i < countof(savedTeams); ++i) {
            savedTeams[i] = DAT_GameState::instance.mapAndTime.playerTeams[i];
            savedGroups[i] = DAT_GameState::instance.mapAndTime.playerGroupArray[i];
            savedAIs[i] = DAT_GameSynchronyState::instance.currentAIArray[i];
            savedAIVariations[i] = DAT_GameSynchronyState::instance.aiVariationArray[i];
            savedLordTypes[i] = DAT_GameCore::instance.selectedLordTypes[i];
        }
        Game::Skirmish::SkirmishStatistics const finalResults = DAT_GameSynchronyState::instance.finalResults;

        MACRO_CALL_MEMBER(IO::FilePackager_Func::readMapOrSavFile, FilePackagerObj::ptr)(
            DAT_MapDefinedData::instance.MapSectionAddressArray);
        MACRO_CALL_MEMBER(Audio::MSS::SoundSystem_Func::mapLoadingAndLaunchGameRelated1, DAT_SoundSystemState::ptr)();

        DAT_GameSynchronyState::instance.finalResults = finalResults;
        memcpy(&SEC_SkirmishLobbySetupStructure::instance, &lobbySetup, sizeof(lobbySetup));
        DAT_GameSynchronyState::instance.skirmishCurrentAdvantageBalance = advantageBalance;
        DAT_GameCore::instance.mapTimeInTicks = 1;
        DAT_GameCore::instance.section1127 = 1;
        DAT_GameCore::instance.currentTrailType = trailType;
        DAT_GameCore::instance.isVictoryOrDefeatUnk = 0;
        DAT_GameSynchronyState::instance.skirmishGameIntensityType = intensity;
        DAT_GameCore::instance.isSkirmishTrail = isSkirmishTrail;
        if (trailType == Game::TT_EXTREME) {
            DAT_GameCore::instance.extremeTrailProgress = trailProgress;
        } else if (trailType == Game::TT_WARCHEST) {
            DAT_GameCore::instance.warchestTrailProgress = trailProgress;
        } else {
            DAT_GameCore::instance.skirmishTrailProgress = trailProgress;
        }
        for (int i = 0; i < countof(savedAIVariations); ++i) {
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[i] == -1 && savedAIs[i] != 0) {
                DAT_GameSynchronyState::instance.aiVariationArray[i] = savedAIVariations[i];
            }
        }
        MACRO_CALL_MEMBER(AI::AIVState_Func::wipeAIVsAndHeatMaps, DAT_AIVState::ptr)();
        DAT_GameCore::instance.isTimeHalted = FALSE;
        DAT_GameCore::instance.section1095 = 0;
        DAT_GameSynchronyState::instance.skirmishAutoSaveEveryMinutes = autoSaveMinutes;
        DAT_GameSynchronyState::instance.currentPlayerSlotID = currentPlayerSlotID;
        SEC_RNG::instance.seed = seed;
        MACRO_CALL_MEMBER(Random::RNG_Func::populateRNG1040, SEC_RNG::ptr)();
        DAT_GameSynchronyState::instance.skirmishPoints = skirmishPoints;
        DAT_GameState::instance.mapAndTime.skirmishFogOfWar = fogOfWar;
        for (int i = 0; i < countof(savedTeams); ++i) {
            DAT_GameState::instance.mapAndTime.playerTeams[i] = savedTeams[i];
            DAT_GameState::instance.mapAndTime.playerGroupArray[i] = savedGroups[i];
            DAT_GameSynchronyState::instance.currentAIArray[i] = savedAIs[i];
            DAT_GameCore::instance.selectedLordTypes[i] = savedLordTypes[i];
        }
        DAT_GameCore::instance.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
        DAT_GameCore::instance.xbowProducible_logic = TRUE;
        DAT_GameCore::instance.pikeProducible_logic = TRUE;
        DAT_GameCore::instance.swordProducible_logic = TRUE;
        DAT_GameCore::instance.bowProducible_logic = TRUE;
        DAT_GameCore::instance.spearProducible_logic = TRUE;
        DAT_GameCore::instance.maceProducible_logic = TRUE;
        DAT_GameState::instance.mapAndTime.unitJesterRelated = 1;
        DAT_GameState::instance.mapAndTime.unitLadyRelated = 0;
        DAT_GameState::instance.mapAndTime.difficulty = 1;
        DAT_GameSynchronyState::instance.skirmishTroopsCostGold = 1;
        DAT_GameCore::instance.missionNumber1to20 = DAT_GameSynchronyState::instance.skirmishTechLevel + 22;
        if (DAT_GameSynchronyState::instance.skirmishTechLevel == 2) {
            DAT_GameCore::instance.swordProducible_logic = FALSE;
            DAT_GameCore::instance.pikeProducible_logic = FALSE;
        }

        // the map's keeps are removed and their positions kept for the players
        KeepPosition keepPositions[9];
        int keepCount = 0;
        int playerCount = 0;
        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            int const keep = DAT_GameState::instance.playerDataArray[playerID]
                                 .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                 .id;
            keepPositions[playerID].x = -1;
            keepPositions[playerID].y = -1;
            if (keep != 0) {
                ++keepCount;
                keepPositions[playerID].x = DAT_BuildingsState::instance.buildings[keep].x;
                keepPositions[playerID].y = DAT_BuildingsState::instance.buildings[keep].y;
                DAT_TileMapState::instance.showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::destroyBuildingAndLinkedDuplicates,
                    DAT_BuildingsState::ptr)(keep);
                DAT_TileMapState::instance.showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::destroyBuildingAndLinkedDuplicates,
                    DAT_BuildingsState::ptr)(DAT_GameState::instance.playerDataArray[playerID]
                        .buildingEntryInfos[Game::Player::Enums::BEIE_STOCKPILE]
                        .id);
                int const lordID = DAT_GameState::instance.playerDataArray[playerID].lordID;
                if (lordID != 0) {
                    if (DAT_GameState::instance.playerDataArray[playerID].lordUID
                        == DAT_UnitsState::instance.units[lordID].uid) {
                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deleteUnit, DAT_UnitsState::ptr)(lordID);
                    }
                    DAT_GameState::instance.playerDataArray[playerID].lordID = 0;
                    DAT_GameState::instance.playerDataArray[playerID].lordUID = 0;
                }
                DAT_GameState::instance.playerDataArray[playerID].lordKilledByPlayerID = 0;
            }
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1
                || DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0) {
                ++playerCount;
            }
        }
        if (playerCount < keepCount) {
            for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
                if (DAT_GameSynchronyState::instance.playerPositionsArray[playerID - 1] < 0
                    && keepPositions[playerID].x != -1) {
                    MACRO_CALL_MEMBER(Game::GameStateStructures_Func::destroyPlayerCompletely, DAT_GameState::ptr)(
                        playerID);
                }
            }
        }

        // every player takes the keep of the position chosen in the lobby
        int swapTargets[9];
        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            swapTargets[playerID] = 0;
            DAT_GameState::instance.playerDataArray[playerID].aiType = AI::AIT_NULL;
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1
                || DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0) {
                int const position = MACRO_CALL(OpenSHC::UI::MenuItems::LobbyMenu_Func::GetPlayerPosition)(playerID);
                swapTargets[playerID] = position;
                if (playerID == position) {
                    MACRO_CALL_MEMBER(Game::GameStateStructures_Func::swapOwnership, DAT_GameState::ptr)(
                        playerID, playerID);
                    swapTargets[playerID] = 0;
                }
            }
        }
        // swap the remaining players into their chosen positions, one step per pass
        for (int pass = 0; pass < 8; ++pass) {
            for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
                if ((DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1
                        || DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0)
                    && swapTargets[playerID] != 0) {
                    int const target = swapTargets[playerID];
                    MACRO_CALL_MEMBER(Game::GameStateStructures_Func::swapOwnership, DAT_GameState::ptr)(
                        target, playerID);
                    for (int other = 1; other < countof(swapTargets); ++other) {
                        if (swapTargets[other] == playerID) {
                            swapTargets[other] = target;
                            break;
                        }
                    }
                    swapTargets[playerID] = 0;
                }
            }
        }
        MACRO_CALL_MEMBER(AI::AIVState_Func::setAIVFilePresenceByFileHashArray, DAT_AIVState::ptr)();

        for (; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1) {
                int const position = MACRO_CALL(OpenSHC::UI::MenuItems::LobbyMenu_Func::GetPlayerPosition)(playerID);
                int const x = keepPositions[position].x;
                int const y = keepPositions[position].y;
                DAT_GameState::instance.playerDataArray[playerID].tacticalPowersBarLevel = 0;
                DAT_TileMapState::instance.buildingPlacementFail = Map::Buildings::Enums::BPFS_NONE;
                DAT_TileMapState::instance.clearKeepFootprintOnPlace = 1;
                DAT_TileMapState::instance.skipPlacementCheck = 1;
                DAT_GameState::instance.playerDataArray[playerID].field_0x229c
                    = DAT_GameSynchronyState::instance.skirmishPoints;
                MACRO_CALL_MEMBER(Map::TileMapState_Func::placeBuilding, DAT_TileMapState::ptr)(
                    playerID, x, y, Map::M_MAPPER_KEEP2, 7, 15);
                int const height
                    = DAT_TileMapState::instance
                          .DefaultHeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x]
                    + 90;
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, DAT_EntityState::ptr)(0,
                    playerID, playerID, x * 8 + 55, y * 8, height, x * 8 + 55, y * 8, height, Map::Entities::ET_FLAG_4,
                    0);
                if (playerID == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                    int const keep = DAT_GameState::instance.playerDataArray[playerID]
                                         .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                         .id;
                    MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::focusOnCoordinate,
                        DAT_ViewportRenderState::ptr)(DAT_BuildingsState::instance.buildings[keep].x + 2,
                        DAT_BuildingsState::instance.buildings[keep].y + 2);
                }
            } else if (DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0) {
                int const position = MACRO_CALL(OpenSHC::UI::MenuItems::LobbyMenu_Func::GetPlayerPosition)(playerID);
                DAT_GameState::instance.playerDataArray[playerID].field_0x229c
                    = DAT_GameSynchronyState::instance.skirmishPoints;
                DAT_TileMapState::instance.clearKeepFootprintOnPlace = 1;
                DAT_TileMapState::instance.skipPlacementCheck = 1;
                DAT_TileMapState::instance.buildingPlacementFail = Map::Buildings::Enums::BPFS_NONE;
                DAT_GameState::instance.playerDataArray[playerID].aiType
                    = (AI::AITypeInt)(DAT_GameSynchronyState::instance.currentAIArray[playerID] + 1);
                DAT_GameState::instance.playerDataArray[playerID].aivID
                    = MACRO_CALL_MEMBER(AI::AIVState_Func::setupAIVMetadata, DAT_AIVState::ptr)(playerID);
                int const x = keepPositions[position].x;
                int const y = keepPositions[position].y;
                MACRO_CALL_MEMBER(AI::AIVState_Func::setKeepOffsetAndOrientation, DAT_AIVState::ptr)(
                    DAT_GameState::instance.playerDataArray[playerID].aivID, x, y);
                if (whichCastle == 0) {
                    MACRO_CALL_MEMBER(AI::AIVState_Func::selectBestAIVwithRandomStart, DAT_AIVState::ptr)(
                        DAT_GameState::instance.playerDataArray[playerID].aivID);
                } else {
                    DAT_AIVPlacementFit::instance[playerID]
                        = MACRO_CALL_MEMBER(AI::AIVState_Func::tryPlaceAIVAndReturnFitPercentage, DAT_AIVState::ptr)(
                            DAT_GameState::instance.playerDataArray[playerID].aivID, whichCastle[playerID - 1]);
                }
                int const aivID = DAT_GameState::instance.playerDataArray[playerID].aivID;
                if (DAT_AIVState::instance.aivs[aivID].aivSubType != 0) {
                    MACRO_CALL_MEMBER(AI::AIVState_Func::applyAIV, DAT_AIVState::ptr)(aivID, playerID);
                    MACRO_CALL_MEMBER(Map::TileMapState_Func::placeBuilding, DAT_TileMapState::ptr)(playerID,
                        DAT_AIVState::instance.keepX, DAT_AIVState::instance.keepY, Map::M_MAPPER_KEEP2, 7,
                        DAT_AIVState::instance.aivs[aivID].keepOrientation);
                    int const keep = DAT_GameState::instance.playerDataArray[playerID]
                                         .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                         .id;
                    if (keep != 0) {
                        int const keepX = DAT_BuildingsState::instance.buildings[keep].x;
                        int const keepY = DAT_BuildingsState::instance.buildings[keep].y;
                        int const height
                            = DAT_TileMapState::instance.DefaultHeightLayer
                                  [DAT_ViewportRenderState::instance.translationMatrix[keepY].addXgetTile + keepX + 6]
                            + 90;
                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, DAT_EntityState::ptr)(
                            0, playerID, playerID, keepX * 8 + 55, keepY * 8, height, keepX * 8 + 55, keepY * 8, height,
                            Map::Entities::ET_FLAG_4, 0);
                    }
                } else {
                    MACRO_CALL_MEMBER(Map::TileMapState_Func::placeBuilding, DAT_TileMapState::ptr)(
                        playerID, x, y, Map::M_MAPPER_KEEP2, 7, 15);
                }
            }
        }

        // with mapU4Int0 set (meaning unknown) the first empty slot gets a keep and a flag on position 5's site
        if (DAT_GameCore::instance.mapU4Int0 != 0) {
            for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
                if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] == -1
                    && DAT_GameSynchronyState::instance.currentAIArray[playerID] == 0) {
                    DAT_TileMapState::instance.buildingPlacementFail = Map::Buildings::Enums::BPFS_NONE;
                    DAT_GameState::instance.mapAndTime.somePlayerID = playerID;
                    MACRO_CALL_MEMBER(Map::TileMapState_Func::placeBuilding, DAT_TileMapState::ptr)(
                        playerID, keepPositions[5].x, keepPositions[5].y, Map::M_MAPPER_KEEP2, 7, 15);
                    int const tile = DAT_ViewportRenderState::instance.translationMatrix[keepPositions[5].y].addXgetTile
                        + keepPositions[5].x;
                    int const building = DAT_TileMapState::instance.BuildingLayer[tile];
                    int const height = DAT_TileMapState::instance.DefaultHeightLayer[tile] + 124;
                    DAT_GameState::instance.playerDataArray[playerID]
                        .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                        .id = 0;
                    DAT_BuildingsState::instance.buildings[building].flagEntityID = (short)MACRO_CALL_MEMBER(
                        Map::Entities::EntityState_Func::spawnProjectileEntity, DAT_EntityState::ptr)(0, playerID, 5,
                        keepPositions[5].x * 8 + 55, keepPositions[5].y * 8, height, keepPositions[5].x * 8 + 55,
                        keepPositions[5].y * 8, height, Map::Entities::ET_FLAG_4, 0);
                    break;
                }
            }
        }

        memcpy(DAT_GameState::instance.mapAndTime.startGoods,
            &DAT_RenderingDefinedData::instance
                .StartGoods[DAT_GameSynchronyState::instance.skirmishGameIntensityType - 1],
            sizeof(DAT_GameState::instance.mapAndTime.startGoods));
        DAT_GameState::instance.mapAndTime.startGoods[Game::Resources::RT_GOLD]
            = DAT_RenderingDefinedData::instance
                  .StartGold[DAT_GameSynchronyState::instance.skirmishGameIntensityType - 1];
        for (int i = 0; i < countof(DAT_GameState::instance.mapAndTime.euroRecruitable); ++i) {
            DAT_GameState::instance.mapAndTime.euroRecruitable[i] = 1;
            DAT_GameState::instance.mapAndTime.mercRecruitable[i] = 1;
        }
        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            int advantage = 100;
            int troopSet;
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1) {
                int const lordType = MACRO_CALL_MEMBER(
                    Synchrony::GameSynchronyState_Func::getLordTypeForPlayer, DAT_GameSynchronyState::ptr)(playerID);
                advantage = DAT_RenderingDefinedData::instance
                                .HumanAdvantageArray[DAT_GameSynchronyState::instance.skirmishCurrentAdvantageBalance];
                if (lordType == 1) {
                    troopSet = 19;
                } else {
                    troopSet = 18;
                }
            } else if (DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0) {
                advantage = DAT_RenderingDefinedData::instance
                                .AIAdvantageArray[DAT_GameSynchronyState::instance.skirmishCurrentAdvantageBalance];
                troopSet = DAT_GameState::instance.playerDataArray[playerID].aiType - 1;
            } else {
                troopSet = 0;
            }
            for (int i = 0; i < countof(DAT_GameState::instance.mapAndTime.startingTroops[0]); ++i) {
                DAT_GameState::instance.mapAndTime.startingTroops[playerID - 1][i]
                    = DAT_RenderingDefinedData::instance
                          .StartingTroops[troopSet][DAT_GameSynchronyState::instance.skirmishGameIntensityType - 1][i]
                    * advantage / 100;
            }
        }
        DAT_GameState::instance.mapAndTime.startingPopularity
            = DAT_GameSynchronyState::instance.skirmishDefaultPopularity * 10;

        MACRO_CALL_MEMBER(Map::TileMapState_Func::prepareMap, DAT_TileMapState::ptr)();
        MACRO_CALL_MEMBER(Map::WildlifeState_Func::clearWildlifeState, DAT_WildlifeState::ptr)();
        DAT_GameSynchronyState::instance.currentGameMode = gameMode;
        DAT_GameState::instance.mapAndTime.rawDeerCount
            = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getRawDeerCount, DAT_UnitsState::ptr)();
        MACRO_CALL_MEMBER(Game::GameStateStructures_Func::clearEnemyRelatedStructures, DAT_GameState::ptr)();
        DAT_GameState::instance.mapAndTime.militaryCampaignStage = 0;
        DAT_GameState::instance.mapAndTime.field3183_0x27dc = 0;
        DAT_GameState::instance.mapAndTime.militaryCampaignFlags = 0;
        DAT_GameState::instance.mapAndTime.yearCopy = 0;
        DAT_GameState::instance.mapAndTime.monthCopy = 0;
        DAT_GameState::instance.mapAndTime.field3184_0x27de = 0;
        MACRO_CALL_MEMBER(Game::GameStateStructures_Func::setMonthAndYear, DAT_GameState::ptr)(6, 1181);
        DAT_GameState::instance.mapAndTime.traderRelated1 = 4;
        DAT_GameState::instance.mapAndTime.traderRelatedCounter2 = 4;
        DAT_GameState::instance.mapAndTime.field1363_0x71c = 1;
        DAT_GameState::instance.mapAndTime.field1364_0x720 = 0;
        DAT_GameState::instance.mapAndTime.traderRelated2 = 0;
        DAT_GameState::instance.mapAndTime.traderRelatedCounter1 = 0;

        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            if ((DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1
                    || DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0)
                && DAT_GameState::instance.playerDataArray[playerID]
                        .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                        .id
                    != 0) {
                DAT_GameState::instance.mapAndTime.playerKeepTile[playerID]
                    = DAT_BuildingsState::instance
                          .buildings[DAT_GameState::instance.playerDataArray[playerID]
                                  .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                  .id]
                          .currentTilePositionAdjusted;
            }
        }
        for (int resource = 0; resource < countof(DAT_GameState::instance.mapAndTime.buyAndSalesPriceArray);
            ++resource) {
            DAT_GameState::instance.mapAndTime.copyOfBuyAndSalesPrice[resource].buyPrice
                = DAT_GameState::instance.mapAndTime.buyAndSalesPriceArray[resource].buyPrice
                = DAT_RenderingDefinedData::instance.BuyPricePerResource[resource];
            DAT_GameState::instance.mapAndTime.copyOfBuyAndSalesPrice[resource].salesPrice
                = DAT_GameState::instance.mapAndTime.buyAndSalesPriceArray[resource].salesPrice
                = DAT_RenderingDefinedData::instance.SalesPricePerResource[resource];
            DAT_GameState::instance.mapAndTime.isResourceTradeable[resource] = 1;
            DAT_GameState::instance.mapAndTime.unknownResouceFlagArray1[resource] = 0;
            DAT_GameState::instance.mapAndTime.unknownResourceFlagArray2[resource] = 0;
        }
        if (DAT_GameSynchronyState::instance.skirmishTechLevel <= 2) {
            DAT_GameState::instance.mapAndTime.isResourceTradeable[Game::Resources::RT_FLOUR] = 0;
        }
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_0 = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_2 = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_4 = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_1_b = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_b = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_6_a = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_1_a = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = TRUE;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_6_c = TRUE;
        MACRO_CALL(OpenSHC::UI::MenuItems::LobbyMenu_Func::SetAIPlayerNickNames)();
        if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER
            && DAT_GameSynchronyState::instance.currentPlayerSlotID == 0) {
            DAT_GameState::instance.playerDataArray[0].playerDeathRelated = 1;
        }

        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] == -1
                && DAT_GameSynchronyState::instance.currentAIArray[playerID] == 0) {
                DAT_GameSynchronyState::instance.finalResults.active[playerID] = 0;
            } else {
                DAT_GameSynchronyState::instance.finalResults.active[playerID] = 1;
                strcpy(DAT_GameSynchronyState::instance.finalResults.names[playerID],
                    DAT_GameSynchronyState::instance.DAT_PlayerNames[playerID]);
                DAT_GameSynchronyState::instance.finalResults.finalGold[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalMaxPopulation[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalMaxGoodThings[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalMaxBadThings[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalBuildingsBurned[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalBuidingsDestroyed[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalFoodProduced[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalWeaponsProduced[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalIronProduced[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalStoneProduced[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalWoodProduced[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalPitchProduced[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalKilledLords[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalTroopsKilledWeighted[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.finalBuildingsDestroyedWeighted[playerID] = 0;
                DAT_GameSynchronyState::instance.finalResults.tail.tail2.field_0x0[playerID] = 0;
            }
        }
        for (int killer = 0; killer < countof(DAT_GameSynchronyState::instance.finalResults.finalKillMatrix);
            ++killer) {
            for (int victim = 0; victim < countof(DAT_GameSynchronyState::instance.finalResults.finalKillMatrix[0]);
                ++victim) {
                DAT_GameSynchronyState::instance.finalResults.finalKillMatrix[killer][victim] = 0;
            }
        }
        DAT_GameSynchronyState::instance.finalResults.tail.tail1.monthStart = DAT_GameState::instance.mapAndTime.month;
        DAT_GameSynchronyState::instance.finalResults.tail.tail1.yearStart = DAT_GameState::instance.mapAndTime.year;

        MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::clearAttackInfo, DAT_TroopValueState::ptr)();
        MACRO_CALL_MEMBER(AI::AIVState_Func::recomputeHeatmaps, DAT_AIVState::ptr)(1);
        MACRO_CALL_MEMBER(AI::AICState_Func::recomputeAttackAIZone, DAT_AICState::ptr)();
        for (int playerID = 1; playerID < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] == -1
                && DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0) {
                MACRO_CALL_MEMBER(AI::AIVState_Func::recomputeAIAvailableGridTiles, DAT_AIVState::ptr)(playerID);
            }
        }
        MACRO_CALL_MEMBER(
            OpenSHC::Rendering::Bink::AIMessageQueue_Func::playNextStoredBinkVideo, DAT_VideoBikQueue::ptr)();

        DAT_GameState::instance.mapAndTime.skirmishStrongWalls = DAT_GameSynchronyState::instance.skirmishStrongWalls;
        DAT_GameState::instance.mapAndTime.skirmishAlliances = DAT_GameSynchronyState::instance.skirmishAlliances;
        DAT_GameState::instance.mapAndTime.skirmishNoDogs = DAT_GameSynchronyState::instance.skirmishNoDogs;
        DAT_GameState::instance.mapAndTime.skirmishNoCowThrowing
            = DAT_GameSynchronyState::instance.skirmishNoCowThrowing;
        DAT_GameState::instance.mapAndTime.skirmishExtremeMode = DAT_GameSynchronyState::instance.skirmishExtremeMode;
        DAT_GameState::instance.mapAndTime.skirmishNoRushTicks
            = DAT_RenderingDefinedData::instance.NoRushTicks[DAT_GameSynchronyState::instance.skirmishNoRushSetting];
        DAT_GameState::instance.mapAndTime.skirmishExtremeMode2 = DAT_GameSynchronyState::instance.skirmishExtremeMode2;
        DAT_GameState::instance.mapAndTime.countUpTo201 = 0;
        DAT_GameState::instance.mapAndTime.skirmishNoRushTicksLeft
            = DAT_GameState::instance.mapAndTime.skirmishNoRushTicks;
        MACRO_CALL_MEMBER(UI::MenuTextInputState_Func::clearModalDialog2to6, DAT_MenuTextInputState::ptr)();
        DAT_GameSynchronyState::instance.timeSkirmishGameStart = timeGetTime();
        DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType = UI::Enums::BASMTT_HUNTERSHUT;
        DAT_MissionDefinedData::instance.field_0xaf8 = false;
        if (DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_SELECT_CRUSADE
            || DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_CRUSADE_MISSION_INTRO) {
            MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(UI::Enums::MVT_BUILD_MENU, 0);
        } else {
            MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                UI::Enums::MVT_BUILD_MENU, 10000);
        }
        DAT_UIDragDropDefinedData::instance.MenuView_TriggerInitial = TRUE;
        DAT_WindowAndDirectDraw::instance.unk_resetViewportRelated = 1;
        DWORD_00b95b1c::instance = timeGetTime();
        DAT_00b960dc::instance = 1;
        MACRO_CALL_MEMBER(
            Synchrony::GameSynchronyState_Func::recomputeHashesAndSendResync, DAT_GameSynchronyState::ptr)(0);
        DAT_GameSynchronyState::instance.DAT_TwoIfNotHost = 0;
        for (int i = 0; i < countof(DAT_GameSynchronyState::instance.DAT_PlayerSlotArraySomeValue); ++i) {
            DAT_GameSynchronyState::instance.DAT_PlayerSlotArraySomeValue[i] = 0;
        }
        DAT_GameCore::instance.timeSum_2 = timeGetTime();
        DAT_GameCore::instance.gameDuration = 0;
        TIME_ReceivedMessage_2::instance = 0;
        DAT_00b960f8::instance = 0;
        INT_00b960f0::instance = 0;
    }

}
}
