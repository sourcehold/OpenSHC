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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402E30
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
            int error = 0;
            if (height > targetHeight + 54) {
                clearance = 100;
            }
            int curX = x;
            int curY = y;
            int const startTile = DAT_ViewportRenderState.translationMatrix[y / 8].addXgetTile + x / 8;
            if (DAT_TileMapState.LogicLayer[startTile] & LogicHelpers::L_KEEP_NON_MANOR_HOUSE) {
                height += 10;
            }
            if (DAT_TileMapState.BuildingLayer[startTile] != 0) {
                building = DAT_TileMapState.BuildingLayer[startTile];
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
            int diagStep;
            int mode;
            // the arms only pick the walk; each walk does its own clearance setup
            if (dX == 0) {
                if (dY != 0) {
                    mode = 0;
                } else {
                    mode = 4;
                }
            } else if (dY != 0) {
                if (dY > dX) {
                    // shifts keep the doubled distances inside their arm; with * 2 the compiler shares them
                    twoD = dX << 1;
                    diagStep = twoD - (dY << 1);
                    error = twoD - dY;
                    mode = 1;
                } else {
                    twoD = dY << 1;
                    diagStep = twoD - (dX << 1);
                    error = twoD - dX;
                    mode = 2;
                }
            } else {
                mode = 3;
            }

            if (mode == 3) {
                if (clearance >= 28) {
                    clearance = 28;
                }
                this->lineOfSightClearanceSteps = clearance;
                clearance /= 2;
                for (steps = 0; steps < 1000; steps++) {
                    curX += stepX;
                    if ((steps & 1) && param_7 == 0) {
                        int const tile = curX / 8 + DAT_ViewportRenderState.translationMatrix[y / 8].addXgetTile;
                        if (!(DAT_TileMapState.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_MERLON))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState.BuildingLayer[tile]
                                    && (!clear
                                        || !(flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_MERLON))))) {
                                blocked = TRUE;
                                lastHeight = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 1);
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
                if (clearance >= 28) {
                    clearance = 28;
                }
                this->lineOfSightClearanceSteps = clearance;
                clearance /= 2;
                for (steps = 0; steps < 1000; steps++) {
                    curY += stepY;
                    if ((steps & 1) && param_7 == 0) {
                        int const tile = DAT_ViewportRenderState.translationMatrix[curY / 8].addXgetTile + x / 8;
                        if (!(DAT_TileMapState.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_MERLON))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState.BuildingLayer[tile]
                                    && (!clear
                                        || !(flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_MERLON))))) {
                                blocked = TRUE;
                                lastHeight = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 1);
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
                if (height > targetHeight && clearance != 0) {
                    int const distance = abs(targetX - x) / 8;
                    int n;
                    if (distance - 1 > 4) {
                        n = 4;
                    } else {
                        n = distance - 1;
                    }
                    for (int i = 1; i < n; ++i) {
                        int const tile = targetX / 8 - stepX * i
                            + DAT_ViewportRenderState.translationMatrix[targetY / 8].addXgetTile;
                        lastHeight = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 1);
                        if (lastHeight > targetHeight) {
                            clearance = 28;
                        }
                    }
                }
                this->lineOfSightClearanceSteps = clearance;
                clearance /= 2;
                for (steps = 0; steps < 1000; steps++) {
                    if (error > 0) {
                        curX += stepX;
                        curY += stepY;
                        error += diagStep;
                    } else {
                        curX += stepX;
                        error += twoD;
                    }
                    if ((steps & 1) && param_7 == 0) {
                        int const tile = curX / 8 + DAT_ViewportRenderState.translationMatrix[curY / 8].addXgetTile;
                        if (!(DAT_TileMapState.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_MERLON))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState.BuildingLayer[tile]
                                    && (!clear
                                        || !(flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_MERLON))))) {
                                blocked = TRUE;
                                lastHeight = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 1);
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
                if (height > targetHeight && clearance != 0) {
                    int const distance = abs(targetY - y) / 8;
                    int n;
                    if (distance - 1 > 4) {
                        n = 4;
                    } else {
                        n = distance - 1;
                    }
                    for (int i = 1; i < n; ++i) {
                        int const tile = DAT_ViewportRenderState.translationMatrix[targetY / 8 - stepY * i].addXgetTile
                            + targetX / 8;
                        lastHeight = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 1);
                        if (lastHeight > targetHeight) {
                            clearance = 28;
                        }
                    }
                }
                this->lineOfSightClearanceSteps = clearance;
                clearance /= 2;
                for (steps = 0; steps < 1000; steps++) {
                    if (error > 0) {
                        curY += stepY;
                        curX += stepX;
                        error += diagStep;
                    } else {
                        curY += stepY;
                        error += twoD;
                    }
                    if ((steps & 1) && param_7 == 0) {
                        int const tile = curX / 8 + DAT_ViewportRenderState.translationMatrix[curY / 8].addXgetTile;
                        if (!(DAT_TileMapState.LogicLayer[tile]
                                & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                                    | LogicHelpers::L_CRENEL_MERLON))) {
                            clear = FALSE;
                            this->lineOfSightClearanceSteps = steps;
                        }
                        if (clearance != 0) {
                            clearance--;
                        } else if (lastTile != tile) {
                            blocked = FALSE;
                            uint const flags = DAT_TileMapState.LogicLayer[tile];
                            if ((flags & LogicHelpers::L_ROCKY) != 0
                                || (building != DAT_TileMapState.BuildingLayer[tile]
                                    && (!clear
                                        || !(flags & (LogicHelpers::L_CRENEL | LogicHelpers::L_CRENEL_MERLON))))) {
                                blocked = TRUE;
                                lastHeight = DAT_TileMapState.getTileHeightIncludingObstacles(tile, 1);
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
