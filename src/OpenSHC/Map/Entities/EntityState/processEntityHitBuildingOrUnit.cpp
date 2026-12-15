#include "../EntityState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using DE::SHCDE::eSFX;
        using Game::GameMode2;
        using Map::MappersEnum;
        using Map::Buildings::BuildingType;
        using Map::Buildings::BuildingTypeShort;
        using Map::Entities::EntityType;
        using Map::Units::UnitType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00407190
        undefined4 EntityState::processEntityHitBuildingOrUnit(int entityID)
        {
            this->entityArray[entityID].xPosition = this->entityArray[entityID].microX / 8;
            this->entityArray[entityID].yPosition = this->entityArray[entityID].microY / 8;
            uint const y = this->entityArray[entityID].yPosition;
            uint const x = this->entityArray[entityID].xPosition;
            int const tile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            int result = 1;
            this->entityArray[entityID].tile = tile;
            if (this->entityArray[entityID].entityType == Map::Entities::ET_SEAGULLUnk) {
                if (x <= 399 && y <= 399 && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * 400 + x] != 0
                    && !(DAT_TileMapState::instance.LogicLayer[tile]
                        & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                    && this->entityArray[entityID].height > 0) {
                    this->entityArray[entityID].nextEntityOnThisTileByID = DAT_TileMapState::instance.EntityLayer[tile];
                    DAT_TileMapState::instance.EntityLayer[tile] = entityID;
                    return 1;
                }
                this->entityArray[entityID].tile = 0;
                return 0;
            }
            if (x > 399 || y > 399) {
                this->entityArray[entityID].logicalState = Enums::ELS_REMOVE;
                return 0;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * 400 + x] == 0) {
                this->entityArray[entityID].logicalState = Enums::ELS_REMOVE;
                return 0;
            }
            if (DAT_TileMapState::instance.LogicLayer[tile] & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE)) {
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::markEntityDestroyed, this)(entityID);
                return 0;
            }
            switch (this->entityArray[entityID].entityType) {
            case Map::Entities::ET_FLAG_1:
            case Map::Entities::ET_FLAG_4:
            case Map::Entities::ET_FLAG_2:
            case Map::Entities::ET_FLAG_3:
            case Map::Entities::ET_BRAZIER:
            case Map::Entities::ET_HEADS_ON_SPIKES:
                DAT_TileMapState::instance.MiscDisplayLayer[tile]
                    = DAT_TileMapState::instance.MiscDisplayLayer[tile] | LogicHelpers::MD_DECORATION_ENTITY;
                if (this->entityArray[entityID].entityType != Map::Entities::ET_BRAZIER
                    && this->entityArray[entityID].entityType != Map::Entities::ET_HEADS_ON_SPIKES) {
                    int const flagTile = this->entityArray[entityID].tile;
                    uint const flags = DAT_TileMapState::instance.LogicLayer[flagTile];
                    if (flags != 0) {
                        if (DAT_TileMapState::instance.DamageLayer[flagTile] != 0) {
                            if (flags & LogicHelpers::L_CRENEL_VARIATIONUnk) {
                                this->entityArray[entityID].height
                                    = DAT_TileMapState::instance.HeightLayer[flagTile] + 20;
                            } else if (flags & LogicHelpers::L_CRENEL) {
                                this->entityArray[entityID].height
                                    = DAT_TileMapState::instance.HeightLayer[flagTile] + 10;
                            } else {
                                this->entityArray[entityID].height = DAT_TileMapState::instance.HeightLayer[flagTile];
                            }
                        }
                    } else if (DAT_TileMapState::instance.BuildingLayer[flagTile] == 0) {
                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::markEntityDestroyed, this)(entityID);
                    }
                } else {
                    int const brazierTile = this->entityArray[entityID].tile;
                    int const building = DAT_TileMapState::instance.BuildingLayer[brazierTile];
                    if (building != 0) {
                        switch (DAT_BuildingsState::instance.buildings[building].buildingType) {
                        case Map::Buildings::BT_STONEKEEP:
                        case Map::Buildings::BT_STRONGHOLD:
                        case Map::Buildings::BT_KEEPFOUR:
                        case Map::Buildings::BT_KEEPFIVE:
                        case Map::Buildings::BT_GATEHOUSELARGE:
                        case Map::Buildings::BT_GATEHOUSESMALL:
                        case Map::Buildings::BT_TOWER1:
                        case Map::Buildings::BT_TOWER2:
                        case Map::Buildings::BT_TOWER3:
                        case Map::Buildings::BT_TOWER4:
                        case Map::Buildings::BT_TOWER5:
                            this->entityArray[entityID].height = MACRO_CALL_MEMBER(
                                Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(brazierTile);
                            goto linkEntity;
                        }
                    } else if (DAT_TileMapState::instance.LogicLayer[brazierTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) {
                        if (DAT_TileMapState::instance.DamageLayer[brazierTile] != 0) {
                            this->entityArray[entityID].height
                                = DAT_TileMapState::instance.HeightLayer[brazierTile] + 15;
                        } else {
                            this->entityArray[entityID].height = DAT_TileMapState::instance.HeightLayer[brazierTile];
                        }
                        goto linkEntity;
                    }
                    if (DAT_GameCore::instance.gameMode_2 == Game::GM_SIEGE_THAT) {
                        int stone;
                        int gold;
                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::getBuildingCost,
                            DAT_BuildingsState::ptr)(Map::M_MAPPER_BRAZIER, &stone, &gold);
                        DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .startResources[15] += gold;
                    }
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::markEntityDestroyed, this)(entityID);
                }
                goto linkEntity;
            }
            {
                int unit = DAT_TileMapState::instance.UnitLayer[tile];
                if (this->entityArray[entityID].entityType != Map::Entities::ET_ARROW_AND_DEFAULT
                    || this->entityArray[entityID].rng_2 != 2) {
                    if (this->entityArray[entityID].entityType == Map::Entities::ET_COW_POISON_CLOUD
                        || this->entityArray[entityID].entityType == Map::Entities::ET_TREBUCHET
                        || this->entityArray[entityID].entityType == Map::Entities::ET_CATAPULT
                        || this->entityArray[entityID].entityType == Map::Entities::ET_MANGONEL
                        || this->entityArray[entityID].velocityUnk > 80) {
                        for (; unit != 0; unit = DAT_UnitsState::instance.units[unit].nextUnitOnTheSameTile) {
                            if (this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE
                                && MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::processEntityDamageToUnit,
                                    DAT_UnitsState::ptr)(unit, entityID, 0)) {
                                if (this->entityArray[entityID].entityType == Map::Entities::ET_COW_FLYING) {
                                    this->entityArray[entityID].height = MACRO_CALL_MEMBER(
                                        Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 0);
                                    goto cowSplat;
                                }
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::markEntityDestroyed, this)(entityID);
                                return 0;
                            }
                        }
                    }
                    if (this->entityArray[entityID].entityType == Map::Entities::ET_TREBUCHET
                        || this->entityArray[entityID].entityType == Map::Entities::ET_CATAPULT
                        || this->entityArray[entityID].entityType == Map::Entities::ET_MANGONEL
                        || this->entityArray[entityID].velocityUnk > 80) {
                        for (int direction = 1; direction < 8; direction += 2) {
                            for (int neighbour = DAT_TileMapState::instance
                                     .UnitLayer[DAT_TileMapState::instance.directionTranslationMatrix
                                                    [this->entityArray[entityID].yPosition][direction]
                                         + tile];
                                neighbour != 0;
                                neighbour = DAT_UnitsState::instance.units[neighbour].nextUnitOnTheSameTile) {
                                if (DAT_UnitsState::instance.units[neighbour].field_0x90 != 0
                                    && this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE
                                    && MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::processEntityDamageToUnit,
                                        DAT_UnitsState::ptr)(neighbour, entityID, 1)) {
                                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::markEntityDestroyed, this)(
                                        entityID);
                                    return 0;
                                }
                            }
                        }
                    }
                }
            }
            if (this->entityArray[entityID].entityType == Map::Entities::ET_COW_POISON_CLOUD) {
                int const cloudHeight
                    = MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(tile);
                for (int direction = 0; direction < 8; direction++) {
                    int const neighbourTile
                        = DAT_TileMapState::instance
                              .directionTranslationMatrix[this->entityArray[entityID].yPosition][direction]
                        + tile;
                    for (int unit = DAT_TileMapState::instance.UnitLayer[neighbourTile]; unit != 0;
                        unit = DAT_UnitsState::instance.units[unit].nextUnitOnTheSameTile) {
                        if (abs(cloudHeight
                                - MACRO_CALL_MEMBER(
                                    Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(neighbourTile))
                                < 120
                            && this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE) {
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::processEntityDamageToUnit,
                                DAT_UnitsState::ptr)(unit, entityID, 1);
                        }
                    }
                }
                for (int i = 0; i < 16; i++) {
                    int const blastTile = MACRO_CALL_MEMBER(Map::TileMapState_Func::computeTileAlongAxisOffset,
                        DAT_TileMapState::ptr)(tile, DAT_EntityDefinedData::instance.EntityBlastTileOffsets[i].xOffset,
                        DAT_EntityDefinedData::instance.EntityBlastTileOffsets[i].yOffset);
                    for (int unit = DAT_TileMapState::instance.UnitLayer[blastTile]; unit != 0;
                        unit = DAT_UnitsState::instance.units[unit].nextUnitOnTheSameTile) {
                        if (abs(cloudHeight
                                - MACRO_CALL_MEMBER(
                                    Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(blastTile))
                                < 120
                            && this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE) {
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::processEntityDamageToUnit,
                                DAT_UnitsState::ptr)(unit, entityID, 2);
                        }
                    }
                }
            }
            if (this->entityArray[entityID].entityType == Map::Entities::ET_FIRE
                && (DAT_TileMapState::instance.LogicLayer[this->entityArray[entityID].tile]
                    & LogicHelpers::L_PLAIN2_AND_PITCH)) {
                int const ditch = MACRO_CALL_MEMBER(Map::TileMapState_Func::getPitchDitchIDForTile,
                    DAT_TileMapState::ptr)(this->entityArray[entityID].tile);
                if (ditch != 0 && DAT_TileMapState::instance.pitchDitches[ditch].state == 1) {
                    MACRO_CALL(Map::Entities_Func::SetPlaceOnFire)(this->entityArray[entityID].owner,
                        DAT_TileMapState::instance.pitchDitches[ditch].x * 8,
                        DAT_TileMapState::instance.pitchDitches[ditch].y * 8,
                        DAT_TileMapState::instance.HeightLayer[DAT_TileMapState::instance.pitchDitches[ditch].tile], 3);
                    DAT_TileMapState::instance.pitchDitches[ditch].state = 2;
                }
            }
            {
                int groundHeight
                    = MACRO_CALL_MEMBER(Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 0);
                int building;
                building = DAT_TileMapState::instance.BuildingLayer[tile];
                if (building != 0) {
                    int const buildingType = DAT_BuildingsState::instance.buildings[building].buildingType;
                    if ((buildingType == Map::Buildings::BT_TOWER
                            || (buildingType >= Map::Buildings::BT_TOWER1 && buildingType <= Map::Buildings::BT_TOWER5))
                        && (this->entityArray[entityID].rng_1 & 4)) {
                        groundHeight += 20;
                    }
                }
                short height;
                height = this->entityArray[entityID].height;
                if (groundHeight <= height) {
                    goto linkEntity;
                }
                short const hitType = this->entityArray[entityID].entityType;
                if (hitType == Map::Entities::ET_UNKNOWN_32) {
                    if (height < DAT_TileMapState::instance.DefaultHeightLayer[tile]) {
                        this->entityArray[entityID].someCounter_OR_hitGround = 1;
                        if (!(DAT_TileMapState::instance.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                            && DAT_TileMapState::instance.DefaultHeightLayer[tile]
                                < this->entityArray[entityID].startingHeight_2 + 50) {
                            MACRO_CALL(Map::Entities_Func::IgniteFireAtMiniTile_Convenience)(
                                this->entityArray[entityID].owner, this->entityArray[entityID].microX,
                                this->entityArray[entityID].microY,
                                DAT_TileMapState::instance.HeightLayer[this->entityArray[entityID].tile] - 8, 2);
                            if (DAT_TileMapState::instance.LogicLayer[tile] & LogicHelpers::L_PLAIN2_AND_PITCH) {
                                int const ditch = MACRO_CALL_MEMBER(
                                    Map::TileMapState_Func::getPitchDitchIDForTile, DAT_TileMapState::ptr)(tile);
                                if (ditch != 0) {
                                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                        this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                        DE::SHCDE::FX_IGNITE_PITCH);
                                    MACRO_CALL(Map::Entities_Func::SetPlaceOnFire)(this->entityArray[entityID].owner,
                                        DAT_TileMapState::instance.pitchDitches[ditch].x * 8,
                                        DAT_TileMapState::instance.pitchDitches[ditch].y * 8,
                                        DAT_TileMapState::instance
                                            .HeightLayer[DAT_TileMapState::instance.pitchDitches[ditch].tile],
                                        3);
                                    if (DAT_TileMapState::instance.pitchDitches[ditch].state == 1) {
                                        DAT_TileMapState::instance.pitchDitches[ditch].state = 2;
                                    }
                                }
                            }
                        }
                    }
                } else if (hitType == Map::Entities::ET_IMPACT_DEBRIS) {
                    if (height <= DAT_TileMapState::instance.DefaultHeightLayer[tile]) {
                        this->entityArray[entityID].someCounter_OR_hitGround = 1;
                        if ((DAT_TileMapState::instance.LogicLayer[tile]
                                & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT))
                            && this->entityArray[entityID].unitID_OR_seaGullID == 0) {
                            int const microY = this->entityArray[entityID].microY;
                            int const microX = this->entityArray[entityID].microX;
                            int const splashHeight
                                = DAT_TileMapState::instance.HeightLayer[this->entityArray[entityID].tile] + 2;
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(1, 0, 0,
                                microX, microY, splashHeight, microX, microY, splashHeight,
                                Map::Entities::ET_UNKNOWN_31, 0);
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                DE::SHCDE::FX_MED_PLOP);
                        }
                    }
                } else if (hitType == Map::Entities::ET_UNKNOWN_8) {
                    if (abs(height - this->entityArray[entityID].targetZ) < 20 || height <= 8) {
                        this->entityArray[entityID].someCounter_OR_hitGround = 1;
                    }
                } else if (hitType == Map::Entities::ET_ARROW_AND_DEFAULT || hitType == Map::Entities::ET_CROSSBOWARROW
                    || hitType == Map::Entities::ET_BALLISTA || hitType == Map::Entities::ET_SLINGER
                    || hitType == Map::Entities::ET_FIRETHROWER) {
                    int ditch;
                    int building;
                    uint flags;
                    if (this->entityArray[entityID].rng_2 == 2) {
                        for (int direction = 0; direction < 8; direction++) {
                            int const neighbourTile
                                = DAT_TileMapState::instance
                                      .directionTranslationMatrix[this->entityArray[entityID].yPosition][direction]
                                + tile;
                            if (DAT_TileMapState::instance.LogicLayer[neighbourTile]
                                & LogicHelpers::L_PLAIN2_AND_PITCH) {
                                ditch = MACRO_CALL_MEMBER(Map::TileMapState_Func::getPitchDitchIDForTile,
                                    DAT_TileMapState::ptr)(neighbourTile);
                                if (ditch != 0) {
                                    goto ignitePitch;
                                }
                            }
                        }
                    }
                    building = DAT_TileMapState::instance.BuildingLayer[tile];
                    if (this->entityArray[entityID].travelledDistance
                        > this->entityArray[entityID].totalFlightDistance / 2) {
                        flags = DAT_TileMapState::instance.LogicLayer[tile];
                        if (flags & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                            int const microY = this->entityArray[entityID].microY;
                            int const microX = this->entityArray[entityID].microX;
                            int const splashHeight
                                = DAT_TileMapState::instance.HeightLayer[this->entityArray[entityID].tile] + 2;
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(1, 0, 0,
                                microX, microY, splashHeight, microX, microY, splashHeight,
                                Map::Entities::ET_UNKNOWN_31, 0);
                            this->entityArray[entityID].logicalState = Enums::ELS_REMOVE;
                            result = 0;
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                DE::SHCDE::FX_LITTLE_PLOP);
                        } else if (!(flags & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                            && (building == 0
                                || (DAT_BuildingsState::instance.buildings[building].buildingType
                                        != Map::Buildings::BT_STONEKEEP
                                    && DAT_BuildingsState::instance.buildings[building].buildingType
                                        != Map::Buildings::BT_STRONGHOLD
                                    && DAT_BuildingsState::instance.buildings[building].buildingType
                                        != Map::Buildings::BT_KEEPFOUR
                                    && DAT_BuildingsState::instance.buildings[building].buildingType
                                        != Map::Buildings::BT_KEEPFIVE))) {
                            if (flags & LogicHelpers::L_PLAIN2_AND_PITCH) {
                                if (this->entityArray[entityID].rng_2 == 2) {
                                    ditch = MACRO_CALL_MEMBER(
                                        Map::TileMapState_Func::getPitchDitchIDForTile, DAT_TileMapState::ptr)(tile);
                                    if (ditch != 0) {
                                    // the neighbour search jumps into this branch, which the original shares
                                    ignitePitch:
                                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation,
                                            DAT_SFXState::ptr)(this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, DE::SHCDE::FX_IGNITE_PITCH);
                                        MACRO_CALL(Map::Entities_Func::SetPlaceOnFire)(
                                            this->entityArray[entityID].owner,
                                            DAT_TileMapState::instance.pitchDitches[ditch].x * 8,
                                            DAT_TileMapState::instance.pitchDitches[ditch].y * 8,
                                            DAT_TileMapState::instance
                                                .HeightLayer[DAT_TileMapState::instance.pitchDitches[ditch].tile],
                                            3);
                                        if (DAT_TileMapState::instance.pitchDitches[ditch].state == 1) {
                                            DAT_TileMapState::instance.pitchDitches[ditch].state = 2;
                                        }
                                    }
                                }
                                this->entityArray[entityID].someCounter_OR_hitGround = 1;
                                result = 0;
                            } else if (building != 0) {
                                int const unitID = this->entityArray[entityID].unitID_OR_seaGullID;
                                int const buildingType = DAT_BuildingsState::instance.buildings[building].buildingType;
                                if ((buildingType < Map::Buildings::BT_TOWER1
                                        || buildingType > Map::Buildings::BT_TOWER5)
                                    && DAT_BuildingsState::instance.buildings[building].currentHealth != 0
                                    && !(flags
                                        & (LogicHelpers::L_FARM_FIELD_WHEAT | LogicHelpers::L_FARM_FIELD_HOP
                                            | LogicHelpers::L_FARM_FIELD_APPLE | LogicHelpers::L_FARM_FIELD_DAIRY))) {
                                    if (DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_S_FBALLISTA) {
                                        MACRO_CALL_MEMBER(Map::TileMapState_Func::processDamageToBuilding,
                                            DAT_TileMapState::ptr)(tile, this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, 10, 0,
                                            this->entityArray[entityID].owner, FALSE, unitID);
                                        if (MACRO_CALL_MEMBER(
                                                Map::TileMapState_Func::getNonFarmFieldBuildingHealthAtTileOr1000,
                                                DAT_TileMapState::ptr)(tile)
                                            < 50) {
                                            MACRO_CALL(Map::Entities_Func::SetPlaceOnFire)(
                                                this->entityArray[entityID].owner,
                                                this->entityArray[entityID].xPosition * 8,
                                                this->entityArray[entityID].yPosition * 8,
                                                DAT_TileMapState::instance
                                                    .HeightLayer[this->entityArray[entityID].tile],
                                                3);
                                        }
                                    } else if (this->entityArray[entityID].entityType == Map::Entities::ET_BALLISTA) {
                                        MACRO_CALL_MEMBER(Map::TileMapState_Func::processDamageToBuilding,
                                            DAT_TileMapState::ptr)(tile, this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, 2, 0,
                                            this->entityArray[entityID].owner, FALSE, unitID);
                                    } else {
                                        MACRO_CALL_MEMBER(Map::TileMapState_Func::processDamageToBuilding,
                                            DAT_TileMapState::ptr)(tile, this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, 1, 0,
                                            this->entityArray[entityID].owner, FALSE, unitID);
                                    }
                                    this->entityArray[entityID].someCounter_OR_hitGround = 1;
                                    result = 0;
                                }
                            } else {
                                this->entityArray[entityID].someCounter_OR_hitGround = 40;
                                result = 0;
                            }
                        } else if ((this->entityArray[entityID].rotationFrameIndex >= 3
                                       || this->entityArray[entityID].startingAngle >= 0)
                            && this->entityArray[entityID].hasDoneEffectUnk == 0
                            && this->entityArray[entityID].clearanceStepsRemaining <= 0) {
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::handleProjectileWallBounce, this)(
                                entityID);
                            result = 0;
                        }
                    }
                } else if (hitType == Map::Entities::ET_TREBUCHET || hitType == Map::Entities::ET_CATAPULT
                    || hitType == Map::Entities::ET_MANGONEL) {
                    this->entityArray[entityID].someCounter_OR_hitGround = 1;
                    uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                    int damage = 10;
                    int collateral = 10;
                    if (flags & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                            DE::SHCDE::FX_ROCK_SPLASH);
                    }
                    if (!(flags & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        && !(flags & (LogicHelpers::L_BUILDING | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                        && DAT_TileMapState::instance.BuildingLayer[tile] == 0) {
                        DAT_UnitsState::instance.units[this->entityArray[entityID].unitID_OR_seaGullID].field_0xd2
                            = DAT_UnitsState::instance.units[this->entityArray[entityID].unitID_OR_seaGullID].field_0xd2
                            + 1;
                        if (flags
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT)) {
                            if (flags & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                                for (int i = 0; i < this->entityArray[entityID].rng_1 % 16 + 10; i++) {
                                    int const microY = this->entityArray[entityID].microY;
                                    int const microX = this->entityArray[entityID].microX;
                                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(1,
                                        0, 0, microX, microY,
                                        DAT_TileMapState::instance.HeightLayer[this->entityArray[entityID].tile] + 2,
                                        SEC_RNG::instance.currentNumber2 % 80 - 40 + microX,
                                        (SEC_RNG::instance.currentNumber2 >> 8) % 80 - 40 + microY, 8,
                                        Map::Entities::ET_IMPACT_DEBRIS, 0);
                                }
                                {
                                    int const splashHeight
                                        = DAT_TileMapState::instance.HeightLayer[this->entityArray[entityID].tile] + 2;
                                    int const microY = this->entityArray[entityID].microY;
                                    int const microX = this->entityArray[entityID].microX;
                                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(0,
                                        0, 0, microX, microY, splashHeight, microX, microY, splashHeight,
                                        Map::Entities::ET_UNKNOWN_31, 0);
                                }
                            }
                        } else {
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                DE::SHCDE::FX_ROCK_HIT_GROUND);
                            this->entityArray[entityID].someCounter_OR_hitGround = 40;
                            for (int i = 0; i < this->entityArray[entityID].rng_1 % 8 + 5; i++) {
                                int const microY = this->entityArray[entityID].microY;
                                int const microX = this->entityArray[entityID].microX;
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(2, 0, 0,
                                    microX, microY,
                                    DAT_TileMapState::instance.HeightLayer[this->entityArray[entityID].tile] + 2,
                                    SEC_RNG::instance.currentNumber2 % 80 - 40 + microX,
                                    (SEC_RNG::instance.currentNumber2 >> 8) % 80 - 40 + microY, 8,
                                    Map::Entities::ET_IMPACT_DEBRIS, 0);
                            }
                        }
                    } else {
                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileImpactDebris, this)(entityID);
                        short const rockType = this->entityArray[entityID].entityType;
                        if (rockType == Map::Entities::ET_TREBUCHET) {
                            damage = 60;
                            collateral = 30;
                        } else if (rockType == Map::Entities::ET_CATAPULT) {
                            damage = 20;
                        } else if (rockType == Map::Entities::ET_MANGONEL) {
                            damage = 5;
                            collateral = 0;
                        }
                        int const building = DAT_TileMapState::instance.BuildingLayer[tile];
                        if (building != 0) {
                            if (DAT_GameState::instance.mapAndTime
                                    .playerTeams[DAT_BuildingsState::instance.buildings[building].owner]
                                == DAT_GameState::instance.mapAndTime.playerTeams[this->entityArray[entityID].owner]) {
                                damage = 0;
                                collateral = 0;
                            }
                        } else if ((flags & LogicHelpers::L_WALL_OR_GATEHOUSE)
                            && DAT_GameState::instance.mapAndTime.playerTeams[this->entityArray[entityID].owner]
                                == DAT_GameState::instance.mapAndTime
                                    .playerTeams[(DAT_TileMapState::instance.WallOwnerLayer[tile] & 7) + 1]) {
                            damage = 0;
                            collateral = 0;
                        }
                        if (rockType == Map::Entities::ET_MANGONEL) {
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::processDamageToBuilding, DAT_TileMapState::ptr)(
                                tile, this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                damage, 0, -this->entityArray[entityID].owner, FALSE,
                                this->entityArray[entityID].unitID_OR_seaGullID);
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::processEntityDamageToBuildingCollateral,
                                DAT_TileMapState::ptr)(tile, this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, collateral, -this->entityArray[entityID].owner,
                                0, this->entityArray[entityID].unitID_OR_seaGullID);
                        } else {
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::processDamageToBuilding, DAT_TileMapState::ptr)(
                                tile, this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                damage, 0, this->entityArray[entityID].owner, FALSE,
                                this->entityArray[entityID].unitID_OR_seaGullID);
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::processEntityDamageToBuildingCollateralThunk,
                                DAT_TileMapState::ptr)(tile, this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, collateral, this->entityArray[entityID].owner,
                                0);
                        }
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                            DE::SHCDE::FX_ROCK_HIT_WALL);
                    }
                    result = 0;
                } else if (hitType == Map::Entities::ET_COW_FLYING) {
                // a cow that hits a unit jumps here from inside the unit loop, which the original shares
                cowSplat:
                    if (this->entityArray[entityID].hasDoneEffectUnk == 0) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                            DE::SHCDE::FX_COW_SPLAT);
                        this->entityArray[entityID].hasDoneEffectUnk = 1;
                        if (DAT_TileMapState::instance.LogicLayer[tile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                            this->entityArray[entityID].someCounter_OR_hitGround = 1;
                        } else {
                            this->entityArray[entityID].someCounter_OR_hitGround = 40;
                            DAT_GameCore::instance.cowPoisonTrackerUnk
                                = DAT_GameCore::instance.cowPoisonTrackerUnk + 500;
                            for (int i = SEC_RNG::instance.currentNumber2 % 5 - 2; i < 8; i++) {
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity,
                                    DAT_EntityState::ptr)(0, this->entityArray[entityID].owner, 0,
                                    this->entityArray[entityID].microX, this->entityArray[entityID].microY,
                                    this->entityArray[entityID].height, 0, 0, 0, Map::Entities::ET_COW_POISON_CLOUD, 0);
                            }
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                DE::SHCDE::FX_FLIES);
                        }
                    }
                    result = 0;
                }
            }
        // every early finish jumps to the shared tail from inside nested branches
        linkEntity:
            if (entityID != 0) {
                if (entityID < 25) {
                    this->entityArray[entityID].nextEntityOnThisTileByID
                        = (byte)DAT_TileMapState::instance.EntityLayerLT25[tile];
                    DAT_TileMapState::instance.EntityLayerLT25[tile] = (char)entityID;
                    return result;
                }
                this->entityArray[entityID].nextEntityOnThisTileByID = DAT_TileMapState::instance.EntityLayer[tile];
                DAT_TileMapState::instance.EntityLayer[tile] = entityID;
            }
            return result;
        }

    }
}
}
