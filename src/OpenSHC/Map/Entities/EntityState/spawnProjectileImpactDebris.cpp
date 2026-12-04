#include "../EntityState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Enums/NeighbourMask.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00405DA0
        void EntityState::spawnProjectileImpactDebris(int entityID)
        {
            int const microX = this->entityArray[entityID].microX;
            int const microY = this->entityArray[entityID].microY;
            int targetX = 0;
            int targetY = 0;
            int y = microY & 7;
            int x = microX & 7;
            uint const wallFlags = MACRO_CALL_MEMBER(Map::TileMapState_Func::setBitFlagBasedOnWallTowerGatehouseOrKeep,
                DAT_TileMapState::ptr)(microX / 8, microY / 8);
            // orientation - 60 is one of sixteen directions; 60, 64, 68 and 72 run along an axis and keep
            // their target, the others bounce off the wall side the sub-tile position is closer to.
            switch (this->entityArray[entityID].orientation) {
            case 60:
            case 64:
            case 68:
            case 72:
            straight:
                targetX = this->entityArray[entityID].x_2;
                targetY = this->entityArray[entityID].y_2;
                break;
            case 61:
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_WEST:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        y = 100;
                        break;
                    case (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 62:
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_WEST:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        y = 100;
                        break;
                    case (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 63:
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_SOUTH:
                        y = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_WEST:
                        x = 100;
                        break;
                    case (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 65:
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_WEST)) {
                    case Map::Enums::NM_NORTH:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_WEST:
                        y = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_WEST):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 66:
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_WEST)) {
                    case Map::Enums::NM_NORTH:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_WEST:
                        y = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_WEST):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 67:
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_WEST)) {
                    case Map::Enums::NM_WEST:
                        y = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_NORTH:
                        x = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_WEST):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 69:
                x = 7 - x;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_EAST)) {
                    case Map::Enums::NM_EAST:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_NORTH:
                        y = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_EAST):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 70:
                x = 7 - x;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_EAST)) {
                    case Map::Enums::NM_EAST:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_NORTH:
                        y = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_EAST):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 71:
                x = 7 - x;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_EAST)) {
                    case Map::Enums::NM_NORTH:
                        y = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_EAST:
                        x = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_EAST):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 73:
                x = 7 - x;
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_SOUTH:
                        y = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_EAST:
                        x = 100;
                        break;
                    case (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 74:
                x = 7 - x;
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_EAST:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        y = 100;
                        break;
                    case (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 75:
                x = 7 - x;
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_EAST:
                        x = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        y = 100;
                        break;
                    case (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            }
            for (int i = 0; i < this->entityArray[entityID].rng_1 % 8 + 5; i++) {
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(0, 0, 0, microX, microY,
                    this->entityArray[entityID].height, targetX, targetY, 8, (EntityType)27, 0);
            }
            int const height = this->entityArray[entityID].height;
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(
                0, 0, 0, microX, microY, height, microX + 1, microY + 1, height, ET_UNKNOWN_30, 0);
        }

    }
}
}
