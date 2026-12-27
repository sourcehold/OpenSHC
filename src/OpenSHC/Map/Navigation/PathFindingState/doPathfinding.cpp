#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A9C90
        // FUNCTION: STRONGHOLDCRUSADER 0x004A9B20
        dword PathFindingState::doPathfinding(int param_1, int param_2)
        {
            int const unitTile = DAT_ViewportRenderState.translationMatrix[this->unitY].addXgetTile + this->unitX;
            int const destinationTile
                = DAT_ViewportRenderState.translationMatrix[this->destinationY].addXgetTile + this->destinationX;
            if (DAT_TileMapState.PathConnectionLayer[unitTile] != DAT_TileMapState.PathConnectionLayer[destinationTile]
                && this->climbIsIllegal == 0 && this->isAssassinMove == 0) {
                if (DAT_TileMapState.PathConnectionLayer[destinationTile] == 0) {
                    return 0;
                }
                if (DAT_PathFindingState.findConnectingAreaBetweenTwoAreas(param_1,
                        DAT_TileMapState.PathConnectionLayer[unitTile],
                        DAT_TileMapState.PathConnectionLayer[destinationTile])
                    == 0) {
                    return 0;
                }
            }
            this->searchQueue.pathPlanIndex = 0;
            this->isDirectPath = 1;
            if (this->climbIsIllegal == 0 && this->isAssassinMove == 0
                && this->tracePathPlanToDestinationViaUnoccupiedTiles(
                       this->unitX, this->unitY, this->destinationX, this->destinationY)
                    != FALSE) {
                this->DAT_Easy++;
                return this->searchQueue.pathPlanIndex;
            }
            this->DAT_Hard++;
            this->isDirectPath = 0;
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                this->unitX, this->unitY, this->destinationX, this->destinationY);
            int const _budget
                = (DAT_DirectionAlgorithmState.distanceHigh + 4) * (DAT_DirectionAlgorithmState.distanceHigh + 4) * 10;
            this->searchQueue.pathPlanIndex = 0;
            BOOLEnum _found;
            if (this->forceLinkagePathfinding != 0) {
                _found = this->findLinkageBasedPathOrWalkRadius(
                    this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
            } else {
                if (this->isAssassinMove != 0) {
                    _found = this->findLinkageBasedPathOrWalkRadius(
                        this->unitX, this->unitY, this->destinationX, this->destinationY, _budget, FALSE);
                } else {
                    _found = this->findLinkageBasedPathThroughFreeTiles(
                        this->unitX, this->unitY, this->destinationX, this->destinationY, _budget, 0);
                }
                if (_found == FALSE) {
                    if (this->isAssassinMove != 0) {
                        _found = this->pathFindingWithBuildingsIncluded(
                            this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, 0);
                    } else if (this->climbIsIllegal != 0) {
                        _found = this->findPathUsingClimbingWithHeightMargin16(
                            this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
                    } else {
                        _found = this->findLinkageBasedPathOrWalkRadius(
                            this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
                    }
                }
            }
            if (_found == FALSE) {
                return 0;
            }
            if (this->isAssassinMove != 0) {
                this->traceAndCommitPathPlan(this->unitX, this->unitY, this->destinationX, this->destinationY, 3);
            } else if (this->climbIsIllegal != 0) {
                this->traceAndCommitPathPlan(this->unitX, this->unitY, this->destinationX, this->destinationY, 2);
            } else {
                this->traceAndCommitPathPlan(this->unitX, this->unitY, this->destinationX, this->destinationY, 1);
            }
            if (param_2 == 0 && this->pathWallTileCount != 0) {
                this->searchQueue.pathPlanIndex = 0;
                if (this->calculatePathKeepAndWallsGatesNotAllowed(
                        this->unitX, this->unitY, this->destinationX, this->destinationY, 100000)
                    != 0) {
                    this->traceAndCommitPathPlan(this->unitX, this->unitY, this->destinationX, this->destinationY, 1);
                    return this->searchQueue.pathPlanIndex;
                }
                this->findLinkageBasedPathOrWalkRadius(
                    this->unitX, this->unitY, this->destinationX, this->destinationY, 100000, FALSE);
                this->traceAndCommitPathPlan(this->unitX, this->unitY, this->destinationX, this->destinationY, 1);
            }
            return this->searchQueue.pathPlanIndex;
        }

    }
}
}
