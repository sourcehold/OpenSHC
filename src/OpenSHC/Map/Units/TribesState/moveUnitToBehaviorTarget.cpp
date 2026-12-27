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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521600
        // FUNCTION: STRONGHOLDCRUSADER 0x00521280
        BOOLEnum TribesState::moveUnitToBehaviorTarget(int unitID, int behaviorType)
        {
            uint y = 0;
            uint x = 0;
            uint tile = 0;
            BOOLEnum found = FALSE;
            int const tribeID = DAT_UnitsState.units[unitID].tribeID;
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL
                || DAT_UnitsState.units[unitID].dying || DAT_UnitsState.units[unitID].usingTeleport != 0
                || DAT_UnitsState.units[unitID].isRopeClimbing != 0
                || DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[unitID].owner] != -1) {
                return FALSE;
            }
            if (behaviorType == Map::Units::STBT_0x3f2) {
                if (DAT_TroopValueState.findEnemyWalls(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            } else if (behaviorType == Map::Units::STBT_0x3f5) {
                if (DAT_TroopValueState.findEnemyBuildingsClosestToUnit(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            } else if (behaviorType == Map::Units::STBT_0x3fb) {
                if (DAT_TroopValueState.calculateTile2PeoplValueClosestToUnit(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                } else if (DAT_TroopValueState.findEnemyWalls(unitID)) {
                    if (this->tribes[tribeID].selectionTargetUnitID == unitID) {
                        DAT_TribesState.tribes[tribeID].tribeBehaviorType = Map::Units::STBT_0x3f2;
                    }
                    DAT_UnitsState.units[unitID].behaviorTargetType = Map::Units::STBT_0x3f2;
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            } else if (behaviorType == Map::Units::STBT_0x3fd) {
                if (DAT_TroopValueState.findEnemyLord(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            } else if (behaviorType == Map::Units::STBT_0x3f6) {
                if (DAT_TroopValueState.findEnemyTowersOrGates(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            } else if (behaviorType == Map::Units::STBT_0x413) {
                if (DAT_TroopValueState.getClosestWideValueBasedOnPlayer(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            } else if (behaviorType == Map::Units::STBT_0x414) {
                if (DAT_TroopValueState.getClosestWideValueBasedOnPlayer(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            } else if (behaviorType == Map::Units::STBT_0x3f7) {
                if (DAT_TroopValueState.findNearestDiggableMoatPoint(unitID)) {
                    x = DAT_TroopValueState.x;
                    y = DAT_TroopValueState.y;
                    tile = DAT_TroopValueState.tile;
                    found = TRUE;
                }
            }
            DAT_UnitsState.units[unitID].targetedBuildingTile = 0;
            if (!found) {
                return FALSE;
            }
            short const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            DAT_UnitsState.units[unitID].attackAtTileY = tileY;
            DAT_UnitsState.units[unitID].targetedBuildingTile = tile;
            DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState.units[unitID].attackAtTileX
                = tile - DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
            if (DAT_UnitsState.units[unitID].selectionTargetUnitID == unitID) {
                this->tribes[tribeID].targetX = DAT_UnitsState.units[unitID].attackAtTileX;
                this->tribes[tribeID].targetY = DAT_UnitsState.units[unitID].attackAtTileY;
            }
            if (!DAT_UnitsState.stopUnitIfNextToTarget(unitID)) {
                DAT_UnitsState.setDestinationForUnit(unitID, x, y, 0);
            }
            return TRUE;
        }

    }
}
}
