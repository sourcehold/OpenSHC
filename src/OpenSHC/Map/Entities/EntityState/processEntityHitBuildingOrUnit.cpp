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
#include "OpenSHC/Map/Entities/EntityStateConstants.hpp"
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
            int result = 1;
            int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            int debrisIndex;
            this->entityArray[entityID].tile = tile;
            if (this->entityArray[entityID].entityType == Map::Entities::ET_SEAGULL) {
                if (DAT_ViewportRenderState.xyAreValid(x, y)
                    && !(DAT_TileMapState.LogicLayer[tile] & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                    && this->entityArray[entityID].height > 0) {
                    this->entityArray[entityID].nextEntityOnThisTileByID = DAT_TileMapState.EntityLayer[tile];
                    DAT_TileMapState.EntityLayer[tile] = entityID;
                    return 1;
                }
                this->entityArray[entityID].tile = 0;
                return 0;
            }
            if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
                this->entityArray[entityID].logicalState = Enums::ELS_REMOVE;
                return 0;
            }
            if (DAT_TileMapState.LogicLayer[tile] & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE)) {
                this->markEntityDestroyed(entityID);
                return 0;
            }
            switch (this->entityArray[entityID].entityType) {
            case Map::Entities::ET_FLAG_1:
            case Map::Entities::ET_FLAG_4:
            case Map::Entities::ET_FLAG_2:
            case Map::Entities::ET_FLAG_3:
            case Map::Entities::ET_BRAZIER:
            case Map::Entities::ET_HEADS_ON_SPIKES:
                DAT_TileMapState.MiscDisplayLayer[tile] |= LogicHelpers::MD_DECORATION_ENTITY;
                if (this->entityArray[entityID].entityType != Map::Entities::ET_BRAZIER
                    && this->entityArray[entityID].entityType != Map::Entities::ET_HEADS_ON_SPIKES) {
                    int const flagTile = this->entityArray[entityID].tile;
                    uint const flags = DAT_TileMapState.LogicLayer[flagTile];
                    if (flags != 0) {
                        if (DAT_TileMapState.DamageLayer[flagTile] != 0) {
                            if (flags & LogicHelpers::L_CRENEL_MERLON) {
                                this->entityArray[entityID].height = DAT_TileMapState.HeightLayer[flagTile] + 20;
                            } else if (flags & LogicHelpers::L_CRENEL) {
                                this->entityArray[entityID].height = DAT_TileMapState.HeightLayer[flagTile] + 10;
                            } else {
                                this->entityArray[entityID].height = DAT_TileMapState.HeightLayer[flagTile];
                            }
                        }
                    } else if (DAT_TileMapState.BuildingLayer[flagTile] == 0) {
                        this->markEntityDestroyed(entityID);
                    }
                } else {
                    int const brazierTile = this->entityArray[entityID].tile;
                    short const building = DAT_TileMapState.BuildingLayer[brazierTile];
                    if (building != 0) {
                        switch (DAT_BuildingsState.buildings[building].buildingType) {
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
                            this->entityArray[entityID].height = DAT_TileMapState.getTotalHeightAtTile(brazierTile);
                            goto linkEntity;
                        }
                    } else if (DAT_TileMapState.LogicLayer[brazierTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) {
                        // Match-driven: equal arms keep each height in a register, and a struct member is not widened
                        struct {
                            short value;
                        } height;
                        if (DAT_TileMapState.DamageLayer[brazierTile] != 0) {
                            height.value = DAT_TileMapState.HeightLayer[brazierTile] + 15;
                            if (brazierTile > 12345678) {
                                this->entityArray[entityID].height = height.value;
                            } else if (brazierTile > 7654321) {
                                this->entityArray[entityID].height = height.value;
                            } else {
                                this->entityArray[entityID].height = height.value;
                            }
                        } else {
                            height.value = DAT_TileMapState.HeightLayer[brazierTile];
                            if (height.value > 12345) {
                                this->entityArray[entityID].height = height.value;
                            } else if (height.value > 1234) {
                                this->entityArray[entityID].height = height.value;
                            } else {
                                this->entityArray[entityID].height = height.value;
                            }
                        }
                        goto linkEntity;
                    }
                    if (DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                        int stone;
                        int gold;
                        DAT_BuildingsState.getBuildingCost(Map::M_MAPPER_BRAZIER, &stone, &gold);
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[15]
                            += gold;
                    }
                    this->markEntityDestroyed(entityID);
                }
                goto linkEntity;
            }
            {
                int unit = DAT_TileMapState.UnitLayer[tile];
                if (this->entityArray[entityID].entityType != Map::Entities::ET_ARROW_AND_DEFAULT
                    || this->entityArray[entityID].rng_2 != 2) {
                    if (this->entityArray[entityID].entityType == Map::Entities::ET_COW_POISON_CLOUD
                        || this->entityArray[entityID].entityType == Map::Entities::ET_TREBUCHET
                        || this->entityArray[entityID].entityType == Map::Entities::ET_CATAPULT
                        || this->entityArray[entityID].entityType == Map::Entities::ET_MANGONEL
                        || this->entityArray[entityID].launchVelocity > PUH_FAST_VELOCITY_ABOVE) {
                        for (; unit != 0; unit = DAT_UnitsState.units[unit].nextUnitOnTheSameTile) {
                            if (this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE
                                && DAT_UnitsState.processEntityDamageToUnit(unit, entityID, 0)) {
                                if (this->entityArray[entityID].entityType == Map::Entities::ET_COW_FLYING) {
                                    this->entityArray[entityID].height
                                        = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 0);
                                    goto cowSplat;
                                }
                                this->markEntityDestroyed(entityID);
                                return 0;
                            }
                        }
                    }
                    if (this->entityArray[entityID].entityType == Map::Entities::ET_TREBUCHET
                        || this->entityArray[entityID].entityType == Map::Entities::ET_CATAPULT
                        || this->entityArray[entityID].entityType == Map::Entities::ET_MANGONEL
                        || this->entityArray[entityID].launchVelocity > PUH_FAST_VELOCITY_ABOVE) {
                        for (int direction = 1; direction < 8; direction += 2) {
                            for (int neighbour = DAT_TileMapState
                                     .UnitLayer[DAT_TileMapState.directionTranslationMatrix[this->entityArray[entityID]
                                                        .yPosition][direction]
                                         + tile];
                                neighbour != 0; neighbour = DAT_UnitsState.units[neighbour].nextUnitOnTheSameTile) {
                                if (DAT_UnitsState.units[neighbour].isLargeUnit != 0
                                    && this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE
                                    && DAT_UnitsState.processEntityDamageToUnit(neighbour, entityID, 1)) {
                                    this->markEntityDestroyed(entityID);
                                    return 0;
                                }
                            }
                        }
                    }
                }
            }
            if (this->entityArray[entityID].entityType == Map::Entities::ET_COW_POISON_CLOUD) {
                int const cloudHeight = DAT_TileMapState.getTotalHeightAtTile(tile);
                for (int direction = 0; direction < 8; direction++) {
                    int const neighbourTile
                        = DAT_TileMapState.directionTranslationMatrix[this->entityArray[entityID].yPosition][direction]
                        + tile;
                    for (int unit = DAT_TileMapState.UnitLayer[neighbourTile]; unit != 0;
                        unit = DAT_UnitsState.units[unit].nextUnitOnTheSameTile) {
                        if (abs(cloudHeight - DAT_TileMapState.getTotalHeightAtTile(neighbourTile))
                                < PCR_MAX_HEIGHT_DIFFERENCE
                            && this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE) {
                            DAT_UnitsState.processEntityDamageToUnit(unit, entityID, 1);
                        }
                    }
                }
                for (int i = 0; i < 16; i++) {
                    int const blastTile = DAT_TileMapState.computeTileAlongAxisOffset(tile,
                        DAT_EntityDefinedData.EntityBlastTileOffsets[i].xOffset,
                        DAT_EntityDefinedData.EntityBlastTileOffsets[i].yOffset);
                    for (int unit = DAT_TileMapState.UnitLayer[blastTile]; unit != 0;
                        unit = DAT_UnitsState.units[unit].nextUnitOnTheSameTile) {
                        if (abs(cloudHeight - DAT_TileMapState.getTotalHeightAtTile(blastTile))
                                < PCR_MAX_HEIGHT_DIFFERENCE
                            && this->entityArray[entityID].logicalState == Enums::ELS_ACTIVE) {
                            DAT_UnitsState.processEntityDamageToUnit(unit, entityID, 2);
                        }
                    }
                }
            }
            if (this->entityArray[entityID].entityType == Map::Entities::ET_FIRE
                && (DAT_TileMapState.LogicLayer[this->entityArray[entityID].tile] & LogicHelpers::L_PLAIN2_AND_PITCH)) {
                int const ditch = DAT_TileMapState.getPitchDitchIDForTile(this->entityArray[entityID].tile);
                if (ditch != 0 && DAT_TileMapState.pitchDitches[ditch].state == 1) {
                    Map::Entities::SetPlaceOnFire(this->entityArray[entityID].owner,
                        DAT_TileMapState.pitchDitches[ditch].x * 8, DAT_TileMapState.pitchDitches[ditch].y * 8,
                        DAT_TileMapState.HeightLayer[DAT_TileMapState.pitchDitches[ditch].tile], 3);
                    DAT_TileMapState.pitchDitches[ditch].state = 2;
                }
            }
            {
                int groundHeight = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 0);
                int building;
                building = DAT_TileMapState.BuildingLayer[tile];
                if (building != 0) {
                    int const buildingType = DAT_BuildingsState.buildings[building].buildingType;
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
                if (hitType == Map::Entities::ET_FIRE_EMBER) {
                    if (height < DAT_TileMapState.DefaultHeightLayer[tile]) {
                        this->entityArray[entityID].impactCountdown_OR_burnCounter = 1;
                        if (!(DAT_TileMapState.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                            && DAT_TileMapState.DefaultHeightLayer[tile]
                                < this->entityArray[entityID].startingHeight_2 + 50) {
                            Map::Entities::IgniteFireAtMiniTile_Convenience(this->entityArray[entityID].owner,
                                this->entityArray[entityID].microX, this->entityArray[entityID].microY,
                                DAT_TileMapState.HeightLayer[this->entityArray[entityID].tile] - 8, 2);
                            if (DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_PLAIN2_AND_PITCH) {
                                int const ditch = DAT_TileMapState.getPitchDitchIDForTile(tile);
                                if (ditch != 0) {
                                    DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                                        this->entityArray[entityID].yPosition, DE::SHCDE::FX_IGNITE_PITCH);
                                    Map::Entities::SetPlaceOnFire(this->entityArray[entityID].owner,
                                        DAT_TileMapState.pitchDitches[ditch].x * 8,
                                        DAT_TileMapState.pitchDitches[ditch].y * 8,
                                        DAT_TileMapState.HeightLayer[DAT_TileMapState.pitchDitches[ditch].tile], 3);
                                    if (DAT_TileMapState.pitchDitches[ditch].state == 1) {
                                        DAT_TileMapState.pitchDitches[ditch].state = 2;
                                    }
                                }
                            }
                        }
                    }
                } else if (hitType == Map::Entities::ET_IMPACT_DEBRIS) {
                    if (height <= DAT_TileMapState.DefaultHeightLayer[tile]) {
                        this->entityArray[entityID].impactCountdown_OR_burnCounter = 1;
                        if ((DAT_TileMapState.LogicLayer[tile]
                                & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT))
                            && this->entityArray[entityID].shooterUnitID_OR_seagullID == 0) {
                            int const microY = this->entityArray[entityID].microY;
                            int const microX = this->entityArray[entityID].microX;
                            int const splashHeight = DAT_TileMapState.HeightLayer[this->entityArray[entityID].tile] + 2;
                            this->spawnProjectileEntity(1, 0, 0, microX, microY, splashHeight, microX, microY,
                                splashHeight, Map::Entities::ET_SPLASH, 0);
                            DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, DE::SHCDE::FX_MED_PLOP);
                        }
                    }
                } else if (hitType == Map::Entities::ET_BOILING_OIL) {
                    if (abs(height - this->entityArray[entityID].targetZ) < 20 || height <= 8) {
                        this->entityArray[entityID].impactCountdown_OR_burnCounter = 1;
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
                                = DAT_TileMapState
                                      .directionTranslationMatrix[this->entityArray[entityID].yPosition][direction]
                                + tile;
                            if (DAT_TileMapState.LogicLayer[neighbourTile] & LogicHelpers::L_PLAIN2_AND_PITCH) {
                                ditch = DAT_TileMapState.getPitchDitchIDForTile(neighbourTile);
                                if (ditch != 0) {
                                    goto ignitePitch;
                                }
                            }
                        }
                    }
                    building = DAT_TileMapState.BuildingLayer[tile];
                    if (this->entityArray[entityID].travelledDistance
                        > this->entityArray[entityID].totalFlightDistance / 2) {
                        flags = DAT_TileMapState.LogicLayer[tile];
                        if (flags & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                            int const microY = this->entityArray[entityID].microY;
                            int const microX = this->entityArray[entityID].microX;
                            int const splashHeight = DAT_TileMapState.HeightLayer[this->entityArray[entityID].tile] + 2;
                            this->spawnProjectileEntity(1, 0, 0, microX, microY, splashHeight, microX, microY,
                                splashHeight, Map::Entities::ET_SPLASH, 0);
                            this->entityArray[entityID].logicalState = Enums::ELS_REMOVE;
                            result = 0;
                            DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, DE::SHCDE::FX_LITTLE_PLOP);
                        } else if (!(flags & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                            && (building == 0
                                || (DAT_BuildingsState.buildings[building].buildingType != Map::Buildings::BT_STONEKEEP
                                    && DAT_BuildingsState.buildings[building].buildingType
                                        != Map::Buildings::BT_STRONGHOLD
                                    && DAT_BuildingsState.buildings[building].buildingType
                                        != Map::Buildings::BT_KEEPFOUR
                                    && DAT_BuildingsState.buildings[building].buildingType
                                        != Map::Buildings::BT_KEEPFIVE))) {
                            if (flags & LogicHelpers::L_PLAIN2_AND_PITCH) {
                                if (this->entityArray[entityID].rng_2 == 2) {
                                    ditch = DAT_TileMapState.getPitchDitchIDForTile(tile);
                                    if (ditch != 0) {
                                    // the neighbour search jumps into this branch, which the original shares
                                    ignitePitch:
                                        DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, DE::SHCDE::FX_IGNITE_PITCH);
                                        Map::Entities::SetPlaceOnFire(this->entityArray[entityID].owner,
                                            DAT_TileMapState.pitchDitches[ditch].x * 8,
                                            DAT_TileMapState.pitchDitches[ditch].y * 8,
                                            DAT_TileMapState.HeightLayer[DAT_TileMapState.pitchDitches[ditch].tile], 3);
                                        if (DAT_TileMapState.pitchDitches[ditch].state == 1) {
                                            DAT_TileMapState.pitchDitches[ditch].state = 2;
                                        }
                                    }
                                }
                                this->entityArray[entityID].impactCountdown_OR_burnCounter = 1;
                                result = 0;
                            } else if (building != 0) {
                                int const unitID = this->entityArray[entityID].shooterUnitID_OR_seagullID;
                                int const buildingType = DAT_BuildingsState.buildings[building].buildingType;
                                if ((buildingType < Map::Buildings::BT_TOWER1
                                        || buildingType > Map::Buildings::BT_TOWER5)
                                    && DAT_BuildingsState.buildings[building].currentHealth != 0
                                    && !(flags
                                        & (LogicHelpers::L_FARM_FIELD_WHEAT | LogicHelpers::L_FARM_FIELD_HOP
                                            | LogicHelpers::L_FARM_FIELD_APPLE | LogicHelpers::L_FARM_FIELD_DAIRY))) {
                                    if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_FBALLISTA) {
                                        DAT_TileMapState.processDamageToBuilding(tile,
                                            this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, PBD_FIRE_BALLISTA_BOLT, 0,
                                            this->entityArray[entityID].owner, FALSE, unitID);
                                        if (DAT_TileMapState.getNonFarmFieldBuildingHealthAtTileOr1000(tile)
                                            < PBD_FIRE_BALLISTA_IGNITES_BELOW_HEALTH) {
                                            Map::Entities::SetPlaceOnFire(this->entityArray[entityID].owner,
                                                this->entityArray[entityID].xPosition * 8,
                                                this->entityArray[entityID].yPosition * 8,
                                                DAT_TileMapState.HeightLayer[this->entityArray[entityID].tile], 3);
                                        }
                                    } else if (this->entityArray[entityID].entityType == Map::Entities::ET_BALLISTA) {
                                        DAT_TileMapState.processDamageToBuilding(tile,
                                            this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, PBD_BALLISTA_BOLT, 0,
                                            this->entityArray[entityID].owner, FALSE, unitID);
                                    } else {
                                        DAT_TileMapState.processDamageToBuilding(tile,
                                            this->entityArray[entityID].xPosition,
                                            this->entityArray[entityID].yPosition, PBD_OTHER_MISSILE, 0,
                                            this->entityArray[entityID].owner, FALSE, unitID);
                                    }
                                    this->entityArray[entityID].impactCountdown_OR_burnCounter = 1;
                                    result = 0;
                                }
                            } else {
                                this->entityArray[entityID].impactCountdown_OR_burnCounter = 40;
                                result = 0;
                            }
                        } else if ((this->entityArray[entityID].rotationFrameIndex >= 3
                                       || this->entityArray[entityID].startingAngle >= 0)
                            && this->entityArray[entityID].hasDoneEffectUnk == 0
                            && this->entityArray[entityID].clearanceStepsRemaining <= 0) {
                            this->handleProjectileWallBounce(entityID);
                            result = 0;
                        }
                    }
                } else if (hitType == Map::Entities::ET_TREBUCHET || hitType == Map::Entities::ET_CATAPULT
                    || hitType == Map::Entities::ET_MANGONEL) {
                    this->entityArray[entityID].impactCountdown_OR_burnCounter = 1;
                    uint const flags = DAT_TileMapState.LogicLayer[tile];
                    int damage = SSBD_DEFAULT;
                    int collateral = SSBD_DEFAULT_COLLATERAL;
                    if (flags & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                        DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                            this->entityArray[entityID].yPosition, DE::SHCDE::FX_ROCK_SPLASH);
                    }
                    if (!(flags & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        && !(flags & (LogicHelpers::L_BUILDING | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                        && DAT_TileMapState.BuildingLayer[tile] == 0) {
                        DAT_UnitsState.units[this->entityArray[entityID].shooterUnitID_OR_seagullID].missedShotCounter
                            = DAT_UnitsState.units[this->entityArray[entityID].shooterUnitID_OR_seagullID]
                                  .missedShotCounter
                            + 1;
                        if (flags
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON | LogicHelpers::L_FARM_FIELD_HOP
                                | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)) {
                            if (flags & (LogicHelpers::L_SEA | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                                for (debrisIndex = 0; debrisIndex < this->entityArray[entityID].rng_1 % 16 + 10;
                                    debrisIndex++) {
                                    int const microY = this->entityArray[entityID].microY;
                                    short const random = SEC_RNG.currentNumber2;
                                    this->spawnProjectileEntity(1, 0, 0, this->entityArray[entityID].microX, microY,
                                        DAT_TileMapState.HeightLayer[this->entityArray[entityID].tile] + 2,
                                        random % 80 - 40 + this->entityArray[entityID].microX,
                                        (random >> 8) % 80 - 40 + microY, 8, Map::Entities::ET_IMPACT_DEBRIS, 0);
                                }
                                {
                                    int const splashHeight
                                        = DAT_TileMapState.HeightLayer[this->entityArray[entityID].tile] + 2;
                                    int const microY = this->entityArray[entityID].microY;
                                    int const microX = this->entityArray[entityID].microX;
                                    this->spawnProjectileEntity(0, 0, 0, microX, microY, splashHeight, microX, microY,
                                        splashHeight, Map::Entities::ET_SPLASH, 0);
                                }
                            }
                        } else {
                            DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, DE::SHCDE::FX_ROCK_HIT_GROUND);
                            this->entityArray[entityID].impactCountdown_OR_burnCounter = 40;
                            for (debrisIndex = 0; debrisIndex < this->entityArray[entityID].rng_1 % 8 + 5;
                                debrisIndex++) {
                                int const microY = this->entityArray[entityID].microY;
                                short const random = SEC_RNG.currentNumber2;
                                this->spawnProjectileEntity(2, 0, 0, this->entityArray[entityID].microX, microY,
                                    DAT_TileMapState.HeightLayer[this->entityArray[entityID].tile] + 2,
                                    random % 80 - 40 + this->entityArray[entityID].microX,
                                    (random >> 8) % 80 - 40 + microY, 8, Map::Entities::ET_IMPACT_DEBRIS, 0);
                            }
                        }
                    } else {
                        this->spawnProjectileImpactDebris(entityID);
                        short const rockType = this->entityArray[entityID].entityType;
                        if (rockType == Map::Entities::ET_TREBUCHET) {
                            damage = SSBD_TREBUCHET;
                            collateral = SSBD_TREBUCHET_COLLATERAL;
                        } else if (rockType == Map::Entities::ET_CATAPULT) {
                            damage = SSBD_CATAPULT;
                            collateral = SSBD_DEFAULT_COLLATERAL;
                        } else if (rockType == Map::Entities::ET_MANGONEL) {
                            damage = SSBD_MANGONEL;
                            collateral = SSBD_MANGONEL_COLLATERAL;
                        }
                        int const building = DAT_TileMapState.BuildingLayer[tile];
                        if (building != 0) {
                            if (DAT_GameState.isSameTeam(
                                    DAT_BuildingsState.buildings[building].owner, this->entityArray[entityID].owner)) {
                                damage = 0;
                                collateral = 0;
                            }
                        } else if ((flags & LogicHelpers::L_WALL_OR_GATEHOUSE)
                            && DAT_GameState.isSameTeam(
                                this->entityArray[entityID].owner, (DAT_TileMapState.WallOwnerLayer[tile] & 7) + 1)) {
                            damage = 0;
                            collateral = 0;
                        }
                        if (rockType == Map::Entities::ET_MANGONEL) {
                            DAT_TileMapState.processDamageToBuilding(tile, this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, damage, 0, -this->entityArray[entityID].owner,
                                FALSE, this->entityArray[entityID].shooterUnitID_OR_seagullID);
                            DAT_TileMapState.processEntityDamageToBuildingCollateral(tile,
                                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                collateral, -this->entityArray[entityID].owner, 0,
                                this->entityArray[entityID].shooterUnitID_OR_seagullID);
                        } else {
                            DAT_TileMapState.processDamageToBuilding(tile, this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, damage, 0, this->entityArray[entityID].owner,
                                FALSE, this->entityArray[entityID].shooterUnitID_OR_seagullID);
                            DAT_TileMapState.processEntityDamageToBuildingCollateralWithoutUnit(tile,
                                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                collateral, this->entityArray[entityID].owner, 0);
                        }
                        DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                            this->entityArray[entityID].yPosition, DE::SHCDE::FX_ROCK_HIT_WALL);
                    }
                    result = 0;
                } else if (hitType == Map::Entities::ET_COW_FLYING) {
                // a cow that hits a unit jumps here from inside the unit loop, which the original shares
                cowSplat:
                    if (this->entityArray[entityID].hasDoneEffectUnk == 0) {
                        DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                            this->entityArray[entityID].yPosition, DE::SHCDE::FX_COW_SPLAT);
                        this->entityArray[entityID].hasDoneEffectUnk = 1;
                        if (DAT_TileMapState.LogicLayer[tile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_RIVER | LogicHelpers::L_MOAT)) {
                            this->entityArray[entityID].impactCountdown_OR_burnCounter = 1;
                        } else {
                            this->entityArray[entityID].impactCountdown_OR_burnCounter = 40;
                            DAT_GameCore.battleIntensityAccumulator += FCI_BATTLE_INTENSITY;
                            for (int i = SEC_RNG.currentNumber2 % 5 - 2; i < 8; i++) {
                                DAT_EntityState.spawnProjectileEntity(0, this->entityArray[entityID].owner, 0,
                                    this->entityArray[entityID].microX, this->entityArray[entityID].microY,
                                    this->entityArray[entityID].height, 0, 0, 0, Map::Entities::ET_COW_POISON_CLOUD, 0);
                            }
                            DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, DE::SHCDE::FX_FLIES);
                        }
                    }
                    result = 0;
                }
            }
        // every early finish jumps to the shared tail from inside nested branches
        linkEntity:
            if (entityID != 0) {
                if (entityID < 25) {
                    this->entityArray[entityID].nextEntityOnThisTileByID = (byte)DAT_TileMapState.EntityLayerLT25[tile];
                    DAT_TileMapState.EntityLayerLT25[tile] = (char)entityID;
                } else {
                    this->entityArray[entityID].nextEntityOnThisTileByID = DAT_TileMapState.EntityLayer[tile];
                    DAT_TileMapState.EntityLayer[tile] = entityID;
                }
            }
            return result;
        }

    }
}
}
