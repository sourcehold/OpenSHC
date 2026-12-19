#include "../TileMapState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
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
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_LOW_WALL;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::DE::SHCDE::eSFX;
    using OpenSHC::Game::GameMode;
    using OpenSHC::Map::Entities::EntityType;
    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADER 0x00517790
    void TileMapState::processEntityDamageToBuildingCollateral(
        int tile, uint x, int y, int damage, int playerID, undefined4 unused, int unitID)
    {
        int baseTile = tile;
        int baseY = y;
        BOOLEnum spareOwnTeam = FALSE;
        if (playerID < 0) {
            playerID = -playerID;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
                spareOwnTeam = TRUE;
            }
        }

        for (int index = 0; index < 9; index++) {
            this->getTileForBrush(FALSE, index, &tile, &y, baseTile, baseY);
            int const brushTile = *(int volatile*)&tile;
            int const logic = this->LogicLayer[brushTile];
            if ((logic & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE)) == 0 && this->BuildingLayer[brushTile] == 0) {
                if ((logic & L_WALL_OR_GATEHOUSE) == 0 || (logic & L_STOCKPILE) != 0) {
                    continue;
                }
                int wallOwner = (this->WallOwnerLayer[brushTile] & OpenSHC::Map::LogicHelpers::WO_OWNER_MASK) + 1;
                if (spareOwnTeam != FALSE
                    && DAT_GameState.mapAndTime.playerTeams[playerID]
                        == DAT_GameState.mapAndTime.playerTeams[wallOwner]) {
                    continue;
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
                DAT_GameCore.battleIntensityAccumulator += damage * BDBI_PER_DAMAGE_POINT;
                for (int hit = 0; hit < damage; hit++) {
                    if (*(byte volatile*)&this->HeightLayer[brushTile] <= this->DefaultHeightLayer[brushTile]) {
                        DAT_EntityState.destroyEntitiesOnTile(brushTile);
                        this->LogicLayer[brushTile]
                            &= ~(L_WALL_OR_GATEHOUSE | L_CRENEL | L_STAIRS | L_LOW_WALL | L_CRENEL_MERLON);
                        byte& height = this->HeightLayer[brushTile];
                        height = this->DefaultHeightLayer[brushTile];
                        this->DamageLayer[brushTile] = 0;
                        DAT_PathFindingState.updatePathLinkagesInAllEightDirections(y, brushTile);
                        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
                        DAT_TileMapState.mapLayoutChanged = 1;
                        break;
                    }
                    this->HeightLayer[brushTile] -= 1;
                    char const& damageLevel = this->DamageLayer[brushTile];
                    if (damageLevel < 200) {
                        this->DamageLayer[brushTile] += 1;
                    }
                }
                continue;
            }

            int buildingID = this->BuildingLayer[brushTile];
            if (DAT_BuildingsState.buildings[buildingID].logicalState == OpenSHC::Map::Buildings::BLS_NONE
                || DAT_BuildingsState.buildings[buildingID].logicalState == OpenSHC::Map::Buildings::BLS_REMOVE) {
                continue;
            }
            if (DAT_BuildingsState.buildings[buildingID].currentHealth == 0) {
                continue;
            }
            int buildingType = DAT_BuildingsState.buildings[buildingID].buildingType;
            if (DAT_BuildingDefinedData.BuildingTypeHasHealth[buildingType] == 0) {
                continue;
            }
            if ((logic & (L_FARM_FIELD_WHEAT | L_FARM_FIELD_HOP | L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY)) != 0
                || (logic & L_STOCKPILE) != 0) {
                continue;
            }
            if (spareOwnTeam != FALSE
                && DAT_GameState.mapAndTime.playerTeams[playerID]
                    == DAT_GameState.mapAndTime.playerTeams[DAT_BuildingsState.buildings[buildingID].owner]) {
                continue;
            }

            DAT_BuildingsState.buildings[buildingID].currentHealth -= damage;
            DAT_GameCore.battleIntensityAccumulator += damage * BDBI_PER_DAMAGE_POINT;
            switch (buildingType) {
            case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
            case OpenSHC::Map::Buildings::BT_TOWER1:
            case OpenSHC::Map::Buildings::BT_TOWER2:
            case OpenSHC::Map::Buildings::BT_TOWER3:
            case OpenSHC::Map::Buildings::BT_TOWER4:
            case OpenSHC::Map::Buildings::BT_TOWER5:
                DAT_GameState.playerDataArray[DAT_BuildingsState.buildings[buildingID].owner].defensesDamagedByPlayer
                    = playerID;
            }
            if (unitID != 0) {
                if (DAT_GameState.mapAndTime.playerTeams[DAT_BuildingsState.buildings[buildingID].owner]
                    == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                    DAT_UnitsState.units[unitID].friendlyFireCounter += 1;
                } else {
                    DAT_UnitsState.units[unitID].friendlyFireCounter = 0;
                }
            }
            if (DAT_BuildingsState.buildings[buildingID].currentHealth > 0) {
                continue;
            }

            if (buildingType != OpenSHC::Map::Buildings::BT_TOWER5_DESTROYED
                && (buildingType <= OpenSHC::Map::Buildings::BT_TUNNEL_CONSTRUCTION
                    || buildingType > OpenSHC::Map::Buildings::BT_TOWER4_DESTROYED)) {
                int owner = DAT_BuildingsState.buildings[buildingID].owner;
                DAT_GameSynchronyState.finalResults.finalBuildingsBurned[playerID] += 1;
                DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[owner] += 1;
                DAT_GameState.playerDataArray[owner].attackedByPlayer[playerID].buildingsDestroyed += 1;
            }
            switch (buildingType) {
            case OpenSHC::Map::Buildings::BT_OILSMELTER:
            case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
            case OpenSHC::Map::Buildings::BT_TOWER1:
            case OpenSHC::Map::Buildings::BT_TOWER2:
            case OpenSHC::Map::Buildings::BT_TOWER3:
            case OpenSHC::Map::Buildings::BT_TOWER4:
            case OpenSHC::Map::Buildings::BT_TOWER5:
                DAT_AICState.playAnger2BikFromPlayerToPlayer(DAT_BuildingsState.buildings[buildingID].owner, playerID);
                break;
            default:
                DAT_AICState.playVictory2BikFromPlayerToPlayer(
                    DAT_BuildingsState.buildings[buildingID].owner, playerID);
            }

            int destroyedX;
            int destroyedY;
            BOOLEnum destroyNormally = TRUE;
            switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
            case OpenSHC::Map::Buildings::BT_TOWER1: {
                DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_LOOKOUT_TOWER);
                int towerOwner = DAT_BuildingsState.buildings[buildingID].owner;
                destroyedX = DAT_BuildingsState.buildings[buildingID].x;
                DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                destroyedY = DAT_BuildingsState.buildings[buildingID].y;
                DAT_BuildingsState.deleteBuilding(buildingID);
                this->placeBuilding(towerOwner, destroyedX, destroyedY, OpenSHC::Map::M_MAPPER_TOWER1_DESTROYED, 3, 15);
                destroyNormally = FALSE;
            } break;
            case OpenSHC::Map::Buildings::BT_TOWER2: {
                DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_PERIMETER_TOWER);
                int towerOwner = DAT_BuildingsState.buildings[buildingID].owner;
                destroyedX = DAT_BuildingsState.buildings[buildingID].x;
                DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                destroyedY = DAT_BuildingsState.buildings[buildingID].y;
                DAT_BuildingsState.deleteBuilding(buildingID);
                this->placeBuilding(towerOwner, destroyedX, destroyedY, OpenSHC::Map::M_MAPPER_TOWER2_DESTROYED, 4, 15);
                destroyNormally = FALSE;
            } break;
            case OpenSHC::Map::Buildings::BT_TOWER3: {
                DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_DEFENSE_TURRET);
                int towerOwner = DAT_BuildingsState.buildings[buildingID].owner;
                destroyedX = DAT_BuildingsState.buildings[buildingID].x;
                DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                destroyedY = DAT_BuildingsState.buildings[buildingID].y;
                DAT_BuildingsState.deleteBuilding(buildingID);
                this->placeBuilding(towerOwner, destroyedX, destroyedY, OpenSHC::Map::M_MAPPER_TOWER3_DESTROYED, 5, 15);
                destroyNormally = FALSE;
            } break;
            case OpenSHC::Map::Buildings::BT_TOWER4: {
                DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_SQUARE_TOWER);
                int towerOwner = DAT_BuildingsState.buildings[buildingID].owner;
                destroyedX = DAT_BuildingsState.buildings[buildingID].x;
                DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                destroyedY = DAT_BuildingsState.buildings[buildingID].y;
                DAT_BuildingsState.deleteBuilding(buildingID);
                this->placeBuilding(towerOwner, destroyedX, destroyedY, OpenSHC::Map::M_MAPPER_TOWER4_DESTROYED, 6, 15);
                destroyNormally = FALSE;
            } break;
            case OpenSHC::Map::Buildings::BT_TOWER5: {
                DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_ROUND_TOWER);
                int towerOwner = DAT_BuildingsState.buildings[buildingID].owner;
                destroyedX = DAT_BuildingsState.buildings[buildingID].x;
                DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                destroyedY = DAT_BuildingsState.buildings[buildingID].y;
                DAT_BuildingsState.deleteBuilding(buildingID);
                this->placeBuilding(towerOwner, destroyedX, destroyedY, OpenSHC::Map::M_MAPPER_TOWER5_DESTROYED, 6, 15);
                destroyNormally = FALSE;
            } break;
            case OpenSHC::Map::Buildings::BT_OILSMELTER: {
                int oilAmount = DAT_BuildingsState.buildings[buildingID].resources[OpenSHC::Game::Resources::RT_PITCH];
                if (oilAmount == 0) {
                    break;
                }
                int smelterOwner = DAT_BuildingsState.buildings[buildingID].owner;
                uint smelterTile = DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted;
                destroyedX = DAT_BuildingsState.buildings[buildingID].x;
                DAT_BuildingsState.buildings[buildingID].noRubble = 0;
                destroyedY = DAT_BuildingsState.buildings[buildingID].y;
                DAT_BuildingsState.deleteBuilding(buildingID);
                if (oilAmount <= OSDF_MAX_PITCH_FOR_SMALL_FIRE) {
                    OpenSHC::Map::Entities::SetPlaceOnFire(smelterOwner, destroyedX * 8 + 16, destroyedY * 8 + 16,
                        DAT_TileMapState.HeightLayer[smelterTile], OSDF_SMALL_FIRE_STRENGTH);
                } else {
                    OpenSHC::Map::Entities::SetPlaceOnFire(smelterOwner, destroyedX * 8 + 16, destroyedY * 8 + 16,
                        DAT_TileMapState.HeightLayer[smelterTile], OSDF_LARGE_FIRE_STRENGTH);
                    DAT_EntityState.spawnProjectileEntity(0, smelterOwner, 0, destroyedX * 8 + 16, destroyedY * 8 + 16,
                        DAT_TileMapState.HeightLayer[smelterTile], 0, 0, 0, OpenSHC::Map::Entities::ET_EXPLOSION, 0);
                }
                DAT_SFXState.playSFXAtLocation(destroyedX, destroyedY, OpenSHC::DE::SHCDE::FX_IGNITE_PITCH);
                destroyNormally = FALSE;
            } break;
            case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL: {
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
                destroyedX = DAT_BuildingsState.buildings[buildingID].x;
                destroyedY = DAT_BuildingsState.buildings[buildingID].y;
                DAT_BuildingsState.processDamageToUnitsOnBuilding(buildingID, TCUD_GATEHOUSE);
                this->showNoRubbleWhenDestroyingBuilding
                    = DAT_BuildingDefinedData
                          .BuildingShowRubbleWhenDestroyed[DAT_BuildingsState.buildings[buildingID].buildingType]
                    == 0;
                DAT_BuildingsState.destroyBuilding(buildingID);
                DAT_SFXState.playSFXAtLocation(destroyedX, destroyedY, OpenSHC::DE::SHCDE::FX_TOWER_SMASH);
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
                destroyNormally = FALSE;
            } break;
            }
            if (destroyNormally != FALSE) {
                int destroyedType = DAT_BuildingsState.buildings[buildingID].buildingType;
                int destroyedOwner = DAT_BuildingsState.buildings[buildingID].owner;
                this->showNoRubbleWhenDestroyingBuilding
                    = DAT_BuildingDefinedData.BuildingShowRubbleWhenDestroyed[destroyedType] == 0;
                DAT_BuildingsState.destroyBuilding(buildingID);
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                    DAT_BuildingsState.buildings[buildingID].y, OpenSHC::DE::SHCDE::FX_BUILDING_SMASH);
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                    && playerID == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_GameState.mapAndTime.playerTeams[destroyedOwner]
                        != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                    && DAT_GameCore.genieVoiceActive != FALSE) {
                    if (destroyedType == OpenSHC::Map::Buildings::BT_GRANARY
                        || destroyedType == OpenSHC::Map::Buildings::BT_ARMORY) {
                        DAT_SFXState.playWAVSFX(s_Genie_23_wav_005ab91c);
                    }
                    if (destroyedType == OpenSHC::Map::Buildings::BT_MERCENARYPOST
                        || destroyedType == OpenSHC::Map::Buildings::BT_BARRACKS) {
                        DAT_SFXState.playWAVSFX(s_Genie_24_wav_005ab90c);
                    }
                }
            }
        }
        DAT_PathFindingState.updateWalkAndPathLayer(9, x, baseY);
    }

}
}
