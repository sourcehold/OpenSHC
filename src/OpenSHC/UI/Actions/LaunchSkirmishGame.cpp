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
        SEC_SkirmishLobbySetupStructure.commitSkirmishSettings();
        // One counter for every player loop of the function, as in the original (esi throughout). In the keep
        // loop it then outranks the loop's player pointer for esi, and the pointer and y get ebx and edi.
        int playerID = 1;
        Game::Skirmish::SkirmishLobbySetupStructure lobbySetup;
        memcpy(&lobbySetup, &SEC_SkirmishLobbySetupStructure, sizeof(lobbySetup));
        int const autoSaveMinutes = DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes;
        int const skirmishPoints = DAT_GameSynchronyState.skirmishPoints;
        int const fogOfWar = DAT_GameState.mapAndTime.skirmishFogOfWar;
        for (int i = 0; i < countof(DAT_AIVPlacementFit); ++i) {
            DAT_AIVPlacementFit[i] = -10;
        }
        Game::GameModeInt const gameMode = DAT_GameSynchronyState.currentGameMode;
        DAT_GameCore.missionNumber1to20 = 1;
        strcpy(mapFileName, DAT_GameSynchronyState.mapName);
        strcat(mapFileName, s__map_005a2294);
        DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, mapFileName);
        DAT_TileMapState.setupAllMapSections();

        // the lobby's teams; players without one get a team of their own
        int lastTeam = 0;
        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            char const group = DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID];
            DAT_GameState.mapAndTime.playerGroupArray[playerID] = group;
            if (group > 0) {
                DAT_GameState.mapAndTime.playerTeams[playerID] = group;
                if (group > lastTeam) {
                    lastTeam = group;
                }
            }
        }
        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID] == 0) {
                ++lastTeam;
                DAT_GameState.mapAndTime.playerTeams[playerID] = lastTeam;
            }
        }

        int const currentPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
        int const seed = SEC_RNG.seed;
        int const advantageBalance = DAT_GameSynchronyState.skirmishCurrentAdvantageBalance;
        int const intensity = DAT_GameSynchronyState.skirmishGameIntensityType;
        BOOLEnum const isSkirmishTrail = DAT_GameCore.isSkirmishTrail;
        int trailProgress = DAT_GameCore.skirmishTrailProgress;
        Game::TrailTypeInt const trailType = DAT_GameCore.currentTrailType;
        // the trail type is read again here on purpose: testing the local loses the match
        if (DAT_GameCore.currentTrailType == Game::TT_WARCHEST) {
            trailProgress = DAT_GameCore.warchestTrailProgress;
        } else if (DAT_GameCore.currentTrailType == Game::TT_EXTREME) {
            trailProgress = DAT_GameCore.extremeTrailProgress;
        }

        // what the map file would overwrite is saved around reading it
        int savedTeams[9];
        int savedGroups[9];
        int savedAIs[9];
        int savedAIVariations[9];
        int savedLordTypes[9];
        for (int i = 0; i < countof(savedTeams); ++i) {
            savedTeams[i] = DAT_GameState.mapAndTime.playerTeams[i];
            savedGroups[i] = DAT_GameState.mapAndTime.playerGroupArray[i];
            savedAIs[i] = DAT_GameSynchronyState.currentAIArray[i];
            savedAIVariations[i] = DAT_GameSynchronyState.aiVariationArray[i];
            savedLordTypes[i] = DAT_GameCore.selectedLordTypes[i];
        }
        Game::Skirmish::SkirmishStatistics const finalResults = DAT_GameSynchronyState.finalResults;

        FilePackagerObj.readMapOrSavFile(DAT_MapDefinedData.MapSectionAddressArray);
        DAT_SoundSystemState.resetBattleMusicState();

        DAT_GameSynchronyState.finalResults = finalResults;
        memcpy(&SEC_SkirmishLobbySetupStructure, &lobbySetup, sizeof(lobbySetup));
        DAT_GameSynchronyState.skirmishCurrentAdvantageBalance = advantageBalance;
        DAT_GameCore.mapTimeInTicks = 1;
        DAT_GameCore.section1127 = 1;
        DAT_GameCore.currentTrailType = trailType;
        DAT_GameCore.isVictoryPending = 0;
        DAT_GameSynchronyState.skirmishGameIntensityType = intensity;
        DAT_GameCore.isSkirmishTrail = isSkirmishTrail;
        if (trailType == Game::TT_EXTREME) {
            DAT_GameCore.extremeTrailProgress = trailProgress;
        } else if (trailType == Game::TT_WARCHEST) {
            DAT_GameCore.warchestTrailProgress = trailProgress;
        } else {
            DAT_GameCore.skirmishTrailProgress = trailProgress;
        }
        for (int i = 0; i < countof(savedAIVariations); ++i) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[i] == -1 && savedAIs[i] != 0) {
                DAT_GameSynchronyState.aiVariationArray[i] = savedAIVariations[i];
            }
        }
        DAT_AIVState.wipeAIVsAndHeatMaps();
        DAT_GameCore.isTimeHalted = FALSE;
        DAT_GameCore.section1095 = 0;
        SEC_RNG.seed = seed;
        DAT_GameSynchronyState.currentPlayerSlotID = currentPlayerSlotID;
        DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes = autoSaveMinutes;
        SEC_RNG.seedAndFillRandomNumberTable();
        DAT_GameSynchronyState.skirmishPoints = skirmishPoints;
        DAT_GameState.mapAndTime.skirmishFogOfWar = fogOfWar;
        DAT_GameCore.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
        DAT_GameCore.xbowProducible_logic = TRUE;
        DAT_GameCore.pikeProducible_logic = TRUE;
        DAT_GameCore.swordProducible_logic = TRUE;
        DAT_GameCore.bowProducible_logic = TRUE;
        DAT_GameCore.spearProducible_logic = TRUE;
        DAT_GameCore.maceProducible_logic = TRUE;
        DAT_GameState.mapAndTime.isJesterEnabled = 1;
        DAT_GameState.mapAndTime.isLadyEnabled = 0;
        DAT_GameState.mapAndTime.difficulty = 1;
        DAT_GameSynchronyState.skirmishTroopsCostGold = 1;
        for (int i = 0; i < countof(savedTeams); ++i) {
            DAT_GameState.mapAndTime.playerTeams[i] = savedTeams[i];
            DAT_GameState.mapAndTime.playerGroupArray[i] = savedGroups[i];
            DAT_GameSynchronyState.currentAIArray[i] = savedAIs[i];
            DAT_GameCore.selectedLordTypes[i] = savedLordTypes[i];
        }
        DAT_GameCore.missionNumber1to20 = DAT_GameSynchronyState.skirmishTechLevel + 22;
        // a switch for the original's `sub eax, 2`
        switch (DAT_GameSynchronyState.skirmishTechLevel) {
        case 2:
            DAT_GameCore.swordProducible_logic = FALSE;
            DAT_GameCore.pikeProducible_logic = FALSE;
            break;
        }

        // the map's keeps are removed and their positions kept for the players
        KeepPosition keepPositions[9];
        int keepCount = 0;
        int playerCount = 0;
        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            int const keep
                = DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Game::Player::Enums::BEIE_KEEP].id;
            keepPositions[playerID].x = -1;
            keepPositions[playerID].y = -1;
            if (keep != 0) {
                ++keepCount;
                keepPositions[playerID].x = DAT_BuildingsState.buildings[keep].x;
                keepPositions[playerID].y = DAT_BuildingsState.buildings[keep].y;
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuildingAndLinkedDuplicates(keep);
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuildingAndLinkedDuplicates(
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Game::Player::Enums::BEIE_STOCKPILE].id);
                int const lordID = DAT_GameState.playerDataArray[playerID].lordID;
                if (lordID != 0) {
                    if (DAT_GameState.playerDataArray[playerID].lordUID == DAT_UnitsState.units[lordID].uid) {
                        DAT_UnitsState.deleteUnit(lordID);
                    }
                    DAT_GameState.playerDataArray[playerID].lordID = 0;
                    DAT_GameState.playerDataArray[playerID].lordUID = 0;
                }
                DAT_GameState.playerDataArray[playerID].lordKilledByPlayerID = 0;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                || DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                ++playerCount;
            }
        }
        if (playerCount < keepCount) {
            // counted from 0 with the player as i + 1: MSVC then walks a pointer through keepPositions, as the
            // original does
            for (int i = 0; i < countof(DAT_GameState.mapAndTime.playerTeams) - 1; ++i) {
                if (DAT_GameSynchronyState.playerPositionsArray[i] < 0 && keepPositions[i + 1].x != -1) {
                    DAT_GameState.destroyPlayerCompletely(i + 1);
                }
            }
        }

        // every player takes the keep of the position chosen in the lobby
        int swapTargets[9];
        // an array and not one local: only then do the values saved above lie in the stack frame as in the original
        int chosenPositions[9];
        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            swapTargets[playerID] = 0;
            DAT_GameState.playerDataArray[playerID].aiType = AI::AIT_NULL;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                || DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                chosenPositions[playerID] = OpenSHC::UI::MenuItems::LobbyMenu::GetPlayerPosition(playerID);
                swapTargets[playerID] = chosenPositions[playerID];
                if (playerID == chosenPositions[playerID]) {
                    DAT_GameState.swapOwnership(playerID, playerID);
                    swapTargets[playerID] = 0;
                }
            }
        }
        // swap the remaining players into their chosen positions, one step per pass
        for (int pass = 0; pass < 8; ++pass) {
            for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
                if ((DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                        || DAT_GameSynchronyState.currentAIArray[playerID] != 0)
                    && swapTargets[playerID] != 0) {
                    int const target = swapTargets[playerID];
                    DAT_GameState.swapOwnership(target, playerID);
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
        DAT_AIVState.setAIVFilePresenceByFileHashArray();

        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                int const position = OpenSHC::UI::MenuItems::LobbyMenu::GetPlayerPosition(playerID);
                int const y = keepPositions[position].y;
                DAT_GameState.playerDataArray[playerID].tacticalPowersBarLevel = 0;
                DAT_GameState.playerDataArray[playerID].skirmishPoints = DAT_GameSynchronyState.skirmishPoints;
                int const x = keepPositions[position].x;
                DAT_TileMapState.buildingPlacementFail = Map::Buildings::Enums::BPFS_NONE;
                DAT_TileMapState.clearKeepFootprintOnPlace = 1;
                DAT_TileMapState.skipPlacementCheck = 1;
                DAT_TileMapState.placeBuilding(playerID, x, y, Map::M_MAPPER_KEEP2, 7, 15);
                int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
                DAT_EntityState.spawnProjectileEntity(0, playerID, playerID, x * 8 + 55, y * 8,
                    DAT_TileMapState.DefaultHeightLayer[tile] + 90, x * 8 + 55, y * 8,
                    DAT_TileMapState.DefaultHeightLayer[tile] + 90, Map::Entities::ET_FLAG_4, 0);
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    int const keep
                        = DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Game::Player::Enums::BEIE_KEEP].id;
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[keep].x + 2, DAT_BuildingsState.buildings[keep].y + 2);
                }
            } else if (DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                int const position = OpenSHC::UI::MenuItems::LobbyMenu::GetPlayerPosition(playerID);
                DAT_GameState.playerDataArray[playerID].skirmishPoints = DAT_GameSynchronyState.skirmishPoints;
                DAT_TileMapState.clearKeepFootprintOnPlace = 1;
                DAT_TileMapState.buildingPlacementFail = Map::Buildings::Enums::BPFS_NONE;
                DAT_TileMapState.skipPlacementCheck = 1;
                // Match-driven: tests that fall away (identical arms) put the AI number into the register of the
                // constant 1 behind the two stores above and add an immediate 1, as the original does
                if (DAT_GameSynchronyState.currentAIArray[playerID] == 1234567) {
                    DAT_GameState.playerDataArray[playerID].aiType
                        = (AI::AITypeInt)(DAT_GameSynchronyState.currentAIArray[playerID] + 1);
                } else if (DAT_GameSynchronyState.currentAIArray[playerID] == 7654321) {
                    DAT_GameState.playerDataArray[playerID].aiType
                        = (AI::AITypeInt)(DAT_GameSynchronyState.currentAIArray[playerID] + 1);
                } else {
                    DAT_GameState.playerDataArray[playerID].aiType
                        = (AI::AITypeInt)(DAT_GameSynchronyState.currentAIArray[playerID] + 1);
                }
                DAT_GameState.playerDataArray[playerID].aivID = DAT_AIVState.setupAIVMetadata(playerID);
                int const y = keepPositions[position].y;
                int const x = keepPositions[position].x;
                DAT_AIVState.setKeepOffsetAndOrientation(DAT_GameState.playerDataArray[playerID].aivID, x, y);
                if (whichCastle == 0) {
                    DAT_AIVState.selectBestAIVwithRandomStart(DAT_GameState.playerDataArray[playerID].aivID);
                } else {
                    DAT_AIVPlacementFit[playerID] = DAT_AIVState.tryPlaceAIVAndReturnFitPercentage(
                        DAT_GameState.playerDataArray[playerID].aivID, whichCastle[playerID - 1]);
                }
                // Match-driven: three identical arms (tests that fall away) keep the player pointer of this loop on
                // the aivID field, which the arms above would otherwise move to aiType
                int aivID;
                if (x == 1234567) {
                    aivID = DAT_GameState.playerDataArray[playerID].aivID;
                } else if (x == 7654321) {
                    aivID = DAT_GameState.playerDataArray[playerID].aivID;
                } else {
                    aivID = DAT_GameState.playerDataArray[playerID].aivID;
                }
                if (DAT_AIVState.aivs[aivID].aivSubType != 0) {
                    DAT_AIVState.applyAIV(aivID, playerID);
                    DAT_TileMapState.placeBuilding(playerID, DAT_AIVState.keepX, DAT_AIVState.keepY,
                        Map::M_MAPPER_KEEP2, 7, DAT_AIVState.aivs[aivID].keepOrientation);
                    int const keep
                        = DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Game::Player::Enums::BEIE_KEEP].id;
                    if (keep != 0) {
                        int const keepY = DAT_BuildingsState.buildings[keep].y;
                        int const keepX = DAT_BuildingsState.buildings[keep].x;
                        int const tile = DAT_ViewportRenderState.translationMatrix[keepY].addXgetTile + keepX + 6;
                        DAT_EntityState.spawnProjectileEntity(0, playerID, playerID, keepX * 8 + 55, keepY * 8,
                            DAT_TileMapState.DefaultHeightLayer[tile] + 90, keepX * 8 + 55, keepY * 8,
                            DAT_TileMapState.DefaultHeightLayer[tile] + 90, Map::Entities::ET_FLAG_4, 0);
                    }
                } else {
                    DAT_TileMapState.placeBuilding(playerID, x, y, Map::M_MAPPER_KEEP2, 7, 15);
                }
            }
        }

        // with mapU4Int0 set (meaning unknown) the first empty slot gets a keep and a flag on position 5's site
        if (DAT_GameCore.mapU4Int0 != 0) {
            for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                    && DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
                    DAT_GameState.mapAndTime.neutralKeepPlayerID = playerID;
                    DAT_TileMapState.buildingPlacementFail = Map::Buildings::Enums::BPFS_NONE;
                    DAT_TileMapState.placeBuilding(
                        playerID, keepPositions[5].x, keepPositions[5].y, Map::M_MAPPER_KEEP2, 7, 15);
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Game::Player::Enums::BEIE_KEEP].id = 0;
                    int const tile = DAT_ViewportRenderState.translationMatrix[keepPositions[5].y].addXgetTile
                        + keepPositions[5].x;
                    int const building = DAT_TileMapState.BuildingLayer[tile];
                    int const height = DAT_TileMapState.DefaultHeightLayer[tile] + 124;
                    DAT_BuildingsState.buildings[building].flagEntityID = (short)DAT_EntityState.spawnProjectileEntity(
                        0, playerID, 5, keepPositions[5].x * 8 + 55, keepPositions[5].y * 8, height,
                        keepPositions[5].x * 8 + 55, keepPositions[5].y * 8, height, Map::Entities::ET_FLAG_4, 0);
                    break;
                }
            }
        }

        int const startGold = DAT_RenderingDefinedData.StartGold[DAT_GameSynchronyState.skirmishGameIntensityType - 1];
        memcpy(DAT_GameState.mapAndTime.startGoods,
            &DAT_RenderingDefinedData.StartGoods[DAT_GameSynchronyState.skirmishGameIntensityType - 1],
            sizeof(DAT_GameState.mapAndTime.startGoods));
        // Match-driven: two tests that fall away (three identical arms) keep the gold read in front of the copy
        if (startGold > 12345678) {
            DAT_GameState.mapAndTime.startGoods[Game::Resources::RT_GOLD] = startGold;
        } else if (startGold > 87654321) {
            DAT_GameState.mapAndTime.startGoods[Game::Resources::RT_GOLD] = startGold;
        } else {
            DAT_GameState.mapAndTime.startGoods[Game::Resources::RT_GOLD] = startGold;
        }
        for (int i = 0; i < countof(DAT_GameState.mapAndTime.euroRecruitable); ++i) {
            DAT_GameState.mapAndTime.euroRecruitable[i] = 1;
            DAT_GameState.mapAndTime.mercRecruitable[i] = 1;
        }
        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            int advantage = 100;
            int troopSet;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                int const lordType = DAT_GameSynchronyState.getLordTypeForPlayer(playerID);
                advantage = DAT_RenderingDefinedData
                                .HumanAdvantageArray[DAT_GameSynchronyState.skirmishCurrentAdvantageBalance];
                if (lordType == 1) {
                    troopSet = 19;
                } else {
                    troopSet = 18;
                }
            } else if (DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                troopSet = DAT_GameState.playerDataArray[playerID].aiType - 1;
                advantage
                    = DAT_RenderingDefinedData.AIAdvantageArray[DAT_GameSynchronyState.skirmishCurrentAdvantageBalance];
            } else {
                troopSet = 0;
            }
            for (int i = 0; i < countof(DAT_GameState.mapAndTime.startingTroops[0]); ++i) {
                DAT_GameState.mapAndTime.startingTroops[playerID - 1][i]
                    = DAT_RenderingDefinedData
                          .StartingTroops[troopSet][DAT_GameSynchronyState.skirmishGameIntensityType - 1][i]
                    * advantage / 100;
            }
        }
        DAT_GameState.mapAndTime.startingPopularity = DAT_GameSynchronyState.skirmishDefaultPopularity * 10;

        DAT_TileMapState.prepareMap();
        DAT_WildlifeState.clearWildlifeState();
        DAT_GameSynchronyState.currentGameMode = gameMode;
        DAT_GameState.mapAndTime.rawDeerCount = DAT_UnitsState.getRawDeerCount();
        DAT_GameState.resetGameStateForNewMap();
        DAT_GameState.mapAndTime.militaryCampaignStage = 0;
        DAT_GameState.mapAndTime.militaryCampaignAttackTauntPlayed = 0;
        DAT_GameState.mapAndTime.militaryCampaignFlags = 0;
        DAT_GameState.mapAndTime.yearCopy = 0;
        DAT_GameState.mapAndTime.monthCopy = 0;
        DAT_GameState.mapAndTime.field3184_0x27de = 0;
        DAT_GameState.setMonthAndYear(6, 1181);
        DAT_GameState.mapAndTime.traderStayDuration = 4;
        DAT_GameState.mapAndTime.traderSpawnInterval = 4;
        DAT_GameState.mapAndTime.field1363_0x71c = 1;
        DAT_GameState.mapAndTime.field1364_0x720 = 0;
        DAT_GameState.mapAndTime.traderState = 0;
        DAT_GameState.mapAndTime.traderTimer = 0;

        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            if ((DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                    || DAT_GameSynchronyState.currentAIArray[playerID] != 0)
                && DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Game::Player::Enums::BEIE_KEEP].id != 0) {
                DAT_GameState.mapAndTime.playerKeepTile[playerID]
                    = DAT_BuildingsState
                          .buildings[DAT_GameState.playerDataArray[playerID]
                                  .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                  .id]
                          .currentTilePositionAdjusted;
            }
        }
        for (int resource = 0; resource < countof(DAT_GameState.mapAndTime.buyAndSalesPriceArray); ++resource) {
            DAT_GameState.mapAndTime.copyOfBuyAndSalesPrice[resource].buyPrice
                = DAT_GameState.mapAndTime.buyAndSalesPriceArray[resource].buyPrice
                = DAT_RenderingDefinedData.BuyPricePerResource[resource];
            DAT_GameState.mapAndTime.copyOfBuyAndSalesPrice[resource].salesPrice
                = DAT_GameState.mapAndTime.buyAndSalesPriceArray[resource].salesPrice
                = DAT_RenderingDefinedData.SalesPricePerResource[resource];
            DAT_GameState.mapAndTime.isResourceTradeable[resource] = 1;
            DAT_GameState.mapAndTime.unknownResouceFlagArray1[resource] = 0;
            DAT_GameState.mapAndTime.unknownResourceFlagArray2[resource] = 0;
        }
        if (DAT_GameSynchronyState.skirmishTechLevel <= 2) {
            DAT_GameState.mapAndTime.isResourceTradeable[Game::Resources::RT_FLOUR] = 0;
        }
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_0 = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_2 = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_4 = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_b = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_b = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_a = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_a = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = TRUE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_c = TRUE;
        OpenSHC::UI::MenuItems::LobbyMenu::SetAIPlayerNickNames();
        if (DAT_GameSynchronyState.currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER
            && DAT_GameSynchronyState.currentPlayerSlotID == 0) {
            DAT_GameState.playerDataArray[0].gameEndState = 1;
        }

        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                && DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
                DAT_GameSynchronyState.finalResults.active[playerID] = 0;
            } else {
                DAT_GameSynchronyState.finalResults.active[playerID] = 1;
                strcpy(DAT_GameSynchronyState.finalResults.names[playerID],
                    DAT_GameSynchronyState.DAT_PlayerNames[playerID]);
                DAT_GameSynchronyState.finalResults.finalGold[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalMaxPopulation[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalMaxGoodThings[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalMaxBadThings[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalBuildingsBurned[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalFoodProduced[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalWeaponsProduced[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalIronProduced[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalStoneProduced[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalWoodProduced[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalPitchProduced[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalKilledLords[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalTroopsKilledWeighted[playerID] = 0;
                DAT_GameSynchronyState.finalResults.finalBuildingsDestroyedWeighted[playerID] = 0;
                DAT_GameSynchronyState.finalResults.tail.tail2.field_0x0[playerID] = 0;
            }
        }
        for (int killer = 0; killer < countof(DAT_GameSynchronyState.finalResults.finalKillMatrix); ++killer) {
            for (int victim = 0; victim < countof(DAT_GameSynchronyState.finalResults.finalKillMatrix[0]); ++victim) {
                DAT_GameSynchronyState.finalResults.finalKillMatrix[killer][victim] = 0;
            }
        }
        DAT_GameSynchronyState.finalResults.tail.tail1.yearStart = DAT_GameState.mapAndTime.year;
        DAT_GameSynchronyState.finalResults.tail.tail1.monthStart = DAT_GameState.mapAndTime.month;

        DAT_TroopValueState.clearAttackInfo();
        DAT_AIVState.recomputeHeatmaps(1);
        DAT_AICState.recomputeAttackAIZone();
        for (playerID = 1; playerID < countof(DAT_GameState.mapAndTime.playerTeams); ++playerID) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                && DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                DAT_AIVState.recomputeAIAvailableGridTiles(playerID);
            }
        }
        DAT_VideoBikQueue.playNextStoredBinkVideo();

        DAT_GameState.mapAndTime.skirmishStrongWalls = DAT_GameSynchronyState.skirmishStrongWalls;
        DAT_GameState.mapAndTime.skirmishAlliances = DAT_GameSynchronyState.skirmishAlliances;
        DAT_GameState.mapAndTime.skirmishNoDogs = DAT_GameSynchronyState.skirmishNoDogs;
        DAT_GameState.mapAndTime.skirmishNoCowThrowing = DAT_GameSynchronyState.skirmishNoCowThrowing;
        DAT_GameState.mapAndTime.skirmishExtremeMode = DAT_GameSynchronyState.skirmishExtremeMode;
        DAT_GameState.mapAndTime.skirmishExtremeMode2 = DAT_GameSynchronyState.skirmishExtremeMode2;
        DAT_GameState.mapAndTime.skirmishNoRushTicks
            = DAT_RenderingDefinedData.NoRushTicks[DAT_GameSynchronyState.skirmishNoRushSetting];
        DAT_GameState.mapAndTime.skirmishNoRushTicksLeft = DAT_GameState.mapAndTime.skirmishNoRushTicks;
        DAT_GameState.mapAndTime.countUpTo201 = 0;
        DAT_MenuTextInputState.clearPreviousModalDialogs();
        DAT_GameSynchronyState.timeSkirmishGameStart = timeGetTime();
        DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = UI::Enums::BASMTT_HUNTERSHUT;
        DAT_MissionDefinedData.isCrusadeMissionIntroPrepared = false;
        if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_SELECT_CRUSADE
            || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_CRUSADE_MISSION_INTRO) {
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
        } else {
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 10000);
        }
        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        DAT_WindowAndDirectDraw.menuOverlayBltMode = 1;
        DWORD_00b95b1c = timeGetTime();
        DAT_00b960dc = 1;
        DAT_GameSynchronyState.recomputeHashesAndSendResync(0);
        DAT_GameSynchronyState.DAT_TwoIfNotHost = 0;
        for (int i = 0; i < countof(DAT_GameSynchronyState.isPlayerReady); ++i) {
            DAT_GameSynchronyState.isPlayerReady[i] = 0;
        }
        DAT_GameCore.timeSum_2 = timeGetTime();
        DAT_GameCore.gameDuration = 0;
        TIME_ReceivedMessage_2 = 0;
        DAT_00b960f8 = 0;
        INT_00b960f0 = 0;
    }

}
}
