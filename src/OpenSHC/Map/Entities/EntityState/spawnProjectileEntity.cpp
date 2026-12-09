#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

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

        using Map::Entities::EntityType;

        // FUNCTION: STRONGHOLDCRUSADER 0x00404AE0
        uint EntityState::spawnProjectileEntity(int unitID, undefined4 playerID1, uint ownerColorUnk, int microX,
            int microY, int totalHeight, int targetX, int targetY, int targetZUnk, EntityType entityType, int param_11)
        {
            BOOL bVar1;
            dword dVar2;
            uint uVar5;
            uint uVar6;
            short sVar7;
            uint entityID;
            bVar1 = FALSE;
            if (((0x2b < (int)entityType) && ((int)entityType < 0x5b)) || (0x5e < (int)entityType)) {
                return 0;
            }
            if (entityType != ~Map::Entities::ET_UNKNOWN) {
                if ((uint)(entityType - Map::Entities::ET_GOLD_POPUP) <= 7) {
                    for (entityID = 1; (int)entityID < 25; entityID++) {
                        if (this->entityArray[entityID].logicalState == Enums::ELS_UNUSED) {
                            break;
                        }
                        if ((int)entityID >= 24) {
                            return 0;
                        }
                    }
                } else {
                    for (entityID = this->everyTenTicks; (int)entityID < 3000; entityID++) {
                        if (this->entityArray[entityID].logicalState == Enums::ELS_UNUSED) {
                            break;
                        }
                        if ((int)entityID >= 2999) {
                            switch (entityType) {
                            case Map::Entities::ET_ARROW_AND_DEFAULT:
                            case Map::Entities::ET_CATAPULT:
                            case Map::Entities::ET_TREBUCHET:
                            case Map::Entities::ET_MANGONEL:
                            case Map::Entities::ET_CROSSBOWARROW:
                            case Map::Entities::ET_UNKNOWN_8:
                            case Map::Entities::ET_COW_POISON_CLOUD:
                            case Map::Entities::ET_COW_FLYING:
                            case ((EntityType)0x18):
                            case ((EntityType)0x19):
                            case Map::Entities::EntityTypeInt__ET_EXPLOSION:
                            case Map::Entities::ET_SLINGER:
                            case Map::Entities::ET_FIRETHROWER:
                            case Map::Entities::ET_FIRETHROWER | Map::Entities::ET_ARROW_AND_DEFAULT:
                            case Map::Entities::ET_FIRETHROWER_UNTARGETED:
                            case Map::Entities::ET_FIREBALLISTA:
                            case ((EntityType)0x5b):
                            case ((EntityType)0x5c):
                            case ((EntityType)0x5d):
                            case ((EntityType)0x5e):
                                this->maxEntityCount = 3000;
                                for (entityID = 25; (int)entityID < 3000; entityID++) {
                                    if (this->entityArray[entityID].logicalState == Enums::ELS_UNUSED) {
                                        goto found;
                                    }
                                    switch (this->entityArray[entityID].entityType) {
                                    case Map::Entities::ET_FIRE:
                                    case Map::Entities::ET_DUST_CLOUD:
                                    case Map::Entities::ET_IMPACT_DEBRIS:
                                    case Map::Entities::ET_UNKNOWN_30:
                                    case ((EntityType)0x1f):
                                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::deleteEntity, this)(
                                            entityID);
                                        goto found;
                                    }
                                }
                            }
                            this->everyTenTicks = 2999;
                            return 0;
                        }
                    }
                    if ((int)entityID >= this->maxEntityCount) {
                        this->maxEntityCount = entityID + 1;
                    }
                    this->everyTenTicks = entityID;
                }
            } else {
                entityID = 0;
                entityType = Map::Entities::ET_UNKNOWN_8;
            }
        found:
            this->entityArray[entityID].rng_2 = 0;
            if (entityType == ((EntityType)0x5b)) {
                bVar1 = TRUE;
                this->entityArray[entityID].rng_2 = 1;
                entityType = Map::Entities::ET_ARROW_AND_DEFAULT;
            } else if (entityType == Map::Entities::ET_FIREBALLISTA) {
                bVar1 = TRUE;
                this->entityArray[entityID].field_0xd0 = 1;
                entityType = Map::Entities::ET_BALLISTA;
            } else {
                if ((entityType == Map::Entities::ET_FIRETHROWER)
                    || (entityType == Map::Entities::ET_FIRETHROWER_UNTARGETED)) {
                    bVar1 = TRUE;
                }
                if (entityType == ((EntityType)0x5c)) {
                    bVar1 = TRUE;
                    this->entityArray[entityID].rng_2 = 1;
                    entityType = ((EntityType)0x18);
                } else if (entityType == ((EntityType)0x5d)) {
                    bVar1 = TRUE;
                    this->entityArray[entityID].rng_2 = 2;
                    entityType = Map::Entities::ET_ARROW_AND_DEFAULT;
                } else if (entityType == ((EntityType)0x5e)) {
                    bVar1 = TRUE;
                    this->entityArray[entityID].rng_2 = 2;
                    entityType = ((EntityType)0x18);
                } else if (entityType == Map::Entities::ET_IMPACT_DEBRIS) {
                    targetX = targetX + -0xa0 + ((int)SEC_RNG::instance.currentNumber2 % 0x50) * 4;
                    targetY = targetY + -0xa0 + (((int)SEC_RNG::instance.currentNumber2 >> 8) % 0x50) * 4;
                } else if (entityType == ((EntityType)0x20)) {
                    targetX = targetX + -0x18 + (int)SEC_RNG::instance.currentNumber2 % 0x30;
                    targetY = targetY + -0x18 + ((int)SEC_RNG::instance.currentNumber2 >> 8) % 0x30;
                }
            }
            switch (entityType) {
            case Map::Entities::ET_ARROW_AND_DEFAULT:
            case Map::Entities::ET_CATAPULT:
            case Map::Entities::ET_TREBUCHET:
            case Map::Entities::ET_MANGONEL:
            case Map::Entities::ET_CROSSBOWARROW:
            case Map::Entities::ET_BALLISTA:
            case Map::Entities::ET_COW_FLYING:
            case ((EntityType)0x18):
            case ((EntityType)0x19):
            case Map::Entities::ET_IMPACT_DEBRIS:
            case ((EntityType)0x20):
            case Map::Entities::ET_SLINGER:
            case Map::Entities::ET_FIRETHROWER:
            case Map::Entities::ET_FIRETHROWER | Map::Entities::ET_ARROW_AND_DEFAULT:
            case Map::Entities::ET_FIRETHROWER_UNTARGETED:
            case Map::Entities::ET_FIREBALLISTA:
            case ((EntityType)0x5b):
            case ((EntityType)0x5c):
            case ((EntityType)0x5d):
            case ((EntityType)0x5e):
                uVar6 = microY / 8;
                uVar5 = microX / 8;
                if (((399 < uVar5) || (399 < uVar6)) || (*(char*)(uVar6 * 400 + 0x21aec98 + uVar5) == '\0')) {
                    return 0;
                }
                uVar6 = targetY / 8;
                uVar5 = targetX / 8;
                if (399 < uVar5) {
                    return 0;
                }
                if (399 < uVar6) {
                    return 0;
                }
                if (*(char*)(uVar6 * 400 + 0x21aec98 + uVar5) == '\0') {
                    return 0;
                }
            }
            if ((int)entityID < 0x19) {
                this->entityArray[entityID].uid = 0;
            } else {
                this->entityArray[entityID].uid = DAT_GameCore::instance.uniqueGameObjectTracker;
                DAT_GameCore::instance.uniqueGameObjectTracker = DAT_GameCore::instance.uniqueGameObjectTracker + 1;
            }
            /*
              Reading mapTimeInTicks after the targetY store instead of before it
              (`targetY = ...; dVar2 = mapTimeInTicks;`) is structurally closer:
              structural_diff kind 0.9946 -> 0.9973 (delta 0 both), but reccmp drops
              98.4% -> 98.2% (normalized 86.3% -> 85.1%), so the higher-raw order
              stays. In that form the targetY store moves up to the start of the
              block, but ahead of the unitID_OR_seaGullID store instead of after
              it, the mapTimeInTicks load takes eax instead of ecx, the targetX
              store still comes after heightDifference where the original makes
              it right after unitID_OR_seaGullID, and the param_11 load
              (ax) comes late instead of first.
             */
            dVar2 = DAT_GameCore::instance.mapTimeInTicks;
            this->entityArray[entityID].targetY = (short)targetY;
            this->entityArray[entityID].unitID_OR_seaGullID = (short)unitID;
            this->entityArray[entityID].targetZ = (short)targetZUnk;
            this->entityArray[entityID].field_0x34 = dVar2;
            this->entityArray[entityID].unitID = (short)param_11;
            this->entityArray[entityID].owner = (short)playerID1;
            this->entityArray[entityID].microX = (short)microX;
            this->entityArray[entityID].heightDifference = targetZUnk - totalHeight;
            this->entityArray[entityID].x_2 = (short)microX;
            this->entityArray[entityID].logicalState = Enums::ELS_SPAWNED;
            this->entityArray[entityID].microY = (short)microY;
            this->entityArray[entityID].targetX = (short)targetX;
            this->entityArray[entityID].y_2 = (short)microY;
            sVar7 = (short)totalHeight;
            this->entityArray[entityID].height = sVar7;
            this->entityArray[entityID].startingHeight_2 = sVar7;
            this->entityArray[entityID].height_2 = sVar7;
            this->entityArray[entityID].startingHeight = sVar7;
            this->entityArray[entityID].blendStrength = 0;
            /*
              sets DAT_TempBuildingOrientation
             */
            MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::somethingWithProjectileDistance,
                DAT_DirectionAlgorithmState::ptr)(microX, microY, targetX, targetY);
            this->entityArray[entityID].orientation = DAT_DirectionAlgorithmState::instance.orientation;
            if (DAT_GameSynchronyState::instance.currentGameMode != 0) {
                this->entityArray[entityID].colorUnk = 0;
            } else {
                this->entityArray[entityID].colorUnk = 0;
            }
            if ((((entityType == Map::Entities::ET_FLAG_1) || (entityType == Map::Entities::ET_FLAG_4))
                    || (entityType == Map::Entities::ET_FLAG_2))
                || (entityType == Map::Entities::ET_FLAG_3)) {
                this->entityArray[entityID].colorUnk = ownerColorUnk;
            }
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::setProjectileEntityValues2, this)(entityID, entityType);
            if (this->entityArray[entityID].rng_2 != 0) {
                this->entityArray[entityID].gmID = 0x91;
            }
            this->entityArray[entityID].field_0x12 = 0;
            this->entityArray[entityID].unknownAnimationFrameRelated = 0;
            if (entityType == Map::Entities::ET_DUST_CLOUD) {
                if (param_11 == 1) {
                    this->entityArray[entityID].unknownAnimationFrameRelated = 200;
                }
            }
            if (entityType == Map::Entities::ET_UNKNOWN_8) {
                this->entityArray[entityID].rng_1 = DAT_UnitsState::instance.units[unitID].fixedRng;
            } else {
                this->entityArray[entityID].rng_1 = (int)SEC_RNG::instance.currentNumber2;
                if ((int)entityID >= 25) {
                    MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
                }
                if (entityType == Map::Entities::ET_SEAGULLUnk) {
                    this->entityArray[entityID].rng_2 = SEC_RNG::instance.currentNumber2 % 100 + 120;
                } else if (entityType == ((EntityType)0x1f)) {
                    if (unitID) {
                        this->entityArray[entityID].unkOne_1 = 2;
                    }
                } else if (entityType == Map::Entities::ET_HEADS_ON_SPIKES) {
                    this->entityArray[entityID].rng_2 = SEC_RNG::instance.currentNumber2 % 500 + 300;
                    this->entityArray[entityID].rng_1 = ownerColorUnk;
                }
            }
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::initializeProjectileVelocities, this)(
                entityID, microX, microY, totalHeight, targetX, targetY, targetZUnk);
            if (this->entityArray[entityID].entityType == ((EntityType)0x18)) {
                this->entityArray[entityID].entityType = Map::Entities::ET_ARROW_AND_DEFAULT;
            }
            if (this->entityArray[entityID].entityType == ((EntityType)0x19)) {
                this->entityArray[entityID].entityType = Map::Entities::ET_CROSSBOWARROW;
            }
            if (this->entityArray[entityID].entityType
                == (Map::Entities::ET_FIRETHROWER | Map::Entities::ET_ARROW_AND_DEFAULT)) {
                this->entityArray[entityID].entityType = Map::Entities::ET_SLINGER;
            }
            if (this->entityArray[entityID].entityType == Map::Entities::ET_FIRETHROWER_UNTARGETED) {
                this->entityArray[entityID].entityType = Map::Entities::ET_FIRETHROWER;
            }
            if (bVar1) {
                this->entityArray[entityID].gmLookupValue = 1;
            }
            if (entityID) {
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processEntityHitBuildingOrUnit, this)(entityID);
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::calculateEntityDrawOffset, this)(entityID);
                uVar5 = DAT_CurrentEntityID::instance;
                DAT_CurrentEntityID::instance = entityID;
                ((void (*)())DAT_EntityDefinedData::instance
                        .EntityCallbacks[(short)this->entityArray[entityID].entityType])();
                DAT_CurrentEntityID::instance = uVar5;
            }
            return entityID;
        }

    }
}
}
