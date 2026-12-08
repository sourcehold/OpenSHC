#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A9B20
        dword PathFindingState::doPathfinding(int param_1, int param_2)
        {
            int const unitTile
                = DAT_ViewportRenderState::instance.translationMatrix[this->unitY].addXgetTile + this->unitX;
            int const destinationTile
                = DAT_ViewportRenderState::instance.translationMatrix[this->destinationY].addXgetTile
                + this->destinationX;
            if (DAT_TileMapState::instance.PathConnectionLayer[unitTile]
                    != DAT_TileMapState::instance.PathConnectionLayer[destinationTile]
                && this->climbIsIllegal == 0 && this->allAssassinsUnk == 0) {
                if (DAT_TileMapState::instance.PathConnectionLayer[destinationTile] == 0) {
                    return 0;
                }
                if (MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::PathFindingState_Func::findConnectingAreaBetweenTwoAreas,
                        DAT_PathFindingState::ptr)(param_1, DAT_TileMapState::instance.PathConnectionLayer[unitTile],
                        DAT_TileMapState::instance.PathConnectionLayer[destinationTile])
                    == 0) {
                    return 0;
                }
            }
            this->searchQueue.pathPlanIndex = 0;
            this->field_0x7c = 1;
            if (this->climbIsIllegal == 0 && this->allAssassinsUnk == 0
                && MACRO_CALL_MEMBER(
                       OpenSHC::Map::Navigation::PathFindingState_Func::tracePathPlanToDestinationViaUnoccupiedTiles,
                       this)(this->unitX, this->unitY, this->destinationX, this->destinationY)
                    != FALSE) {
                this->DAT_Easy++;
                return this->searchQueue.pathPlanIndex;
            }
            this->DAT_Hard++;
            this->field_0x7c = 0;
            MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                DAT_DirectionAlgorithmState::ptr)(this->unitX, this->unitY, this->destinationX, this->destinationY);
            int const _budget = (DAT_DirectionAlgorithmState::instance.distanceHigh + 4)
                * (DAT_DirectionAlgorithmState::instance.distanceHigh + 4) * 10;
            this->searchQueue.pathPlanIndex = 0;
            BOOLEnum _found;
            if (this->notAllAssassinsUnk != 0) {
                _found = MACRO_CALL_MEMBER(
                    OpenSHC::Map::Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius, this)(
                    this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
            } else {
                if (this->allAssassinsUnk != 0) {
                    _found = MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius, this)(
                        this->unitX, this->unitY, this->destinationX, this->destinationY, _budget, FALSE);
                } else {
                    _found = MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::PathFindingState_Func::findSuitableSpawnLocationUnk, this)(
                        this->unitX, this->unitY, this->destinationX, this->destinationY, _budget, 0);
                }
                if (_found == FALSE) {
                    if (this->allAssassinsUnk != 0) {
                        _found = MACRO_CALL_MEMBER(
                            OpenSHC::Map::Navigation::PathFindingState_Func::pathFindingWithBuildingsIncluded, this)(
                            this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, 0);
                    } else if (this->climbIsIllegal != 0) {
                        _found = MACRO_CALL_MEMBER(
                            OpenSHC::Map::Navigation::PathFindingState_Func::findPathUsingClimbingWithHeightMargin16,
                            this)(this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
                    } else {
                        _found = MACRO_CALL_MEMBER(
                            OpenSHC::Map::Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius, this)(
                            this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
                    }
                }
            }
            if (_found == FALSE) {
                return 0;
            }
            if (this->allAssassinsUnk != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::traceAndCommitPathPlan, this)(
                    this->unitX, this->unitY, this->destinationX, this->destinationY, 3);
            } else if (this->climbIsIllegal != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::traceAndCommitPathPlan, this)(
                    this->unitX, this->unitY, this->destinationX, this->destinationY, 2);
            } else {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::traceAndCommitPathPlan, this)(
                    this->unitX, this->unitY, this->destinationX, this->destinationY, 1);
            }
            if (param_2 == 0 && this->field_0x94 != 0) {
                this->searchQueue.pathPlanIndex = 0;
                if (MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::PathFindingState_Func::calculatePathKeepAndWallsGatesNotAllowed,
                        this)(this->unitX, this->unitY, this->destinationX, this->destinationY, 100000)
                    != 0) {
                    MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::traceAndCommitPathPlan, this)(
                        this->unitX, this->unitY, this->destinationX, this->destinationY, 1);
                    return this->searchQueue.pathPlanIndex;
                }
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius,
                    this)(this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::traceAndCommitPathPlan, this)(
                    this->unitX, this->unitY, this->destinationX, this->destinationY, 1);
            }
            return this->searchQueue.pathPlanIndex;
        }

    }
}
}
