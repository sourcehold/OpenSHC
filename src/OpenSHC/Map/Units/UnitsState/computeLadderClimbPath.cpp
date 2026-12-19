#include "../UnitsState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00533A10
        BOOLEnum UnitsState::computeLadderClimbPath(
            int unitID, uint walkLayerArg1Unk, int walkLayerArg2Unk, int walkLayerArg3Unk)
        {
            this->units[unitID].climbDataID = 0;
            DAT_PathFindingState.climbIsIllegal = 0;
            DAT_PathFindingState.isAssassinMove = 0;
            this->units[unitID].blockedWaitCountdown = 0;
            DAT_LowLevelMemory.copyData(sizeof(this->units[unitID]), &this->units[unitID], this->units);
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_UnitsState.units[unitID].pathPlanStart), 0, DAT_UnitsState.units[unitID].pathPlanStart);
            DAT_PathFindingState.bindPathPlanToAlgorithmStateAndReset(DAT_UnitsState.units[unitID].pathPlanStart);
            DAT_PathFindingState.unitX = this->units[unitID].x;
            DAT_PathFindingState.unitY = this->units[unitID].y;
            int _pathPlanSize = DAT_PathFindingState.commitUnitPathPlanUsingWalkLayer(
                walkLayerArg1Unk, walkLayerArg2Unk, walkLayerArg3Unk);
            if (_pathPlanSize > 0) {
                this->units[unitID].ladderExitYPosition = this->units[unitID].y;
                this->units[unitID].totalSizeOfPathPlan = _pathPlanSize;
                this->units[unitID].currentIndexInPathPlan = 0;
                this->units[unitID].ladderExitXPosition = this->units[unitID].x;
                this->units[unitID].tunnelerFinishedDigging = 2;
                this->units[unitID].previousTilePosition = this->units[unitID].x
                    + DAT_ViewportRenderState.translationMatrix[this->units[unitID].y].addXgetTile;
                this->units[unitID].cannotClimb = 0;
                return TRUE;
            }
            return FALSE;
        }

    }
}
}
