#include "../EntityState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x004087C0
        void EntityState::updateEntities()
        {
            if (DAT_GameState::instance.gameTicksLoadBalancer % 10 == 0) {
                this->everyTenTicks = 25;
            }
            this->totalEntityCount = 0;
            int newMaxEntityCount = 0;
            for (DAT_CurrentEntityID::instance = 1; DAT_CurrentEntityID::instance < this->maxEntityCount;
                DAT_CurrentEntityID::instance++) {
                if (this->entityArray[DAT_CurrentEntityID::instance].logicalState == Enums::ELS_UNUSED) {
                    continue;
                }
                newMaxEntityCount = DAT_CurrentEntityID::instance + 1;
                this->totalEntityCount++;
                switch (this->entityArray[DAT_CurrentEntityID::instance].logicalState) {
                case Enums::ELS_SPAWNED:
                    this->entityArray[DAT_CurrentEntityID::instance].logicalState = Enums::ELS_ACTIVE;
                    break;
                case Enums::ELS_SPAWNED_NO_MOVE:
                    this->entityArray[DAT_CurrentEntityID::instance].logicalState = Enums::ELS_ACTIVE_NO_MOVE;
                    break;
                case Enums::ELS_PROJECTILE_SPAWNED:
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::activateProjectileEntity, this)(
                        DAT_CurrentEntityID::instance);
                    break;
                case Enums::ELS_FADING_OUT:
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::tickEntityDecayCounter, this)(
                        DAT_CurrentEntityID::instance);
                    continue;
                case Enums::ELS_FADING_OUT_UPDATING:
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::tickEntityDecayCounter, this)(
                        DAT_CurrentEntityID::instance);
                    break;
                case Enums::ELS_REMOVE:
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::deleteEntity, this)(
                        DAT_CurrentEntityID::instance);
                    continue;
                }
                if (DAT_CurrentEntityID::instance
                    == this->entityArray[DAT_CurrentEntityID::instance].nextEntityOnThisTileByID) {
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::deleteEntity, this)(
                        DAT_CurrentEntityID::instance);
                    continue;
                }
                if (this->entityArray[DAT_CurrentEntityID::instance].field_0x12
                    >= this->entityArray[DAT_CurrentEntityID::instance].unkOne_1) {
                    this->entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated++;
                    this->entityArray[DAT_CurrentEntityID::instance].field_0x12 = 0;
                }
                this->entityArray[DAT_CurrentEntityID::instance].field_0x12++;
                if (this->entityArray[DAT_CurrentEntityID::instance].logicalState != Enums::ELS_ACTIVE_NO_MOVE) {
                    switch (this->entityArray[DAT_CurrentEntityID::instance].entityType) {
                    case Map::Entities::ET_FIRE:
                        break;
                    case Map::Entities::ET_DUST_CLOUD:
                        if (this->entityArray[DAT_CurrentEntityID::instance].unitID != 2) {
                            if (this->entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated & 1) {
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::doSomethingWithOtherEntitiesOnTile,
                                    this)(DAT_CurrentEntityID::instance);
                                this->entityArray[DAT_CurrentEntityID::instance].height++;
                                short const stepX = this->entityArray[DAT_CurrentEntityID::instance].startingAngle;
                                int const frameX
                                    = this->entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
                                if (stepX < 0) {
                                    if (frameX % stepX == 0) {
                                        this->entityArray[DAT_CurrentEntityID::instance].microX--;
                                    }
                                } else if (frameX % stepX == 0) {
                                    this->entityArray[DAT_CurrentEntityID::instance].microX++;
                                }
                                short const stepY = this->entityArray[DAT_CurrentEntityID::instance].velocityUnk;
                                int const frameY
                                    = this->entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
                                if (stepY < 0) {
                                    if (frameY % stepY == 0) {
                                        this->entityArray[DAT_CurrentEntityID::instance].microY--;
                                    }
                                } else if (frameY % stepY == 0) {
                                    this->entityArray[DAT_CurrentEntityID::instance].microY++;
                                }
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processEntityHitBuildingOrUnit,
                                    this)(DAT_CurrentEntityID::instance);
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::calculateEntityDrawOffset, this)(
                                    DAT_CurrentEntityID::instance);
                            }
                        } else {
                            if (this->entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated & 1) {
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::doSomethingWithOtherEntitiesOnTile,
                                    this)(DAT_CurrentEntityID::instance);
                                this->entityArray[DAT_CurrentEntityID::instance].height++;
                                int const frameX
                                    = this->entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
                                short const stepX = this->entityArray[DAT_CurrentEntityID::instance].startingAngle;
                                if (stepX < 0) {
                                    if (frameX % stepX == 0) {
                                        this->entityArray[DAT_CurrentEntityID::instance].microX--;
                                    }
                                } else if (frameX % stepX == 0) {
                                    this->entityArray[DAT_CurrentEntityID::instance].microX++;
                                }
                                short const stepY = this->entityArray[DAT_CurrentEntityID::instance].velocityUnk;
                                int const frameY
                                    = this->entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
                                if (stepY < 0) {
                                    if (frameY % stepY == 0) {
                                        this->entityArray[DAT_CurrentEntityID::instance].microY--;
                                    }
                                } else if (frameY % stepY == 0) {
                                    this->entityArray[DAT_CurrentEntityID::instance].microY++;
                                }
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processEntityHitBuildingOrUnit,
                                    this)(DAT_CurrentEntityID::instance);
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::calculateEntityDrawOffset, this)(
                                    DAT_CurrentEntityID::instance);
                            }
                        }
                        break;
                    case Map::Entities::EntityTypeInt__ET_EXPLOSION:
                    case Map::Entities::ET_GOLD_POPUP:
                    case Map::Entities::ET_POPULARITY_POPUP:
                    case Map::Entities::ET_TRADE_BUY_POPUP:
                    case Map::Entities::ET_TRADE_SELL_POPUP:
                        this->entityArray[DAT_CurrentEntityID::instance].height++;
                        break;
                    case Map::Entities::ET_COW_POISON_CLOUD:
                        this->entityArray[DAT_CurrentEntityID::instance].velocityUnk++;
                        if (this->entityArray[DAT_CurrentEntityID::instance].velocityUnk > 30) {
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::doSomethingWithOtherEntitiesOnTile,
                                this)(DAT_CurrentEntityID::instance);
                            if (this->entityArray[DAT_CurrentEntityID::instance].velocityUnk != 1000) {
                                this->entityArray[DAT_CurrentEntityID::instance].graphicRotationUnk--;
                                if (this->entityArray[DAT_CurrentEntityID::instance].graphicRotationUnk <= 0) {
                                    this->entityArray[DAT_CurrentEntityID::instance].graphicRotationUnk
                                        = (SEC_RNG::instance.currentNumber2 >> 8) & 0x3f;
                                    this->entityArray[DAT_CurrentEntityID::instance].startingAngle
                                        = (SEC_RNG::instance.currentNumber2 >> 4) & 7;
                                    MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
                                }
                            }
                            this->entityArray[DAT_CurrentEntityID::instance].velocityUnk = 0;
                            switch (this->entityArray[DAT_CurrentEntityID::instance].startingAngle) {
                            case Map::Enums::CD_NORTH:
                                this->entityArray[DAT_CurrentEntityID::instance].microY--;
                                break;
                            case Map::Enums::CD_SOUTH:
                                this->entityArray[DAT_CurrentEntityID::instance].microY++;
                                break;
                            case Map::Enums::CD_EAST:
                                this->entityArray[DAT_CurrentEntityID::instance].microX++;
                                break;
                            case Map::Enums::CD_WEST:
                                this->entityArray[DAT_CurrentEntityID::instance].microX--;
                                break;
                            case Map::Enums::CD_NORTHWEST:
                                this->entityArray[DAT_CurrentEntityID::instance].microX--;
                                this->entityArray[DAT_CurrentEntityID::instance].microY--;
                                break;
                            case Map::Enums::CD_NORTHEAST:
                                this->entityArray[DAT_CurrentEntityID::instance].microX++;
                                this->entityArray[DAT_CurrentEntityID::instance].microY--;
                                break;
                            case Map::Enums::CD_SOUTHWEST:
                                this->entityArray[DAT_CurrentEntityID::instance].microX--;
                                this->entityArray[DAT_CurrentEntityID::instance].microY++;
                                break;
                            case Map::Enums::CD_SOUTHEAST:
                                this->entityArray[DAT_CurrentEntityID::instance].microX++;
                                this->entityArray[DAT_CurrentEntityID::instance].microY++;
                                break;
                            }
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processEntityHitBuildingOrUnit, this)(
                                DAT_CurrentEntityID::instance);
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::calculateEntityDrawOffset, this)(
                                DAT_CurrentEntityID::instance);
                        }
                        this->entityArray[DAT_CurrentEntityID::instance].height
                            = DAT_TileMapState::instance
                                  .HeightLayer[this->entityArray[DAT_CurrentEntityID::instance].tile]
                            + 20;
                        break;
                    case Map::Entities::ET_FLAG_1:
                    case Map::Entities::ET_FLAG_4:
                    case Map::Entities::ET_FLAG_2:
                    case Map::Entities::ET_FLAG_3:
                    case Map::Entities::ET_BRAZIER:
                    case Map::Entities::ET_HEADS_ON_SPIKES:
                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::doSomethingWithOtherEntitiesOnTile, this)(
                            DAT_CurrentEntityID::instance);
                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processEntityHitBuildingOrUnit, this)(
                            DAT_CurrentEntityID::instance);
                        break;
                    default:
                        this->entityArray[DAT_CurrentEntityID::instance].screenDirection
                            = this->entityArray[DAT_CurrentEntityID::instance].orientation - 60;
                        this->entityArray[DAT_CurrentEntityID::instance].screenDirection
                            -= DAT_TileMapState::instance.mapOrientation * 2;
                        if (this->entityArray[DAT_CurrentEntityID::instance].screenDirection < 0) {
                            this->entityArray[DAT_CurrentEntityID::instance].screenDirection += 16;
                        }
                        if (this->entityArray[DAT_CurrentEntityID::instance].speedUnk != 0.0
                            && this->entityArray[DAT_CurrentEntityID::instance].gmLookupValue != 0
                            && this->entityArray[DAT_CurrentEntityID::instance].someCounter_OR_hitGround == 0) {
                            if (this->entityArray[DAT_CurrentEntityID::instance].gmLookupValue != 3) {
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnEntityEffect2, this)(
                                    this->entityArray[DAT_CurrentEntityID::instance].microX,
                                    this->entityArray[DAT_CurrentEntityID::instance].microY,
                                    this->entityArray[DAT_CurrentEntityID::instance].height,
                                    Map::Entities::ET_FIRETHROW_SECONDARY,
                                    this->entityArray[DAT_CurrentEntityID::instance].gmLookupValue);
                            } else {
                                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnEntityEffect1, this)(
                                    this->entityArray[DAT_CurrentEntityID::instance].microX,
                                    this->entityArray[DAT_CurrentEntityID::instance].microY,
                                    this->entityArray[DAT_CurrentEntityID::instance].height,
                                    Map::Entities::ET_ARROWS_SECONDARY,
                                    this->entityArray[DAT_CurrentEntityID::instance].gmID,
                                    this->entityArray[DAT_CurrentEntityID::instance].graphicType2);
                            }
                        }
                        if (this->entityArray[DAT_CurrentEntityID::instance].someCounter_OR_hitGround == 0) {
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::moveProjectileEntity, this)(
                                DAT_CurrentEntityID::instance);
                        }
                    }
                }
                DAT_EntityDefinedData::instance
                    .EntityCallbacks[this->entityArray[DAT_CurrentEntityID::instance].entityType]();
                if (this->entityArray[DAT_CurrentEntityID::instance].entityType == Map::Entities::ET_SEAGULLUnk) {
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processSeaGulls, this)(
                        this->entityArray[DAT_CurrentEntityID::instance].unitID_OR_seaGullID);
                }
            }
            this->maxEntityCount = newMaxEntityCount;
        }

    }
}
}
