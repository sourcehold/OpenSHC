#include "../TileMapState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

// The gatehouses' tower-smash call has its own copy in the original. MSVC merges it into the towers' identical
// one, so it goes through another name for playSFXAtLocation, which the linker resolves to it.
namespace MatchAlias {
namespace processDamageToBuilding {
    struct SFXState {
        void playSFXAtLocation(int x, int y, OpenSHC::DE::SHCDE::eSFX sfx);
    };
}
}
#pragma comment(linker,                                                                                                \
    "/alternatename:?playSFXAtLocation@SFXState@processDamageToBuilding@MatchAlias@@QAEXHHW4eSFX@SHCDE@DE@OpenSHC@@@Z=?playSFXAtLocation@SFXState@SFX@Audio@OpenSHC@@QAEXHHW4eSFX@SHCDE@DE@4@@Z")

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_LOW_WALL;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::DE::SHCDE::eSFX;
    using OpenSHC::Game::GameMode;
    using OpenSHC::Map::Entities::EntityType;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT;
    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00516F00
    // FUNCTION: STRONGHOLDCRUSADER 0x00516B80
    BOOLEnum TileMapState::processDamageToBuilding(int tile, uint xPosition, uint yPosition, int damageUnk,
        int suppressDamage, int playerID, BOOLEnum aiBuildDelayRelated, int unitID)
    {
        BOOLEnum destroyed = FALSE;
        BOOLEnum replaced = FALSE;
        // Dead address-taking: destroyed lives in its stack slot, as in the original.
        if (false) {
            void keepInMemory(BOOLEnum*);
            keepInMemory(&destroyed);
        }
        BOOLEnum spareOwnTeam = FALSE;
        if (playerID < 0) {
            playerID = -playerID;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
                spareOwnTeam = TRUE;
            }
        }

        uint logic = this->LogicLayer[tile];
        if ((logic & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE)) != 0 || this->BuildingLayer[tile] != 0) {
            int buildingID = this->BuildingLayer[tile];
            if (DAT_BuildingsState.buildings[buildingID].logicalState == OpenSHC::Map::Buildings::BLS_NONE) {
                return TRUE;
            }
            if (DAT_BuildingsState.buildings[buildingID].logicalState == OpenSHC::Map::Buildings::BLS_REMOVE) {
                return TRUE;
            }
            if (DAT_BuildingsState.buildings[buildingID].currentHealth == 0) {
                return TRUE;
            }
            DAT_GameCore.battleIntensityAccumulator += damageUnk * BDBI_PER_DAMAGE_POINT;
            if (DAT_BuildingDefinedData.BuildingTypeHasHealth[DAT_BuildingsState.buildings[buildingID].buildingType]
                == 0) {
                return TRUE;
            }
            if ((this->LogicLayer[tile]
                    & (L_FARM_FIELD_WHEAT | L_FARM_FIELD_HOP | L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY))
                != 0) {
                return TRUE;
            }
            if (spareOwnTeam != FALSE
                && DAT_GameState.mapAndTime.playerTeams[playerID]
                    == DAT_GameState.mapAndTime.playerTeams[DAT_BuildingsState.buildings[buildingID].owner]) {
                return FALSE;
            }
            DAT_BuildingsState.buildings[buildingID].currentHealth -= damageUnk;

            if (aiBuildDelayRelated == TRUE
                && (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
                    || DAT_BuildingsState.buildings[buildingID].buildingType
                        == OpenSHC::Map::Buildings::BT_GATEHOUSESMALL)) {
                int bridge = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                    DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                    DAT_BuildingsState.buildings[buildingID].widthOrHeight, OpenSHC::Map::Buildings::BT_DRAWBRIDGE, 0);
                if (bridge != 0) {
                    if (DAT_BuildingDefinedData
                            .BuildingShowRubbleWhenDestroyed[DAT_BuildingsState.buildings[bridge].buildingType]
                        != 0) {
                        this->showNoRubbleWhenDestroyingBuilding = FALSE;
                    } else {
                        this->showNoRubbleWhenDestroyingBuilding = TRUE;
                    }
                    DAT_BuildingsState.destroyBuilding(bridge);
                    int second
                        = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                            DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                            DAT_BuildingsState.buildings[buildingID].widthOrHeight,
                            OpenSHC::Map::Buildings::BT_DRAWBRIDGE, bridge);
                    if (second != 0) {
                        this->showNoRubbleWhenDestroyingBuilding
                            = DAT_BuildingDefinedData
                                  .BuildingShowRubbleWhenDestroyed[DAT_BuildingsState.buildings[second].buildingType]
                            == 0;
                        DAT_BuildingsState.destroyBuilding(second);
                    }
                }
            }

            switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
            case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
            case OpenSHC::Map::Buildings::BT_TOWER1:
            case OpenSHC::Map::Buildings::BT_TOWER2:
            case OpenSHC::Map::Buildings::BT_TOWER3:
            case OpenSHC::Map::Buildings::BT_TOWER4:
            case OpenSHC::Map::Buildings::BT_TOWER5:
                DAT_GameState.playerDataArray[DAT_BuildingsState.buildings[buildingID].owner].defensesDamagedByPlayer
                    = playerID;
                break;
            default:
                break;
            }
            if (unitID != 0) {
                if (DAT_GameState.mapAndTime.playerTeams[DAT_BuildingsState.buildings[buildingID].owner]
                    == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                    DAT_UnitsState.units[unitID].friendlyFireCounter += 1;
                } else {
                    DAT_UnitsState.units[unitID].friendlyFireCounter = 0;
                }
            }

            short remaining = DAT_BuildingsState.buildings[buildingID].currentHealth;
            if (remaining <= 0) {
                if (DAT_BuildingsState.buildings[buildingID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    OpenSHC::Audio::SFX::VersionUpgradeDestroyedBuildingCountData(1);
                }
                int owner = DAT_BuildingsState.buildings[buildingID].owner;
                if (aiBuildDelayRelated == TRUE && DAT_GameState.playerDataArray[owner].resourceRebuildDelay == 0) {
                    DAT_GameState.playerDataArray[owner].resourceRebuildDelay = 1;
                }
                int destroyedType = DAT_BuildingsState.buildings[buildingID].buildingType;
                if (destroyedType != OpenSHC::Map::Buildings::BT_TOWER5_DESTROYED
                    && (destroyedType <= OpenSHC::Map::Buildings::BT_TUNNEL_CONSTRUCTION
                        || destroyedType > OpenSHC::Map::Buildings::BT_TOWER4_DESTROYED)) {
                    DAT_GameSynchronyState.finalResults.finalBuildingsBurned[playerID] += 1;
                    DAT_GameSynchronyState.finalResults.finalBuildingsDestroyedWeighted[playerID]
                        += DAT_BuildingDefinedData.BuildingDestroyedScoreWeight[destroyedType];
                    DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[owner] += 1;
                    DAT_GameState.playerDataArray[owner].attackedByPlayer[playerID].buildingsDestroyed += 1;
                }
                // One variable for the owner in the video arms, the tower arms and the rubble block; each arm reads
                // the field again. The original stores it before each call there and keeps it in one stack slot.
                int buildingOwner;
                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case OpenSHC::Map::Buildings::BT_OILSMELTER:
                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                case OpenSHC::Map::Buildings::BT_TOWER1:
                case OpenSHC::Map::Buildings::BT_TOWER2:
                case OpenSHC::Map::Buildings::BT_TOWER3:
                case OpenSHC::Map::Buildings::BT_TOWER4:
                case OpenSHC::Map::Buildings::BT_TOWER5:
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    DAT_AICState.playAnger2BikFromPlayerToPlayer(buildingOwner, playerID);
                    break;
                default:
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    DAT_AICState.playVictory2BikFromPlayerToPlayer(buildingOwner, playerID);
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                    && playerID == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_GameState.mapAndTime.playerTeams[buildingOwner]
                        != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                    && (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_TOWER4
                        || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_TOWER5
                        || DAT_BuildingsState.buildings[buildingID].buildingType
                            == OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
                        || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_CHURCH
                        || DAT_BuildingsState.buildings[buildingID].buildingType
                            == OpenSHC::Map::Buildings::BT_CATHEDRAL)
                    && DAT_SoundSystemState.shouldSoundXNotBePlaying() == FALSE) {
                    SEC_RNG.nextRandomNumber1();
                    if (DAT_GameCore.genieVoiceActive != FALSE) {
                        DAT_SFXState.playWAVSFX(s_Genie_36_wav_005ab92c);
                    }
                }

                BOOLEnum destroyNormally = TRUE;
                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case OpenSHC::Map::Buildings::BT_TOWER1: {
                    DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_LOOKOUT_TOWER);
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    int towerX = DAT_BuildingsState.buildings[buildingID].x;
                    DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                    int towerY = DAT_BuildingsState.buildings[buildingID].y;
                    DAT_BuildingsState.deleteBuilding(buildingID);
                    this->placeBuilding(buildingOwner, towerX, towerY, OpenSHC::Map::M_MAPPER_TOWER1_DESTROYED, 3, 15);
                    DAT_SFXState.playSFXAtLocation(towerX, towerY, OpenSHC::DE::SHCDE::FX_TOWER_SMASH);
                    // Match-driven: three identical arms. The tests and two of the three copies are removed by
                    // the late merges, but the copies count as references of replaced when the stack slots are
                    // laid out, which puts it below destroyed as in the original (this arm and the next).
                    if (DAT_PathFindingState.toggleUpdateSeparateAreaTileMap == 23456) {
                        replaced = TRUE;
                        destroyNormally = FALSE;
                    } else if (DAT_TileMapState.mapLayoutChanged == 12345) {
                        replaced = TRUE;
                        destroyNormally = FALSE;
                    } else {
                        replaced = TRUE;
                        destroyNormally = FALSE;
                    }
                } break;
                case OpenSHC::Map::Buildings::BT_TOWER2: {
                    DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_PERIMETER_TOWER);
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    int towerX = DAT_BuildingsState.buildings[buildingID].x;
                    DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                    int towerY = DAT_BuildingsState.buildings[buildingID].y;
                    DAT_BuildingsState.deleteBuilding(buildingID);
                    this->placeBuilding(buildingOwner, towerX, towerY, OpenSHC::Map::M_MAPPER_TOWER2_DESTROYED, 4, 15);
                    DAT_SFXState.playSFXAtLocation(towerX, towerY, OpenSHC::DE::SHCDE::FX_TOWER_SMASH);
                    if (DAT_PathFindingState.toggleUpdateSeparateAreaTileMap == 23456) {
                        replaced = TRUE;
                        destroyNormally = FALSE;
                    } else if (DAT_TileMapState.mapLayoutChanged == 12345) {
                        replaced = TRUE;
                        destroyNormally = FALSE;
                    } else {
                        replaced = TRUE;
                        destroyNormally = FALSE;
                    }
                } break;
                case OpenSHC::Map::Buildings::BT_TOWER3: {
                    DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_DEFENSE_TURRET);
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    int towerX = DAT_BuildingsState.buildings[buildingID].x;
                    DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                    int towerY = DAT_BuildingsState.buildings[buildingID].y;
                    DAT_BuildingsState.deleteBuilding(buildingID);
                    this->placeBuilding(buildingOwner, towerX, towerY, OpenSHC::Map::M_MAPPER_TOWER3_DESTROYED, 5, 15);
                    DAT_SFXState.playSFXAtLocation(towerX, towerY, OpenSHC::DE::SHCDE::FX_TOWER_SMASH);
                    replaced = TRUE;
                    destroyNormally = FALSE;
                } break;
                case OpenSHC::Map::Buildings::BT_TOWER4: {
                    DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_SQUARE_TOWER);
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    int towerX = DAT_BuildingsState.buildings[buildingID].x;
                    DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                    int towerY = DAT_BuildingsState.buildings[buildingID].y;
                    DAT_BuildingsState.deleteBuilding(buildingID);
                    this->placeBuilding(buildingOwner, towerX, towerY, OpenSHC::Map::M_MAPPER_TOWER4_DESTROYED, 6, 15);
                    DAT_SFXState.playSFXAtLocation(towerX, towerY, OpenSHC::DE::SHCDE::FX_TOWER_SMASH);
                    replaced = TRUE;
                    destroyNormally = FALSE;
                } break;
                case OpenSHC::Map::Buildings::BT_TOWER5: {
                    DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_ROUND_TOWER);
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    int towerX = DAT_BuildingsState.buildings[buildingID].x;
                    DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                    int towerY = DAT_BuildingsState.buildings[buildingID].y;
                    DAT_BuildingsState.deleteBuilding(buildingID);
                    this->placeBuilding(buildingOwner, towerX, towerY, OpenSHC::Map::M_MAPPER_TOWER5_DESTROYED, 6, 15);
                    DAT_SFXState.playSFXAtLocation(towerX, towerY, OpenSHC::DE::SHCDE::FX_TOWER_SMASH);
                    replaced = TRUE;
                    destroyNormally = FALSE;
                } break;
                case OpenSHC::Map::Buildings::BT_OILSMELTER: {
                    int oilAmount
                        = DAT_BuildingsState.buildings[buildingID].resources[OpenSHC::Game::Resources::RT_PITCH];
                    if (oilAmount == 0) {
                        break;
                    }
                    int smelterX = DAT_BuildingsState.buildings[buildingID].x;
                    int smelterOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    uint smelterTile = DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted;
                    DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                    int smelterY = DAT_BuildingsState.buildings[buildingID].y;
                    DAT_BuildingsState.deleteBuilding(buildingID);
                    if (oilAmount <= OSDF_MAX_PITCH_FOR_SMALL_FIRE) {
                        OpenSHC::Map::Entities::SetPlaceOnFire(smelterOwner, smelterX * 8 + 16, smelterY * 8 + 16,
                            DAT_TileMapState.HeightLayer[smelterTile], OSDF_SMALL_FIRE_STRENGTH);
                    } else {
                        OpenSHC::Map::Entities::SetPlaceOnFire(smelterOwner, smelterX * 8 + 16, smelterY * 8 + 16,
                            DAT_TileMapState.HeightLayer[smelterTile], OSDF_LARGE_FIRE_STRENGTH);
                        DAT_EntityState.spawnProjectileEntity(0, smelterOwner, 0, smelterX * 8 + 16, smelterY * 8 + 16,
                            DAT_TileMapState.HeightLayer[smelterTile], 0, 0, 0, OpenSHC::Map::Entities::ET_EXPLOSION,
                            0);
                    }
                    DAT_SFXState.playSFXAtLocation(smelterX, smelterY, OpenSHC::DE::SHCDE::FX_IGNITE_PITCH);
                    destroyed = TRUE;
                    destroyNormally = FALSE;
                } break;
                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL: {
                    int bridge
                        = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                            DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                            DAT_BuildingsState.buildings[buildingID].widthOrHeight,
                            OpenSHC::Map::Buildings::BT_DRAWBRIDGE, 0);
                    if (bridge != 0) {
                        if (DAT_BuildingDefinedData
                                .BuildingShowRubbleWhenDestroyed[DAT_BuildingsState.buildings[bridge].buildingType]
                            != 0) {
                            this->showNoRubbleWhenDestroyingBuilding = FALSE;
                        } else {
                            this->showNoRubbleWhenDestroyingBuilding = TRUE;
                        }
                        DAT_BuildingsState.destroyBuilding(bridge);
                        int second
                            = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                                DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                                DAT_BuildingsState.buildings[buildingID].widthOrHeight,
                                OpenSHC::Map::Buildings::BT_DRAWBRIDGE, bridge);
                        if (second != 0) {
                            this->showNoRubbleWhenDestroyingBuilding
                                = DAT_BuildingDefinedData.BuildingShowRubbleWhenDestroyed
                                      [DAT_BuildingsState.buildings[second].buildingType]
                                == 0;
                            DAT_BuildingsState.destroyBuilding(second);
                        }
                    }
                    int gateX = DAT_BuildingsState.buildings[buildingID].x;
                    int gateY = DAT_BuildingsState.buildings[buildingID].y;
                    DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_GATEHOUSE);
                    this->showNoRubbleWhenDestroyingBuilding
                        = DAT_BuildingDefinedData
                              .BuildingShowRubbleWhenDestroyed[DAT_BuildingsState.buildings[buildingID].buildingType]
                        == 0;
                    DAT_BuildingsState.destroyBuilding(buildingID);
                    reinterpret_cast<MatchAlias::processDamageToBuilding::SFXState*>(&DAT_SFXState)
                        ->playSFXAtLocation(gateX, gateY, OpenSHC::DE::SHCDE::FX_TOWER_SMASH);
                    destroyed = TRUE;
                    destroyNormally = FALSE;
                } break;
                case OpenSHC::Map::Buildings::BT_TUNNEL: {
                    int tunneller = DAT_BuildingsState.buildings[buildingID].unitRefID;
                    if (DAT_UnitsState.units[tunneller].state.tunneler
                        != OpenSHC::Map::Units::States::UST_ENTERING_TUNNEL) {
                        DAT_UnitsState.units[tunneller].totalSizeOfPathPlan
                            = DAT_UnitsState.units[tunneller].currentIndexInPathPlan;
                        DAT_UnitsState.applyTunnelDamageAlongPathPlan(tunneller);
                    }
                    DAT_UnitsState.units[tunneller].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitsState.units[tunneller].disappearFadeAlphaCountdown = 32;
                    DAT_UnitsState.units[tunneller].updateTickTracker = 32;
                } break;
                case OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED: {
                    int rider = DAT_BuildingsState.buildings[buildingID].unitRefID;
                    if (rider != 0
                        && DAT_BuildingsState.buildings[buildingID].unitRefUID == DAT_UnitsState.units[rider].uid) {
                        DAT_UnitsState.units[rider].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                        DAT_UnitsState.units[rider].disappearFadeAlphaCountdown = 0;
                        DAT_UnitsState.units[rider].updateTickTracker = 0;
                        DAT_UnitsState.units[rider].workplaceBuildingID_1 = 0;
                    }
                    DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                    DAT_BuildingsState.deleteBuilding(buildingID);
                    destroyed = TRUE;
                    destroyNormally = FALSE;
                } break;
                }
                // Written once for the five towers: with the store in each arm the compiler keeps the constant
                // TRUE in a register for the two stores.
                if (replaced != FALSE) {
                    destroyed = TRUE;
                }
                if (destroyNormally != FALSE) {
                    int rubbleType = DAT_BuildingsState.buildings[buildingID].buildingType;
                    buildingOwner = DAT_BuildingsState.buildings[buildingID].owner;
                    this->showNoRubbleWhenDestroyingBuilding
                        = DAT_BuildingDefinedData.BuildingShowRubbleWhenDestroyed[rubbleType] == 0;
                    DAT_BuildingsState.destroyBuilding(buildingID);
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                        DAT_BuildingsState.buildings[buildingID].y, OpenSHC::DE::SHCDE::FX_BUILDING_SMASH);
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && playerID == DAT_GameSynchronyState.currentPlayerSlotID
                        && DAT_GameState.mapAndTime.playerTeams[buildingOwner]
                            != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                        && DAT_GameCore.genieVoiceActive != FALSE) {
                        if (rubbleType == OpenSHC::Map::Buildings::BT_GRANARY
                            || rubbleType == OpenSHC::Map::Buildings::BT_ARMORY) {
                            DAT_SFXState.playWAVSFX(s_Genie_23_wav_005ab91c);
                        }
                        if (rubbleType == OpenSHC::Map::Buildings::BT_MERCENARYPOST
                            || rubbleType == OpenSHC::Map::Buildings::BT_BARRACKS) {
                            DAT_SFXState.playWAVSFX(s_Genie_24_wav_005ab90c);
                        }
                    }
                    destroyed = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[buildingID].buildingType
                == OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED) {
                int rider = DAT_BuildingsState.buildings[buildingID].unitRefID;
                if (rider != 0 && DAT_BuildingsState.buildings[buildingID].unitRefUID == DAT_UnitsState.units[rider].uid
                    && DAT_BuildingsState.buildings[buildingID].maxHealth != 0) {
                    DAT_UnitsState.units[rider].health = (remaining * DAT_UnitsState.units[rider].maxHealth)
                        / DAT_BuildingsState.buildings[buildingID].maxHealth;
                }
            }
        } else {
            if ((logic & L_WALL_OR_GATEHOUSE) == 0) {
                destroyed = TRUE;
            } else {
                if ((logic & L_STOCKPILE) != 0) {
                    return FALSE;
                }
                int wallOwner = (this->WallOwnerLayer[tile] & OpenSHC::Map::LogicHelpers::WO_OWNER_MASK) + 1;
                if (spareOwnTeam != FALSE
                    && DAT_GameState.mapAndTime.playerTeams[playerID]
                        == DAT_GameState.mapAndTime.playerTeams[wallOwner]) {
                    return FALSE;
                }
                DAT_GameState.playerDataArray[wallOwner].defensesDamagedByPlayer = playerID;
                if (unitID != 0) {
                    if (DAT_GameState.mapAndTime.playerTeams[wallOwner]
                        == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                        DAT_UnitsState.units[unitID].friendlyFireCounter += 1;
                    } else {
                        DAT_UnitsState.units[unitID].friendlyFireCounter = 0;
                    }
                }
                this->countLogicPropertyInSurroundingTiles(
                    tile, yPosition, L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE);
                if (this->DAT_CardinalTilesAroundTile <= WDBN_MAX_NEIGHBOURS_FOR_BONUS) {
                    damageUnk += damageUnk / WDBN_BONUS_DIVISOR;
                } else if (this->DAT_CardinalTilesAroundTile > WDBN_MIN_NEIGHBOURS_FOR_REDUCTION) {
                    damageUnk /= WDBN_REDUCTION_DIVISOR;
                }
                if (suppressDamage != 0) {
                    damageUnk = 0;
                }
                DAT_TroopValueState.attackInfo.buildingDamageEventCount += 1;
                DAT_GameCore.battleIntensityAccumulator += damageUnk * BDBI_PER_DAMAGE_POINT;
                if (suppressDamage == 0 && (this->LogicLayer[tile] & L_LOW_WALL) == 0 && this->DamageLayer[tile] == 0
                    && this->HeightLayer[tile] > this->DefaultHeightLayer[tile] + WFHT_MIN_HEIGHT_ABOVE_GROUND) {
                    this->HeightLayer[tile] -= WFHT_HEIGHT_LOST;
                }
                for (int hit = 0; hit < damageUnk; hit++) {
                    if (this->HeightLayer[tile] <= this->DefaultHeightLayer[tile]) {
                        DAT_EntityState.destroyEntitiesOnTile(tile);
                        this->LogicLayer[tile]
                            &= ~(L_WALL_OR_GATEHOUSE | L_CRENEL | L_STAIRS | L_LOW_WALL | L_CRENEL_MERLON);
                        this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
                        this->DamageLayer[tile] = 0;
                        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
                        DAT_TileMapState.mapLayoutChanged = 1;
                        destroyed = TRUE;
                        break;
                    }
                    this->HeightLayer[tile] -= 1;
                    if (this->DamageLayer[tile] < 200) {
                        this->DamageLayer[tile] += 1;
                    }
                }
                DAT_PathFindingState.updatePathLinkagesInAllEightDirections(yPosition, tile);
            }
        }
        DAT_PathFindingState.updateWalkAndPathLayer(7, xPosition, yPosition);
        return replaced ? FALSE : destroyed;
    }

}
}
