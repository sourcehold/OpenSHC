#include "../../../Map.func.hpp"
#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::SomeTribeBehaviorType;
        using Map::Units::UnitLogicState;
        using Map::Units::States::UnitState;

        /*
          The one goto is the original's own shared tail: every arm that finds nothing
          jumps to the `targetedBuildingTile = 0` store that the success path also runs.
          What is left is register allocation - the original keeps x, tile and the found
          flag in ebp, edi and ebx and reloads unitID from the stack, where ours keeps
          unitID in ebx. The declaration order of the locals does not change it (all 24
          orders measured the same).
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00521280
        BOOLEnum TribesState::moveUnitToBehaviorTarget(int unitID, int param_2)
        {
            int const tribeID = DAT_UnitsState::instance.units[unitID].tribeID;
            BOOL found = FALSE;
            uint x = 0;
            uint tile = 0;
            uint y = 0;
            if (DAT_UnitsState::instance.units[unitID].logicalState != Map::Units::ULS_NORMAL
                || DAT_UnitsState::instance.units[unitID].dying != 0
                || DAT_UnitsState::instance.units[unitID].usingTeleport != 0
                || DAT_UnitsState::instance.units[unitID].field_0x413 != 0
                || DAT_GameSynchronyState::instance
                        .currentPlayerFullIDArray[DAT_UnitsState::instance.units[unitID].owner]
                    != -1) {
                return FALSE;
            }
            if (param_2 == 0x3f2) {
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyWalls, DAT_TroopValueState::ptr)(
                        unitID)) {
                    goto done;
                }
                y = DAT_TroopValueState::instance.y;
            } else if (param_2 == 0x3f5) {
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyBuildingsClosestToUnit,
                        DAT_TroopValueState::ptr)(unitID)) {
                    goto done;
                }
                y = DAT_TroopValueState::instance.y;
            } else if (param_2 == 0x3fb) {
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::calculateTile2PeoplValueClosestToUnit,
                        DAT_TroopValueState::ptr)(unitID)) {
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyWalls, DAT_TroopValueState::ptr)(
                            unitID)) {
                        goto done;
                    }
                    if (this->tribes[tribeID].selectionTargetUnitID == unitID) {
                        DAT_TribesState::instance.tribes[tribeID].tribeBehaviorType = Map::Units::STBT_0x3f2;
                    }
                    DAT_UnitsState::instance.units[unitID].unknownDigMoatOrWallAttackFlag1015 = 0x3f2;
                }
                y = DAT_TroopValueState::instance.y;
            } else if (param_2 == 0x3fd) {
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyLord, DAT_TroopValueState::ptr)(
                        unitID)) {
                    goto done;
                }
                y = DAT_TroopValueState::instance.y;
            } else if (param_2 == 0x3f6) {
                if (!MACRO_CALL_MEMBER(
                        Map::Units::TroopValueState_Func::findEnemyTowersOrGates, DAT_TroopValueState::ptr)(unitID)) {
                    goto done;
                }
                y = DAT_TroopValueState::instance.y;
            } else if (param_2 == 0x413) {
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getClosestWideValueBasedOnPlayer,
                        DAT_TroopValueState::ptr)(unitID)) {
                    goto done;
                }
                y = DAT_TroopValueState::instance.y;
            } else if (param_2 == 0x414) {
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getClosestWideValueBasedOnPlayer,
                        DAT_TroopValueState::ptr)(unitID)) {
                    goto done;
                }
                y = DAT_TroopValueState::instance.y;
            } else if (param_2 == 0x3f7) {
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findNearestDiggableMoatPoint,
                        DAT_TroopValueState::ptr)(unitID)) {
                    goto done;
                }
                y = DAT_TroopValueState::instance.y;
            } else {
                goto done;
            }
            x = DAT_TroopValueState::instance.x;
            tile = DAT_TroopValueState::instance.tile;
            found = TRUE;
        done:
            DAT_UnitsState::instance.units[unitID].targetedBuildingTile = 0;
            if (!found) {
                return FALSE;
            }
            short const tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            short const selectionTargetUnitID = DAT_UnitsState::instance.units[unitID].selectionTargetUnitID;
            DAT_UnitsState::instance.units[unitID].attackAtTileY = tileY;
            DAT_UnitsState::instance.units[unitID].targetedBuildingTile = tile;
            short const tileX
                = (short)tile - (short)DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile;
            DAT_UnitsState::instance.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState::instance.units[unitID].attackAtTileX = tileX;
            if (selectionTargetUnitID == unitID) {
                this->tribes[tribeID].targetX = tileX;
                this->tribes[tribeID].targetY = DAT_UnitsState::instance.units[unitID].attackAtTileY;
            }
            if (!MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::stopUnitIfNextToTarget, DAT_UnitsState::ptr)(unitID)) {
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(
                    unitID, x, y, 0);
            }
            return TRUE;
        }

    }
}
}
