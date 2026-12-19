#include "../EntityState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using Map::Entities::EntityType;

        // FUNCTION: STRONGHOLDCRUSADER 0x004087C0
        void EntityState::updateEntities()
        {
            if (DAT_GameState.gameTicksLoadBalancer % 10 == 0) {
                this->everyTenTicks = 25;
            }
            this->totalEntityCount = 0;
            int newMaxEntityCount = 0;
            for (DAT_CurrentEntityID = 1; (int)DAT_CurrentEntityID < this->maxEntityCount;
                DAT_CurrentEntityID = DAT_CurrentEntityID + 1) {
                if (this->entityArray[DAT_CurrentEntityID].logicalState == Enums::ELS_UNUSED) {
                    continue;
                }
                newMaxEntityCount = DAT_CurrentEntityID + 1;
                this->totalEntityCount++;
                switch (this->entityArray[DAT_CurrentEntityID].logicalState) {
                case 1:
                    this->entityArray[DAT_CurrentEntityID].logicalState = Enums::ELS_ACTIVE;
                    break;
                case 5:
                    this->entityArray[DAT_CurrentEntityID].logicalState = Enums::ELS_ACTIVE_NO_MOVE;
                    break;
                case 4:
                    this->activateProjectileEntity(DAT_CurrentEntityID);
                    break;
                case 7:
                    this->tickEntityDecayCounter(DAT_CurrentEntityID);
                    continue;
                case 8:
                    this->tickEntityDecayCounter(DAT_CurrentEntityID);
                    break;
                case 3:
                    this->deleteEntity(DAT_CurrentEntityID);
                    continue;
                }
                if (DAT_CurrentEntityID == this->entityArray[DAT_CurrentEntityID].nextEntityOnThisTileByID) {
                    this->deleteEntity(DAT_CurrentEntityID);
                    continue;
                }
                if (this->entityArray[DAT_CurrentEntityID].field_0x12
                    >= this->entityArray[DAT_CurrentEntityID].unkOne_1) {
                    this->entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated++;
                    this->entityArray[DAT_CurrentEntityID].field_0x12 = 0;
                }
                this->entityArray[DAT_CurrentEntityID].field_0x12++;
                if (this->entityArray[DAT_CurrentEntityID].logicalState != Enums::ELS_ACTIVE_NO_MOVE) {
                    switch (this->entityArray[DAT_CurrentEntityID].entityType) {
                    case Map::Entities::ET_FIRE:
                        break;
                    case Map::Entities::ET_DUST_CLOUD:
                        if (this->entityArray[DAT_CurrentEntityID].unitID != 2) {
                            if (this->entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated & 1) {
                                this->doSomethingWithOtherEntitiesOnTile(DAT_CurrentEntityID);
                                this->entityArray[DAT_CurrentEntityID].height++;
                                short const stepX = this->entityArray[DAT_CurrentEntityID].startingAngle;
                                int const frameX = this->entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated;
                                if (stepX < 0) {
                                    if (frameX % stepX == 0) {
                                        this->entityArray[DAT_CurrentEntityID].microX--;
                                    }
                                } else if (frameX % stepX == 0) {
                                    this->entityArray[DAT_CurrentEntityID].microX++;
                                }
                                short const stepY = this->entityArray[DAT_CurrentEntityID].velocityUnk;
                                int const frameY = this->entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated;
                                if (stepY < 0) {
                                    if (frameY % stepY == 0) {
                                        this->entityArray[DAT_CurrentEntityID].microY--;
                                    }
                                } else if (frameY % stepY == 0) {
                                    this->entityArray[DAT_CurrentEntityID].microY++;
                                }
                                this->processEntityHitBuildingOrUnit(DAT_CurrentEntityID);
                                this->calculateEntityDrawOffset(DAT_CurrentEntityID);
                            }
                        } else {
                            if (this->entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated & 1) {
                                this->doSomethingWithOtherEntitiesOnTile(DAT_CurrentEntityID);
                                this->entityArray[DAT_CurrentEntityID].height++;
                                int const frameX = this->entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated;
                                short const stepX = this->entityArray[DAT_CurrentEntityID].startingAngle;
                                if (stepX < 0) {
                                    if (frameX % stepX == 0) {
                                        this->entityArray[DAT_CurrentEntityID].microX--;
                                    }
                                } else if (frameX % stepX == 0) {
                                    this->entityArray[DAT_CurrentEntityID].microX++;
                                }
                                short const stepY = this->entityArray[DAT_CurrentEntityID].velocityUnk;
                                int const frameY = this->entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated;
                                if (stepY < 0) {
                                    if (frameY % stepY == 0) {
                                        this->entityArray[DAT_CurrentEntityID].microY--;
                                    }
                                } else if (frameY % stepY == 0) {
                                    this->entityArray[DAT_CurrentEntityID].microY++;
                                }
                                this->processEntityHitBuildingOrUnit(DAT_CurrentEntityID);
                                this->calculateEntityDrawOffset(DAT_CurrentEntityID);
                            }
                        }
                        break;
                    case Map::Entities::EntityTypeInt__ET_EXPLOSION:
                    case Map::Entities::ET_GOLD_POPUP:
                    case Map::Entities::ET_POPULARITY_POPUP:
                    case Map::Entities::ET_TRADE_BUY_POPUP:
                    case Map::Entities::ET_TRADE_SELL_POPUP:
                        this->entityArray[DAT_CurrentEntityID].height++;
                        break;
                    case Map::Entities::ET_COW_POISON_CLOUD:
                        this->entityArray[DAT_CurrentEntityID].velocityUnk++;
                        if (this->entityArray[DAT_CurrentEntityID].velocityUnk > 30) {
                            this->doSomethingWithOtherEntitiesOnTile(DAT_CurrentEntityID);
                            if (this->entityArray[DAT_CurrentEntityID].velocityUnk != 1000) {
                                this->entityArray[DAT_CurrentEntityID].graphicRotationUnk--;
                                if ((short)this->entityArray[DAT_CurrentEntityID].graphicRotationUnk <= 0) {
                                    this->entityArray[DAT_CurrentEntityID].graphicRotationUnk
                                        = (short)(char)((*((char*)&SEC_RNG.currentNumber2 + 1)) & 0x3f);
                                    this->entityArray[DAT_CurrentEntityID].startingAngle
                                        = ((char)SEC_RNG.currentNumber2 >> 4) & 7U;
                                    SEC_RNG.nextRandomNumber2();
                                }
                            }
                            this->entityArray[DAT_CurrentEntityID].velocityUnk = 0;
                            switch (this->entityArray[DAT_CurrentEntityID].startingAngle) {
                            case 0:
                                this->entityArray[DAT_CurrentEntityID].microY--;
                                break;
                            case 4:
                                this->entityArray[DAT_CurrentEntityID].microY++;
                                break;
                            case 2:
                                this->entityArray[DAT_CurrentEntityID].microX++;
                                break;
                            case 6:
                                this->entityArray[DAT_CurrentEntityID].microX--;
                                break;
                            case 7:
                                this->entityArray[DAT_CurrentEntityID].microX--;
                                this->entityArray[DAT_CurrentEntityID].microY--;
                                break;
                            case 1:
                                this->entityArray[DAT_CurrentEntityID].microX++;
                                this->entityArray[DAT_CurrentEntityID].microY--;
                                break;
                            case 5:
                                this->entityArray[DAT_CurrentEntityID].microX--;
                                this->entityArray[DAT_CurrentEntityID].microY++;
                                break;
                            case 3:
                                this->entityArray[DAT_CurrentEntityID].microX++;
                                this->entityArray[DAT_CurrentEntityID].microY++;
                                break;
                            }
                            this->processEntityHitBuildingOrUnit(DAT_CurrentEntityID);
                            this->calculateEntityDrawOffset(DAT_CurrentEntityID);
                        }
                        this->entityArray[DAT_CurrentEntityID].height
                            = DAT_TileMapState.HeightLayer[this->entityArray[DAT_CurrentEntityID].tile] + 20;
                        break;
                    case Map::Entities::ET_FLAG_1:
                    case Map::Entities::ET_FLAG_4:
                    case Map::Entities::ET_FLAG_2:
                    case Map::Entities::ET_FLAG_3:
                    case Map::Entities::ET_BRAZIER:
                    case Map::Entities::ET_HEADS_ON_SPIKES:
                        this->doSomethingWithOtherEntitiesOnTile(DAT_CurrentEntityID);
                        this->processEntityHitBuildingOrUnit(DAT_CurrentEntityID);
                        break;
                    default:
                        this->entityArray[DAT_CurrentEntityID].screenDirection
                            = (short)this->entityArray[DAT_CurrentEntityID].orientation - 60;
                        this->entityArray[DAT_CurrentEntityID].screenDirection
                            -= (short)DAT_TileMapState.mapOrientation * 2;
                        if (this->entityArray[DAT_CurrentEntityID].screenDirection < 0) {
                            this->entityArray[DAT_CurrentEntityID].screenDirection += 16;
                        }
                        if (this->entityArray[DAT_CurrentEntityID].speedUnk != 0.0
                            && this->entityArray[DAT_CurrentEntityID].gmLookupValue != 0
                            && this->entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround == 0) {
                            if (this->entityArray[DAT_CurrentEntityID].gmLookupValue != 3) {
                                this->spawnEntityEffect2(this->entityArray[DAT_CurrentEntityID].microX,
                                    this->entityArray[DAT_CurrentEntityID].microY,
                                    this->entityArray[DAT_CurrentEntityID].height,
                                    Map::Entities::ET_FIRETHROW_SECONDARY,
                                    this->entityArray[DAT_CurrentEntityID].gmLookupValue);
                            } else {
                                this->spawnEntityEffect1(this->entityArray[DAT_CurrentEntityID].microX,
                                    this->entityArray[DAT_CurrentEntityID].microY,
                                    this->entityArray[DAT_CurrentEntityID].height, Map::Entities::ET_ARROWS_SECONDARY,
                                    this->entityArray[DAT_CurrentEntityID].gmID,
                                    this->entityArray[DAT_CurrentEntityID].graphicType2);
                            }
                        }
                        if (this->entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround == 0) {
                            this->moveProjectileEntity(DAT_CurrentEntityID);
                        }
                    }
                }
                ((void (*)())
                        DAT_EntityDefinedData.EntityCallbacks[this->entityArray[DAT_CurrentEntityID].entityType])();
                if (this->entityArray[DAT_CurrentEntityID].entityType == Map::Entities::ET_SEAGULLUnk) {
                    this->processSeaGulls(this->entityArray[DAT_CurrentEntityID].unitID_OR_seaGullID);
                }
            }
            this->maxEntityCount = newMaxEntityCount;
        }

    }
}
}
