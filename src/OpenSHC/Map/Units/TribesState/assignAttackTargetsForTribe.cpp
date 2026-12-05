#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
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

        /*
          Every target arm loads tile, y and x itself. The compiler merges the identical
          arm tails into one copy, which is the shape the original shows. The repeated
          loads are what give x, y and tile their registers (ebx, ebp, esi) ahead of
          unitID, which the original keeps on the stack. With one shared `found` flag
          and the loads written once, unitID took ebx and the function measured 44.6%.
          Two differences remain. The merged copy lands after the last arm (0x3f7),
          where the original keeps the one after the 0x3f2 call. x and y have
          swapped registers. No declaration order of x, y and tile changes that.
          Loading tile, x, y instead fixes the swap (71.3%) but costs normalized
          match (66.2% -> 63.9%), so the order stays. Putting the shared code
          inside the 0x3f2 arm, with the other arms jumping to it, still leaves
          the last copy.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x005244D0
        BOOLEnum TribesState::assignAttackTargetsForTribe(int tribeID, SomeTribeBehaviorType targetType)
        {
            int index = 0;
            BOOLEnum const allAssassins
                = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeID);
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[this->tribes[tribeID].owner] != -1) {
                return FALSE;
            }
            if (this->tribes[tribeID].size <= 0) {
                return TRUE;
            }
            do {
                uint x;
                uint y;
                uint tile;
                int const unitID
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, index);
                index = index + 1;
                if (DAT_UnitsState::instance.units[unitID].logicalState != Map::Units::ULS_NORMAL
                    || DAT_UnitsState::instance.units[unitID].dying != 0
                    || DAT_UnitsState::instance.units[unitID].usingTeleport != 0
                    || DAT_UnitsState::instance.units[unitID].field_0x413 != 0
                    || DAT_UnitsState::instance.units[unitID].moveableUnk == 0) {
                    continue;
                }
                if (targetType != Map::Units::STBT_0x3fd) {
                    UnitStateShort const state = DAT_UnitsState::instance.units[unitID].state.generic;
                    if (state == Map::Units::States::US_MELEE_ATTACK_WALL
                        || state == Map::Units::States::US_MOVE_TO_DESTINATION || state == (UnitState)0x67) {
                        continue;
                    }
                    UnitTypeShort const unitType = DAT_UnitsState::instance.units[unitID].unitType;
                    if (unitType == Map::Units::UT_E_SPEAR) {
                        if (state == Map::Units::States::US_AIM_WEAPONUnk) {
                            continue;
                        }
                    } else if (unitType == Map::Units::UT_E_ENGINEER) {
                        if (state == Map::Units::States::US_RELOAD_WEAPONUnk) {
                            continue;
                        }
                    } else if (unitType == Map::Units::UT_E_LADDER) {
                        if (state == (UnitState)3) {
                            continue;
                        }
                    } else if (unitType == Map::Units::UT_TUNNELER) {
                        if (state == (UnitState)2 || state == (UnitState)3
                            || state == Map::Units::States::US_RELOAD_WEAPONUnk
                            || state == Map::Units::States::US_STAND_UPUnk
                            || state == (Map::Units::States::US_STAND_UPUnk | Map::Units::States::US_IDLEUnk)) {
                            continue;
                        }
                    }
                }
                if (targetType == Map::Units::STBT_0x3f2) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyWalls, DAT_TroopValueState::ptr)(
                            unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x3f4) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findNearestAvailableScalePoint,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    DAT_UnitsState::instance.units[unitID].state.generic = (UnitState)0x67;
                } else if (targetType == Map::Units::STBT_0x3f3) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findNearestAvailableScalePoint,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x3f5) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyBuildingsClosestToUnit,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x3fb) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::calculateTile2PeoplValueClosestToUnit,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x3fd) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyLord, DAT_TroopValueState::ptr)(
                            unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x3f6) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyTowersOrGates,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x413) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getClosestWideValueBasedOnPlayer,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x414) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getClosestWideValueBasedOnPlayer,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    y = DAT_TroopValueState::instance.y;
                    x = DAT_TroopValueState::instance.x;
                } else if (targetType == Map::Units::STBT_0x3f7) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::calculateTile2MoatValueClosestToUnit,
                            DAT_TroopValueState::ptr)(unitID)) {
                        continue;
                    }
                    tile = DAT_TroopValueState::instance.tile;
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                } else {
                    continue;
                }
                if (targetType != Map::Units::STBT_0x3f4) {
                    DAT_UnitsState::instance.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
                    if (targetType == Map::Units::STBT_0x414) {
                        uint const freeTile = MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::findFreeTileNearby, DAT_UnitsState::ptr)(unitID, tile);
                        if (freeTile == 0) {
                            continue;
                        }
                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(
                            unitID,
                            freeTile
                                - DAT_ViewportRenderState::instance
                                    .translationMatrix[DAT_ViewportRenderState::instance
                                            .tileTranslationMatrix_YComponent[freeTile]]
                                    .addXgetTile,
                            DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[freeTile], 0);
                        short const tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
                        DAT_UnitsState::instance.units[unitID].attackAtTileY = tileY;
                        DAT_UnitsState::instance.units[unitID].targetID_OR_targetBuildingID = (short)tile;
                        DAT_UnitsState::instance.units[unitID].targetingType = Map::Units::UIT_ATTACK_WALL;
                        DAT_UnitsState::instance.units[unitID].state.generic
                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                        DAT_UnitsState::instance.units[unitID].attackAtTileX = (short)tile
                            - (short)DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile;
                        continue;
                    }
                }
                short const tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
                DAT_UnitsState::instance.units[unitID].attackAtTileY = tileY;
                DAT_UnitsState::instance.units[unitID].targetedBuildingTile = tile;
                DAT_UnitsState::instance.units[unitID].attackAtTileX
                    = (short)tile - (short)DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile;
                DAT_UnitsState::instance.units[unitID].unknownDigMoatOrWallAttackFlag1015 = (undefined2)targetType;
                if (!MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::stopUnitIfNextToTarget, DAT_UnitsState::ptr)(
                        unitID)) {
                    if (allAssassins != FALSE) {
                        DAT_PathFindingState::instance.allAssassinsUnk = 1;
                    }
                    if (!MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(
                            unitID, x, y, 0)) {
                        DAT_UnitsState::instance.units[unitID].logicalState = Map::Units::ULS_REMOVE;
                    }
                }
                if (DAT_UnitsState::instance.units[unitID].selectionTargetUnitID == unitID) {
                    this->tribes[tribeID].targetX = (short)x;
                    this->tribes[tribeID].targetY = (short)y;
                }
            } while (index < this->tribes[tribeID].size);
            return TRUE;
        }

    }
}
}
