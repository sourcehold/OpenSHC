#include "../TribesState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::SomeTribeBehaviorType;
        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005248E0
        // FUNCTION: STRONGHOLDCRUSADER 0x005244D0
        BOOLEnum TribesState::assignAttackTargetsForTribe(int tribeID, SomeTribeBehaviorType targetType)
        {
            int index = 0;
            BOOLEnum const allAssassins = this->isTribeAllAssassins(tribeID);
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[this->tribes[tribeID].owner] != -1) {
                return FALSE;
            }
            if (this->tribes[tribeID].size <= 0) {
                return TRUE;
            }
            do {
                uint x;
                uint y;
                uint tile;
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, index);
                index++;
                if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[unitID].dying != 0 || DAT_UnitsState.units[unitID].usingTeleport != 0
                    || DAT_UnitsState.units[unitID].isRopeClimbing != 0
                    || DAT_UnitsState.units[unitID].isMovable == 0) {
                    continue;
                }
                if (targetType != Map::Units::STBT_0x3fd) {
                    UnitStateShort const state = DAT_UnitsState.units[unitID].state.generic;
                    if (state == Map::Units::States::US_MELEE_ATTACK_WALL
                        || state == Map::Units::States::US_MOVE_TO_DESTINATION
                        || state == Map::Units::States::US_MOVE_TO_SCALE_POINT) {
                        continue;
                    }
                    // `state` serves every unit type below; each test names that unit's own constant
                    UnitTypeShort const unitType = DAT_UnitsState.units[unitID].unitType;
                    // fixme: no unit is ever in the spearman's 5 or the engineer's 4: their Update functions turn
                    // fixme: both into the shared US_FILL_MOAT (125), and dig with US_DIG_MOAT (124). These tests
                    // fixme: never skip anyone, so a spearman or engineer working on the moat gets a new target here.
                    if (unitType == Map::Units::UT_E_SPEAR) {
                        if (state == Map::Units::States::USSP_FILLING_MOAT_LEGACY) {
                            continue;
                        }
                    } else if (unitType == Map::Units::UT_E_ENGINEER) {
                        if (state == Map::Units::States::USEN_FILLING_MOAT_LEGACY) {
                            continue;
                        }
                    } else if (unitType == Map::Units::UT_E_LADDER) {
                        if (state == Map::Units::States::USLD_HOLDING_LADDER) {
                            continue;
                        }
                    } else if (unitType == Map::Units::UT_TUNNELER) {
                        if (state == Map::Units::States::UST_WORKING_UNUSED
                            || state == Map::Units::States::UST_TUNNELING
                            || state == Map::Units::States::UST_COLLAPSING_TUNNEL
                            || state == Map::Units::States::UST_DIGGING_TUNNEL_ENTRANCE
                            || state == Map::Units::States::UST_ENTERING_TUNNEL) {
                            continue;
                        }
                    }
                }
                if (targetType == Map::Units::STBT_0x3f2) {
                    if (!DAT_TroopValueState.findEnemyWalls(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x3f4) {
                    if (!DAT_TroopValueState.findNearestAvailableScalePoint(unitID)) {
                        continue;
                    }
                } else if (targetType == Map::Units::STBT_0x3f3) {
                    if (!DAT_TroopValueState.findNearestAvailableScalePoint(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x3f5) {
                    if (!DAT_TroopValueState.findEnemyBuildingsClosestToUnit(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x3fb) {
                    if (!DAT_TroopValueState.calculateTile2PeoplValueClosestToUnit(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x3fd) {
                    if (!DAT_TroopValueState.findEnemyLord(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x3f6) {
                    if (!DAT_TroopValueState.findEnemyTowersOrGates(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x413) {
                    if (!DAT_TroopValueState.getClosestWideValueBasedOnPlayer(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x414) {
                    if (!DAT_TroopValueState.getClosestWideValueBasedOnPlayer(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    y = DAT_TroopValueState.y;
                    x = DAT_TroopValueState.x;
                } else if (targetType == Map::Units::STBT_0x3f7) {
                    if (!DAT_TroopValueState.calculateTile2MoatValueClosestToUnit(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState.tile;
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                } else {
                    continue;
                }
                if (targetType == Map::Units::STBT_0x3f4) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_SCALE_POINT;
                } else {
                    DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
                    if (targetType == Map::Units::STBT_0x414) {
                        uint const freeTile = DAT_UnitsState.findFreeTileNearby(unitID, tile);
                        if (freeTile == 0) {
                            continue;
                        }
                        DAT_UnitsState.setDestinationForUnit(unitID,
                            freeTile
                                - DAT_ViewportRenderState
                                    .translationMatrix[DAT_ViewportRenderState
                                            .tileTranslationMatrix_YComponent[freeTile]]
                                    .addXgetTile,
                            DAT_ViewportRenderState.tileTranslationMatrix_YComponent[freeTile], 0);
                        short const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                        DAT_UnitsState.units[unitID].attackAtTileY = tileY;
                        DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID = (short)tile;
                        DAT_UnitsState.units[unitID].targetingType = Map::Units::UIT_ATTACK_WALL;
                        DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
                        DAT_UnitsState.units[unitID].attackAtTileX
                            = (short)tile - (short)DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
                        continue;
                    }
                }
                short const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                DAT_UnitsState.units[unitID].attackAtTileY = tileY;
                DAT_UnitsState.units[unitID].targetedBuildingTile = tile;
                DAT_UnitsState.units[unitID].attackAtTileX
                    = (short)tile - (short)DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
                DAT_UnitsState.units[unitID].behaviorTargetType = (undefined2)targetType;
                if (!DAT_UnitsState.stopUnitIfNextToTarget(unitID)) {
                    if (allAssassins != FALSE) {
                        DAT_PathFindingState.isAssassinMove = 1;
                    }
                    if (!DAT_UnitsState.setDestinationForUnit(unitID, x, y, 0)) {
                        DAT_UnitsState.units[unitID].logicalState = Map::Units::ULS_REMOVE;
                    }
                }
                if (DAT_UnitsState.units[unitID].selectionTargetUnitID == unitID) {
                    this->tribes[tribeID].targetX = (short)x;
                    this->tribes[tribeID].targetY = (short)y;
                }
            } while (index < this->tribes[tribeID].size);
            return TRUE;
        }

    }
}
}
