#include "../EntityState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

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
            int curX = x;
            int curY = y;
            int const startTile = DAT_ViewportRenderState::instance.translationMatrix[y / 8].addXgetTile + x / 8;
            if (DAT_TileMapState::instance.LogicLayer[startTile] & LogicHelpers::L_KEEP_NON_MANOR_HOUSE) {
                height += 10;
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
            int twoD;
            int error;
            int diagStep;
            int mode;
            if (dX == 0) {
                if (dY != 0) {
                    if (clearance >= 28) {
                        clearance = 28;
                    }
                    this->lineOfSightClearanceSteps = clearance;
                    clearance /= 2;
                    mode = 0;
                } else {
                    mode = 4;
                }
            } else if (dY != 0) {
                if (dY > dX) {
                    twoD = dX * 2;
                    error = twoD - dY;
                    diagStep = twoD - dY * 2;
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
                    clearance /= 2;
                    mode = 1;
                } else {
                    twoD = dY * 2;
                    diagStep = twoD - dX * 2;
                    error = twoD - dX;
                    if (height > targetHeight && clearance != 0) {
                        int n = abs(targetX - x) / 8 - 1;
                        if (n > 4) {
                            n = 4;
                        }
                        for (int i = 1; i < n; i++) {
                            int const tile = targetX / 8 - stepX * i
                                + DAT_ViewportRenderState::instance.translationMatrix[targetY / 8].addXgetTile;
                            lastHeight = MACRO_CALL_MEMBER(
                                Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 1);
                            if (lastHeight > targetHeight) {
                                clearance = 28;
                            }
                        }
                    }
                    this->lineOfSightClearanceSteps = clearance;
                    clearance /= 2;
                    mode = 2;
                }
            } else {
                if (clearance >= 28) {
                    clearance = 28;
                }
                this->lineOfSightClearanceSteps = clearance;
                clearance /= 2;
                mode = 3;
            }

            if (mode == 3) {
                for (steps = 0; steps < 1000; steps++) {
                    curX += stepX;
                    if ((steps & 1) && param_7 == 0) {
                        int const tile
                            = curX / 8 + DAT_ViewportRenderState::instance.translationMatrix[y / 8].addXgetTile;
                        if (!(DAT_TileMapState::instance.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_VARIATIONUnk))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                    && (!clear
                                        || !(
                                            flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_VARIATIONUnk))))) {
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
                        lastTile = tile;
                    }
                    if (curX == targetX && y == targetY) {
                        break;
                    }
                }
            } else if (mode == 0) {
                for (steps = 0; steps < 1000; steps++) {
                    curY += stepY;
                    if ((steps & 1) && param_7 == 0) {
                        int const tile
                            = DAT_ViewportRenderState::instance.translationMatrix[curY / 8].addXgetTile + x / 8;
                        if (!(DAT_TileMapState::instance.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_VARIATIONUnk))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                    && (!clear
                                        || !(
                                            flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_VARIATIONUnk))))) {
                                blocked = TRUE;
                                lastHeight = MACRO_CALL_MEMBER(
                                    Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 1);
                                if (abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                                    return 0;
                                }
                            }
                        } else if (blocked && abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                            return 0;
                        }
                        lastTile = tile;
                    }
                    if (x == targetX && curY == targetY) {
                        break;
                    }
                }
            } else if (mode == 2) {
                for (steps = 0; steps < 1000; steps++) {
                    curX += stepX;
                    if (error > 0) {
                        curY += stepY;
                        error += diagStep;
                    } else {
                        error += twoD;
                    }
                    if ((steps & 1) && param_7 == 0) {
                        int const tile
                            = curX / 8 + DAT_ViewportRenderState::instance.translationMatrix[curY / 8].addXgetTile;
                        if (!(DAT_TileMapState::instance.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_VARIATIONUnk))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                    && (!clear
                                        || !(
                                            flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_VARIATIONUnk))))) {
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
                        lastTile = tile;
                    }
                    if (curX == targetX && curY == targetY) {
                        break;
                    }
                }
            } else if (mode == 1) {
                for (steps = 0; steps < 1000; steps++) {
                    curY += stepY;
                    if (error > 0) {
                        curX += stepX;
                        error += diagStep;
                    } else {
                        error += twoD;
                    }
                    if ((steps & 1) && param_7 == 0) {
                        int const tile
                            = curX / 8 + DAT_ViewportRenderState::instance.translationMatrix[curY / 8].addXgetTile;
                        if (!(DAT_TileMapState::instance.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_VARIATIONUnk))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState::instance.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState::instance.BuildingLayer[tile]
                                    && (!clear
                                        || !(
                                            flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_VARIATIONUnk))))) {
                                blocked = TRUE;
                                lastHeight = MACRO_CALL_MEMBER(
                                    Map::TileMapState_Func::returnSomeHeight, DAT_TileMapState::ptr)(tile, 1);
                                if (abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                                    return 0;
                                }
                            }
                        } else if (blocked && abs(curY - y) * (targetHeight - height) / dY + height < lastHeight) {
                            return 0;
                        }
                        lastTile = tile;
                    }
                    if (curX == targetX && curY == targetY) {
                        break;
                    }
                }
            }
            return steps;
        }

    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
