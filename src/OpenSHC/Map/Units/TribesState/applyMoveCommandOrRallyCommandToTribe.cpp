#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00524750
        // FUNCTION: STRONGHOLDCRUSADER 0x00524340
        BOOLEnum TribesState::applyMoveCommandOrRallyCommandToTribe(
            int tribeID, int x1, int y1, int isRallying, int storeAsRallyPoint)
        {
            int _unitSelectionIndex = 0;
            BOOLEnum _allAssassins = this->isTribeAllAssassins(tribeID);
            this->tribes[tribeID].attackTargetUnitID = 0;
            if (storeAsRallyPoint) {
                int _targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
                this->tribes[tribeID].rallyMode = isRallying;
                this->tribes[tribeID].rallyPointArray[0][0] = DAT_UnitsState.units[_targetUnitID].x;
                this->tribes[tribeID].rallyPointArray[0][1] = DAT_UnitsState.units[_targetUnitID].y;
                this->tribes[tribeID].rallyPointArray[1][0] = x1;
                this->tribes[tribeID].rallyPointArray[1][1] = y1;
                this->tribes[tribeID].currentRallyPointIndex = 1;
                this->tribes[tribeID].rallyPointCount = 2;
            }
            while (_unitSelectionIndex < this->tribes[tribeID].size) {
                int const _unitID = this->getUnitIDForIndexInTribe(tribeID, _unitSelectionIndex);
                _unitSelectionIndex++;
                if (DAT_UnitsState.units[_unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[_unitID].dying && DAT_UnitsState.units[_unitID].usingTeleport == 0
                    && DAT_UnitsState.units[_unitID].isRopeClimbing == 0
                    && DAT_UnitsState.units[_unitID].state.generic != Map::Units::States::US_MELEE_ATTACK
                    && DAT_UnitsState.units[_unitID].isMovable != 0
                    && DAT_UnitsState.units[_unitID].moveRelatedFlag != 1) {
                    DAT_UnitsState.units[_unitID].plannedDestinationX = x1;
                    DAT_UnitsState.units[_unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
                    DAT_UnitsState.units[_unitID].targetingType = Map::Units::UIT_NO_TARGET;
                    DAT_UnitsState.units[_unitID].savedDestinationX = 0;
                    DAT_UnitsState.units[_unitID].savedDestinationY = 0;
                    DAT_UnitsState.units[_unitID].plannedDestinationY = y1;
                    DAT_UnitsState.units[_unitID].moveDelay = 0;
                    DAT_UnitsState.units[_unitID].moveInstructionSpeedDelayTracker = 0;
                    if (_allAssassins) {
                        DAT_PathFindingState.isAssassinMove = 1;
                    }
                    DAT_UnitsState.setDestinationForUnit(_unitID, (short)x1, (short)y1, 0);
                }
            }
            return TRUE;
        }

    }
}
}
