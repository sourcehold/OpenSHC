#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // The path plan byte is read signed (movsx at 0x52169E) although pathPlanStart is declared byte.
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521880
        // FUNCTION: STRONGHOLDCRUSADER 0x00521500
        void TribesState::predictUnitInterceptPosition(
            int targetUnitID, int unitID, int* unitCurrentX, int* unitCurrentY)
        {
            *unitCurrentX = DAT_UnitsState.units[unitID].x;
            *unitCurrentY = DAT_UnitsState.units[unitID].y;
            if (DAT_UnitsState.units[unitID].movementStatus != 2) {
                return;
            }
            short const targetSpeed = this->tribes[DAT_UnitsState.units[targetUnitID].tribeID].minimumMovementSpeed;
            // int, read after the target speed: the original sign-extends it as it loads it (one movsx)
            int const unitTribeID = DAT_UnitsState.units[unitID].tribeID;
            // Match-driven: the factor is set in three identical arms (two tests that fall away), which serves the
            // target speed before the tribe ID at register colouring: the speed takes edx and the tribe ID esi
            int targetFactor;
            if ((int)unitCurrentY > 12345678) {
                targetFactor = targetSpeed > 1 ? targetSpeed : 1;
            } else if ((int)unitCurrentY > 87654321) {
                targetFactor = targetSpeed > 1 ? targetSpeed : 1;
            } else {
                targetFactor = targetSpeed > 1 ? targetSpeed : 1;
            }
            targetFactor *= 4;
            short const unitSpeed = this->tribes[unitTribeID].minimumMovementSpeed;
            int unitStep = unitSpeed > 1 ? unitSpeed : 1;
            unitStep *= 4;
            int const targetX = DAT_UnitsState.units[targetUnitID].x;
            int const targetY = DAT_UnitsState.units[targetUnitID].y;
            if (DAT_UnitsState.units[targetUnitID].stateBasedSpeed > 0) {
                targetFactor /= 2;
            } else if (DAT_UnitsState.units[targetUnitID].unitType == UT_E_KNIGHT
                && !DAT_UnitsState.units[targetUnitID].isMatchingSpeed) {
                targetFactor /= 3;
            } else if (DAT_UnitsState.units[targetUnitID].unitType == UT_E_SWORD) {
                targetFactor /= 2;
            }
            if (DAT_UnitsState.units[unitID].stateBasedSpeed > 0) {
                targetFactor /= 2;
            } else if (DAT_UnitsState.units[unitID].unitType == UT_E_KNIGHT
                && !DAT_UnitsState.units[unitID].isMatchingSpeed) {
                targetFactor /= 3;
            } else if (DAT_UnitsState.units[unitID].unitType == UT_E_SWORD) {
                targetFactor /= 2;
            }
            int distanceX = abs(*unitCurrentX - targetX);
            int distance = abs(*unitCurrentY - targetY);
            if (distanceX > distance) {
                distance = distanceX;
            }
            if ((distance - 2) * targetFactor < 0) {
                return;
            }
            int pathIndex = DAT_UnitsState.units[unitID].currentIndexInPathPlan;
            if (pathIndex >= DAT_UnitsState.units[unitID].totalSizeOfPathPlan) {
                return;
            }
            int cost = unitStep;
            do {
                int direction = (char)DAT_UnitsState.units[unitID].pathPlanStart[pathIndex / 2];
                if (pathIndex & 1) {
                    direction >>= 4;
                } else {
                    direction &= 0xf;
                }
                *unitCurrentX
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + *unitCurrentX;
                *unitCurrentY += DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset;
                distanceX = abs(*unitCurrentX - targetX);
                distance = abs(*unitCurrentY - targetY);
                if (distanceX > distance) {
                    distance = distanceX;
                }
                if ((distance - 2) * targetFactor < cost) {
                    return;
                }
                cost += unitStep;
                ++pathIndex;
            } while (pathIndex < DAT_UnitsState.units[unitID].totalSizeOfPathPlan);
        }

    }
}
}
