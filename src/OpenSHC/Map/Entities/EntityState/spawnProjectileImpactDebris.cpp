#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using Map::Entities::EntityType;

        // FUNCTION: STRONGHOLDCRUSADER 0x00405DA0
        void EntityState::spawnProjectileImpactDebris(int param_1)
        {
            int const microX = this->entityArray[param_1].microX;
            int const microY = this->entityArray[param_1].microY;
            int targetX = 0;
            int targetY = 0;
            int y = microY & 7;
            int x = microX & 7;
            uint const wallFlags = MACRO_CALL_MEMBER(Map::TileMapState_Func::setBitFlagBasedOnWallTowerGatehouseOrKeep,
                DAT_TileMapState::ptr)(microX / 8, microY / 8);
            switch (this->entityArray[param_1].orientation) {
            case 0x3c:
            case 0x40:
            case 0x44:
            case 0x48:
            straight:
                targetX = this->entityArray[param_1].x_2;
                targetY = this->entityArray[param_1].y_2;
                break;
            case 0x3d:
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & 0xa) {
                    case 2:
                        x = 100;
                        break;
                    case 0:
                    case 8:
                        y = 100;
                        break;
                    case 0xa:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x3e:
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & 0xa) {
                    case 2:
                        x = 100;
                        break;
                    case 0:
                    case 8:
                        y = 100;
                        break;
                    case 0xa:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x3f:
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & 0xa) {
                    case 8:
                        y = 100;
                        break;
                    case 0:
                    case 2:
                        x = 100;
                        break;
                    case 0xa:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x41:
                if (x == y) {
                    switch (wallFlags & 0x82) {
                    case 0x80:
                        x = 100;
                        break;
                    case 0:
                    case 2:
                        y = 100;
                        break;
                    case 0x82:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x42:
                if (x == y) {
                    switch (wallFlags & 0x82) {
                    case 0x80:
                        x = 100;
                        break;
                    case 0:
                    case 2:
                        y = 100;
                        break;
                    case 0x82:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x43:
                if (x == y) {
                    switch (wallFlags & 0x82) {
                    case 2:
                        y = 100;
                        break;
                    case 0:
                    case 0x80:
                        x = 100;
                        break;
                    case 0x82:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x45:
                x = 7 - x;
                if (x == y) {
                    switch (wallFlags & 0xa0) {
                    case 0x20:
                        x = 100;
                        break;
                    case 0:
                    case 0x80:
                        y = 100;
                        break;
                    case 0xa0:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x46:
                x = 7 - x;
                if (x == y) {
                    switch (wallFlags & 0xa0) {
                    case 0x20:
                        x = 100;
                        break;
                    case 0:
                    case 0x80:
                        y = 100;
                        break;
                    case 0xa0:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x47:
                x = 7 - x;
                if (x == y) {
                    switch (wallFlags & 0xa0) {
                    case 0x80:
                        y = 100;
                        break;
                    case 0:
                    case 0x20:
                        x = 100;
                        break;
                    case 0xa0:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x49:
                x = 7 - x;
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & 0x28) {
                    case 8:
                        y = 100;
                        break;
                    case 0:
                    case 0x20:
                        x = 100;
                        break;
                    case 0x28:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x4a:
                x = 7 - x;
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & 0x28) {
                    case 0x20:
                        x = 100;
                        break;
                    case 0:
                    case 8:
                        y = 100;
                        break;
                    case 0x28:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x4b:
                x = 7 - x;
                y = 7 - y;
                if (x == y) {
                    switch (wallFlags & 0x28) {
                    case 0x20:
                        x = 100;
                        break;
                    case 0:
                    case 8:
                        y = 100;
                        break;
                    case 0x28:
                        goto straight;
                    }
                }
                if (x > y) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            }
            for (int i = 0; i < this->entityArray[param_1].rng_1 % 8 + 5; i++) {
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(0, 0, 0, microX, microY,
                    this->entityArray[param_1].height, targetX, targetY, 8, Map::Entities::ET_IMPACT_DEBRIS, 0);
            }
            int const height = this->entityArray[param_1].height;
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(
                0, 0, 0, microX, microY, height, microX + 1, microY + 1, height, Map::Entities::ET_UNKNOWN_30, 0);
        }

    }
}
}
