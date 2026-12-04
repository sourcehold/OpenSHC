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
          Each arm stores y, x, tile and the found flag itself. The compiler merges the
          x, tile and found stores into one shared tail, which is what the original
          shows. Those four stores per arm are also what puts x, tile and found in
          registers ahead of unitID. When the arms jumped to one shared assignment
          instead, unitID took ebx and the function measured 37.1%. tribeID is read after
          the four locals are declared so that its stack store follows y's.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00521280
        BOOLEnum TribesState::moveUnitToBehaviorTarget(int unitID, int param_2)
        {
            uint y = 0;
            uint x = 0;
            uint tile = 0;
            BOOL found = FALSE;
            int const tribeID = DAT_UnitsState::instance.units[unitID].tribeID;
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
                if (MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyWalls, DAT_TroopValueState::ptr)(
                        unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            } else if (param_2 == 0x3f5) {
                if (MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyBuildingsClosestToUnit,
                        DAT_TroopValueState::ptr)(unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            } else if (param_2 == 0x3fb) {
                if (MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::calculateTile2PeoplValueClosestToUnit,
                        DAT_TroopValueState::ptr)(unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                } else if (MACRO_CALL_MEMBER(
                               Map::Units::TroopValueState_Func::findEnemyWalls, DAT_TroopValueState::ptr)(unitID)) {
                    if (this->tribes[tribeID].selectionTargetUnitID == unitID) {
                        DAT_TribesState::instance.tribes[tribeID].tribeBehaviorType = Map::Units::STBT_0x3f2;
                    }
                    DAT_UnitsState::instance.units[unitID].unknownDigMoatOrWallAttackFlag1015 = 0x3f2;
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            } else if (param_2 == 0x3fd) {
                if (MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findEnemyLord, DAT_TroopValueState::ptr)(
                        unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            } else if (param_2 == 0x3f6) {
                if (MACRO_CALL_MEMBER(
                        Map::Units::TroopValueState_Func::findEnemyTowersOrGates, DAT_TroopValueState::ptr)(unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            } else if (param_2 == 0x413) {
                if (MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getClosestWideValueBasedOnPlayer,
                        DAT_TroopValueState::ptr)(unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            } else if (param_2 == 0x414) {
                if (MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getClosestWideValueBasedOnPlayer,
                        DAT_TroopValueState::ptr)(unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            } else if (param_2 == 0x3f7) {
                if (MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::findNearestDiggableMoatPoint,
                        DAT_TroopValueState::ptr)(unitID)) {
                    x = DAT_TroopValueState::instance.x;
                    y = DAT_TroopValueState::instance.y;
                    tile = DAT_TroopValueState::instance.tile;
                    found = TRUE;
                }
            }
            DAT_UnitsState::instance.units[unitID].targetedBuildingTile = 0;
            if (!found) {
                return FALSE;
            }
            short const tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            DAT_UnitsState::instance.units[unitID].attackAtTileY = tileY;
            DAT_UnitsState::instance.units[unitID].targetedBuildingTile = tile;
            DAT_UnitsState::instance.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState::instance.units[unitID].attackAtTileX
                = (short)tile - (short)DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile;
            if (DAT_UnitsState::instance.units[unitID].selectionTargetUnitID == unitID) {
                this->tribes[tribeID].targetX = DAT_UnitsState::instance.units[unitID].attackAtTileX;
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
