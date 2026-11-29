#include "../../../Map.func.hpp"
#include "../EntityState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00402E20
        uint EntityState::computeLineOfSightDistance(
            int x, int y, int height, int targetX, int targetY, int targetHeight, int param_7)
        {
            int lastTile = -1;
            int building = -1;
            int steps = 100000;
            int lastHeight = 0;
            int clearance = 0;
            BOOL clear = TRUE;
            BOOL blocked = FALSE;
            if (height > targetHeight + 54) {
                clearance = 100;
            }
            int const tileX = x / 8;
            int const tileY = y / 8;
            int const startTile = DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile + tileX;
            int curX = x;
            int curY = y;
            if (DAT_TileMapState::instance.LogicLayer[startTile] & 0x10000000) {
                height = height + 10;
            }
            if (DAT_TileMapState::instance.BuildingLayer[startTile] != 0) {
                building = DAT_TileMapState::instance.BuildingLayer[startTile];
            }
            int dY;
            if (y > targetY) {
                dY = y - targetY;
            } else {
                dY = targetY - y;
            }
            int dX;
            if (x > targetX) {
                dX = x - targetX;
            } else {
                dX = targetX - x;
            }
            int const stepX = x <= targetX ? 1 : -1;
            int const stepY = y <= targetY ? 1 : -1;
            if (dX == 0) {
                if (dY != 0) {
                    if (clearance >= 28) {
                        clearance = 28;
                    }
                    this->lineOfSightClearanceSteps = clearance;
                    clearance = clearance / 2;
                    for (steps = 0; steps < 1000; steps++) {
                        curY += stepY;
                        if ((steps & 1) && param_7 == 0) {
                            int const tile
                                = DAT_ViewportRenderState::instance.translationMatrix[curY / 8].addXgetTile + tileX;
                            if (!(DAT_TileMapState::instance.LogicLayer[tile] & 0x400300)) {
                                clear = FALSE;
                                this->lineOfSightClearanceSteps = steps;
                            }
                            if (clearance == 0) {
                                if (lastTile != tile) {
                                    blocked = FALSE;
                                    uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                                    if ((flags & 0x80) != 0
                                        || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                            && (!clear || !(flags & 0x400200)))) {
                                        blocked = TRUE;
                                        lastHeight = MACRO_CALL_MEMBER(
                                            Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 1);
                                        if (abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                                            return 0;
                                        }
                                    }
                                } else if (blocked
                                    && abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                                    return 0;
                                }
                            } else {
                                clearance--;
                            }
                            lastTile = tile;
                        }
                        if (x == targetX && curY == targetY) {
                            break;
                        }
                    }
                }
            } else if (dY != 0) {
                if (dY > dX) {
                    int const twoDX = dX * 2;
                    int error = twoDX - dY;
                    int const diagStep = twoDX - dY * 2;
                    if (height > targetHeight && clearance != 0) {
                        int n = abs(targetY - y) / 8 - 1;
                        if (n > 4) {
                            n = 4;
                        }
                        for (int i = 1; i < n; i++) {
                            lastHeight = MACRO_CALL_MEMBER(
                                Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(
                                DAT_ViewportRenderState::instance.translationMatrix[targetY / 8 - stepY * i].addXgetTile
                                    + targetX / 8,
                                1);
                            if (lastHeight > targetHeight) {
                                clearance = 28;
                            }
                        }
                    }
                    this->lineOfSightClearanceSteps = clearance;
                    clearance = clearance / 2;
                    for (steps = 0; steps < 1000; steps++) {
                        curY += stepY;
                        if (error > 0) {
                            curX += stepX;
                            error += diagStep;
                        } else {
                            error += twoDX;
                        }
                        if ((steps & 1) && param_7 == 0) {
                            int const tile
                                = curX / 8 + DAT_ViewportRenderState::instance.translationMatrix[curY / 8].addXgetTile;
                            if (!(DAT_TileMapState::instance.LogicLayer[tile] & 0x400300)) {
                                clear = FALSE;
                                this->lineOfSightClearanceSteps = steps;
                            }
                            if (clearance == 0) {
                                if (lastTile != tile) {
                                    blocked = FALSE;
                                    uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                                    if ((flags & 0x80) != 0
                                        || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                            && (!clear || !(flags & 0x400200)))) {
                                        blocked = TRUE;
                                        lastHeight = MACRO_CALL_MEMBER(
                                            Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 1);
                                        if (abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                                            return 0;
                                        }
                                    }
                                } else if (blocked
                                    && abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                                    return 0;
                                }
                            } else {
                                clearance--;
                            }
                            lastTile = tile;
                        }
                        if (curX == targetX && curY == targetY) {
                            break;
                        }
                    }
                } else {
                    int const twoDY = dY * 2;
                    int const diagStep = twoDY - dX * 2;
                    int error = twoDY - dX;
                    if (height > targetHeight && clearance != 0) {
                        int n = abs(targetX - x) / 8 - 1;
                        if (n > 4) {
                            n = 4;
                        }
                        for (int i = 1; i < n; i++) {
                            lastHeight = MACRO_CALL_MEMBER(
                                Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(targetX / 8 - stepX * i
                                    + DAT_ViewportRenderState::instance.translationMatrix[targetY / 8].addXgetTile,
                                1);
                            if (lastHeight > targetHeight) {
                                clearance = 28;
                            }
                        }
                    }
                    this->lineOfSightClearanceSteps = clearance;
                    clearance = clearance / 2;
                    for (steps = 0; steps < 1000; steps++) {
                        curX += stepX;
                        if (error > 0) {
                            curY += stepY;
                            error += diagStep;
                        } else {
                            error += twoDY;
                        }
                        if ((steps & 1) && param_7 == 0) {
                            int const tile
                                = curX / 8 + DAT_ViewportRenderState::instance.translationMatrix[curY / 8].addXgetTile;
                            if (!(DAT_TileMapState::instance.LogicLayer[tile] & 0x400300)) {
                                clear = FALSE;
                                this->lineOfSightClearanceSteps = steps;
                            }
                            if (clearance == 0) {
                                if (lastTile != tile) {
                                    blocked = FALSE;
                                    uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                                    if ((flags & 0x80) != 0
                                        || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                            && (!clear || !(flags & 0x400200)))) {
                                        blocked = TRUE;
                                        lastHeight = MACRO_CALL_MEMBER(
                                            Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 1);
                                        if (abs(curX - x) * (targetHeight - height) / dX + height < lastHeight) {
                                            return 0;
                                        }
                                    }
                                } else if (blocked
                                    && abs(curX - x) * (targetHeight - height) / dX + height < lastHeight) {
                                    return 0;
                                }
                            } else {
                                clearance--;
                            }
                            lastTile = tile;
                        }
                        if (curX == targetX && curY == targetY) {
                            break;
                        }
                    }
                }
            } else {
                if (clearance >= 28) {
                    clearance = 28;
                }
                this->lineOfSightClearanceSteps = clearance;
                clearance = clearance / 2;
                for (steps = 0; steps < 1000; steps++) {
                    curX += stepX;
                    if ((steps & 1) && param_7 == 0) {
                        int const tile
                            = curX / 8 + DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile;
                        if (!(DAT_TileMapState::instance.LogicLayer[tile] & 0x400300)) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance == 0) {
                            if (lastTile != tile) {
                                blocked = FALSE;
                                uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                                if ((flags & 0x80) != 0
                                    || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                        && (!clear || !(flags & 0x400200)))) {
                                    blocked = TRUE;
                                    lastHeight = MACRO_CALL_MEMBER(
                                        Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 1);
                                    if (abs(curX - x) * (targetHeight - height) / dX + height < lastHeight) {
                                        return 0;
                                    }
                                }
                            } else if (blocked && abs(curX - x) * (targetHeight - height) / dX + height < lastHeight) {
                                return 0;
                            }
                        } else {
                            clearance--;
                        }
                        lastTile = tile;
                    }
                    if (curX == targetX && y == targetY) {
                        break;
                    }
                }
            }
            return steps;
        }

    }
}
}
