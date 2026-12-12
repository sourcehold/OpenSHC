#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityConstants.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00404AE0
        uint EntityState::spawnProjectileEntity(int unitID, undefined4 ownerPlayerID, uint ownerColorUnk, int microX,
            int microY, int totalHeight, int targetX, int targetY, int targetZUnk, EntityType entityType, int variant)
        {
            // set for the burning variants: the fire throwers, the fire ballista and the types 91 to 94
            BOOLEnum isBurningUnk = FALSE;
            if ((entityType > ET_TRADE_SELL_POPUP && entityType < ET_UNKNOWN_91) || entityType > ET_UNKNOWN_94) {
                return 0;
            }
            int entityID;
            if (entityType != (EntityType)-1) {
                // the range is eight types wide in the original; 44 to 47 were rejected above
                if (entityType >= ET_GOLD_POPUP && entityType <= ET_GOLD_POPUP + 7) {
                    // popups take one of the reserved slots below EC_POPUP_RESERVED
                    for (entityID = 1; entityID < Enums::EC_POPUP_RESERVED; entityID++) {
                        if (this->entityArray[entityID].logicalState == Enums::ELS_UNUSED) {
                            break;
                        }
                        if (entityID >= Enums::EC_POPUP_RESERVED - 1) {
                            return 0;
                        }
                    }
                } else {
                    BOOLEnum recycled = FALSE;
                    for (entityID = this->everyTenTicks; entityID < countof(this->entityArray); entityID++) {
                        if (this->entityArray[entityID].logicalState == Enums::ELS_UNUSED) {
                            break;
                        }
                        if (entityID >= countof(this->entityArray) - 1) {
                            // the array is full: projectiles may replace a fire, dust cloud or debris entity
                            switch (entityType) {
                            case ET_ARROW_AND_DEFAULT:
                            case ET_CATAPULT:
                            case ET_TREBUCHET:
                            case ET_MANGONEL:
                            case ET_CROSSBOWARROW:
                            case ET_UNKNOWN_8:
                            case ET_COW_POISON_CLOUD:
                            case ET_COW_FLYING:
                            case ET_UNKNOWN_24:
                            case ET_UNKNOWN_25:
                            case EntityTypeInt__ET_EXPLOSION:
                            case ET_SLINGER:
                            case ET_FIRETHROWER:
                            case ET_UNKNOWN_35:
                            case ET_FIRETHROWER_UNTARGETED:
                            case ET_FIREBALLISTA:
                            case ET_UNKNOWN_91:
                            case ET_UNKNOWN_92:
                            case ET_UNKNOWN_93:
                            case ET_UNKNOWN_94:
                                this->maxEntityCount = countof(this->entityArray);
                                for (entityID = Enums::EC_POPUP_RESERVED; entityID < countof(this->entityArray);
                                    entityID++) {
                                    if (this->entityArray[entityID].logicalState == Enums::ELS_UNUSED) {
                                        recycled = TRUE;
                                        break;
                                    }
                                    switch (this->entityArray[entityID].entityType) {
                                    case ET_FIRE:
                                    case ET_DUST_CLOUD:
                                    case ET_IMPACT_DEBRIS:
                                    case ET_UNKNOWN_30:
                                    case ET_UNKNOWN_31:
                                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::deleteEntity, this)(
                                            entityID);
                                        recycled = TRUE;
                                    }
                                    if (recycled) {
                                        break;
                                    }
                                }
                            }
                            if (recycled) {
                                break;
                            }
                            this->everyTenTicks = countof(this->entityArray) - 1;
                            return 0;
                        }
                    }
                    // a slot taken from a fire, dust cloud or debris entity leaves the search position alone
                    if (!recycled) {
                        if (entityID >= this->maxEntityCount) {
                            this->maxEntityCount = entityID + 1;
                        }
                        this->everyTenTicks = entityID;
                    }
                }
            } else {
                // -1 spawns into slot 0 as type 8
                entityID = 0;
                entityType = ET_UNKNOWN_8;
            }
            this->entityArray[entityID].rng_2 = 0;
            if (entityType == ET_UNKNOWN_91) {
                isBurningUnk = TRUE;
                this->entityArray[entityID].rng_2 = 1;
                entityType = ET_ARROW_AND_DEFAULT;
            } else if (entityType == ET_FIREBALLISTA) {
                isBurningUnk = TRUE;
                this->entityArray[entityID].field_0xd0 = 1;
                entityType = ET_BALLISTA;
            } else {
                if (entityType == ET_FIRETHROWER || entityType == ET_FIRETHROWER_UNTARGETED) {
                    isBurningUnk = TRUE;
                }
                if (entityType == ET_UNKNOWN_92) {
                    isBurningUnk = TRUE;
                    this->entityArray[entityID].rng_2 = 1;
                    entityType = ET_UNKNOWN_24;
                } else if (entityType == ET_UNKNOWN_93) {
                    isBurningUnk = TRUE;
                    this->entityArray[entityID].rng_2 = 2;
                    entityType = ET_ARROW_AND_DEFAULT;
                } else if (entityType == ET_UNKNOWN_94) {
                    isBurningUnk = TRUE;
                    this->entityArray[entityID].rng_2 = 2;
                    entityType = ET_UNKNOWN_24;
                } else if (entityType == ET_IMPACT_DEBRIS) {
                    // scatter the target by up to 160 micro units
                    targetX = targetX - 160 + (SEC_RNG::instance.currentNumber2 % 80) * 4;
                    targetY = targetY - 160 + ((SEC_RNG::instance.currentNumber2 >> 8) % 80) * 4;
                } else if (entityType == ET_UNKNOWN_32) {
                    // scatter the target by up to 24 micro units
                    targetX = targetX - 24 + SEC_RNG::instance.currentNumber2 % 48;
                    targetY = targetY - 24 + (SEC_RNG::instance.currentNumber2 >> 8) % 48;
                }
            }
            switch (entityType) {
            case ET_ARROW_AND_DEFAULT:
            case ET_CATAPULT:
            case ET_TREBUCHET:
            case ET_MANGONEL:
            case ET_CROSSBOWARROW:
            case ET_BALLISTA:
            case ET_COW_FLYING:
            case ET_UNKNOWN_24:
            case ET_UNKNOWN_25:
            case ET_IMPACT_DEBRIS:
            case ET_UNKNOWN_32:
            case ET_SLINGER:
            case ET_FIRETHROWER:
            case ET_UNKNOWN_35:
            case ET_FIRETHROWER_UNTARGETED:
            case ET_FIREBALLISTA:
            case ET_UNKNOWN_91:
            case ET_UNKNOWN_92:
            case ET_UNKNOWN_93:
            case ET_UNKNOWN_94:
                // projectiles need a start and a target tile on the map
                uint tileY = microY / 8;
                uint tileX = microX / 8;
                if (tileX > MC_MAP_XY_LIMIT_MIN_1 || tileY > MC_MAP_XY_LIMIT_MIN_1
                    || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT + tileX]
                        == 0) {
                    return 0;
                }
                tileY = targetY / 8;
                tileX = targetX / 8;
                if (tileX > MC_MAP_XY_LIMIT_MIN_1) {
                    return 0;
                }
                if (tileY > MC_MAP_XY_LIMIT_MIN_1) {
                    return 0;
                }
                if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT + tileX] == 0) {
                    return 0;
                }
            }
            if (entityID < Enums::EC_POPUP_RESERVED) {
                this->entityArray[entityID].uid = 0;
            } else {
                this->entityArray[entityID].uid = DAT_GameCore::instance.uniqueGameObjectTracker;
                ++DAT_GameCore::instance.uniqueGameObjectTracker;
            }
            dword const spawnTime = DAT_GameCore::instance.mapTimeInTicks;
            this->entityArray[entityID].targetY = (short)targetY;
            this->entityArray[entityID].unitID_OR_seaGullID = (short)unitID;
            this->entityArray[entityID].targetZ = (short)targetZUnk;
            this->entityArray[entityID].field_0x34 = spawnTime;
            this->entityArray[entityID].unitID = (short)variant;
            this->entityArray[entityID].owner = (short)ownerPlayerID;
            this->entityArray[entityID].microX = (short)microX;
            this->entityArray[entityID].heightDifference = targetZUnk - totalHeight;
            this->entityArray[entityID].x_2 = (short)microX;
            this->entityArray[entityID].logicalState = Enums::ELS_SPAWNED;
            this->entityArray[entityID].microY = (short)microY;
            this->entityArray[entityID].targetX = (short)targetX;
            this->entityArray[entityID].y_2 = (short)microY;
            short const height = (short)totalHeight;
            this->entityArray[entityID].height = height;
            this->entityArray[entityID].startingHeight_2 = height;
            this->entityArray[entityID].height_2 = height;
            this->entityArray[entityID].startingHeight = height;
            this->entityArray[entityID].blendStrength = 0;
            // sets DAT_TempBuildingOrientation
            MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::somethingWithProjectileDistance,
                DAT_DirectionAlgorithmState::ptr)(microX, microY, targetX, targetY);
            this->entityArray[entityID].orientation = DAT_DirectionAlgorithmState::instance.orientation;
            // fixme: both arms store 0, but the original tests the game mode; one plain store drops that test
            if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY) {
                this->entityArray[entityID].colorUnk = 0;
            } else {
                this->entityArray[entityID].colorUnk = 0;
            }
            if (entityType == ET_FLAG_1 || entityType == ET_FLAG_4 || entityType == ET_FLAG_2
                || entityType == ET_FLAG_3) {
                this->entityArray[entityID].colorUnk = ownerColorUnk;
            }
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::setProjectileEntityValues2, this)(entityID, entityType);
            if (this->entityArray[entityID].rng_2 != 0) {
                this->entityArray[entityID].gmID = 145;
            }
            this->entityArray[entityID].field_0x12 = 0;
            this->entityArray[entityID].unknownAnimationFrameRelated = 0;
            if (entityType == ET_DUST_CLOUD) {
                if (variant == 1) {
                    this->entityArray[entityID].unknownAnimationFrameRelated = 200;
                }
            }
            if (entityType == ET_UNKNOWN_8) {
                this->entityArray[entityID].rng_1 = DAT_UnitsState::instance.units[unitID].fixedRng;
            } else {
                this->entityArray[entityID].rng_1 = SEC_RNG::instance.currentNumber2;
                if (entityID >= Enums::EC_POPUP_RESERVED) {
                    MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
                }
                if (entityType == ET_SEAGULLUnk) {
                    this->entityArray[entityID].rng_2 = SEC_RNG::instance.currentNumber2 % 100 + 120;
                } else if (entityType == ET_UNKNOWN_31) {
                    if (unitID != 0) {
                        this->entityArray[entityID].unkOne_1 = 2;
                    }
                } else if (entityType == ET_HEADS_ON_SPIKES) {
                    this->entityArray[entityID].rng_2 = SEC_RNG::instance.currentNumber2 % 500 + 300;
                    this->entityArray[entityID].rng_1 = ownerColorUnk;
                }
            }
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::initializeProjectileVelocities, this)(
                entityID, microX, microY, totalHeight, targetX, targetY, targetZUnk);
            if (this->entityArray[entityID].entityType == ET_UNKNOWN_24) {
                this->entityArray[entityID].entityType = ET_ARROW_AND_DEFAULT;
            }
            if (this->entityArray[entityID].entityType == ET_UNKNOWN_25) {
                this->entityArray[entityID].entityType = ET_CROSSBOWARROW;
            }
            if (this->entityArray[entityID].entityType == ET_UNKNOWN_35) {
                this->entityArray[entityID].entityType = ET_SLINGER;
            }
            if (this->entityArray[entityID].entityType == ET_FIRETHROWER_UNTARGETED) {
                this->entityArray[entityID].entityType = ET_FIRETHROWER;
            }
            if (isBurningUnk) {
                this->entityArray[entityID].gmLookupValue = 1;
            }
            if (entityID != 0) {
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processEntityHitBuildingOrUnit, this)(entityID);
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::calculateEntityDrawOffset, this)(entityID);
                int const previousEntityID = DAT_CurrentEntityID::instance;
                DAT_CurrentEntityID::instance = entityID;
                DAT_EntityDefinedData::instance.EntityCallbacks[this->entityArray[entityID].entityType]();
                DAT_CurrentEntityID::instance = previousEntityID;
            }
            return entityID;
        }

    }
}
}
