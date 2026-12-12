/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Navigation/PathFindingState.hpp'
*/

#pragma once

#include "OpenSHC/Map/ClimbData.hpp"
#include "OpenSHC/Map/Navigation/PathFindingStatePartB.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::ClimbData;
        using OpenSHC::Map::Navigation::PathFindingStatePartB;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

        // SIZE: 0x000CC670
        class PathFindingState {
        public:
            int maxClimbDataCount; // 0x00000000 length: 4
            int searchGeneration; // 0x00000004 length: 4
            int unitX; // 0x00000008 length: 4
            int unitY; // 0x0000000C length: 4
            int destinationX; // 0x00000010 length: 4
            int destinationY; // 0x00000014 length: 4
            int climbX; // 0x00000018 length: 4
            int climbY; // 0x0000001C length: 4
            int mappingYRelated; // 0x00000020 length: 4
            int yLimit; // 0x00000024 length: 4
            int field_0x28; // 0x00000028 length: 4
            int ALG_TargetX; // 0x0000002C length: 4
            int ALG_TargetY; // 0x00000030 length: 4
            int ALG_TargetTile; // 0x00000034 length: 4
            int resultX; // 0x00000038 length: 4
            int resultY; // 0x0000003C length: 4
            int resultTile; // 0x00000040 length: 4
            int ALG_ResultX; // 0x00000044 length: 4
            int ALG_ResultY; // 0x00000048 length: 4
            int ALG_ResultTile; // 0x0000004C length: 4
            undefined1 padding_0x50[12]; // 0x00000050 length: 12
            int ALGO_TotalTroopValue; // 0x0000005C length: 4
            int ALGO_TotalTroopCount; // 0x00000060 length: 4
            int field_0x64; // 0x00000064 length: 4
            undefined1 padding_0x68[4]; // 0x00000068 length: 4
            int toggleUpdateSeparateAreaTileMap; // 0x0000006C length: 4
            int field_0x70; // 0x00000070 length: 4
            int field_0x74; // 0x00000074 length: 4
            int DAT_lWys; // 0x00000078 length: 4
            int field_0x7c; // 0x0000007C length: 4
            int notAllAssassinsUnk; // 0x00000080 length: 4
            int climbIsIllegal; // 0x00000084 length: 4
            int allAssassinsUnk; // 0x00000088 length: 4
            int distance; // 0x0000008C length: 4
            int field_0x90; // 0x00000090 length: 4
            int field_0x94; // 0x00000094 length: 4
            int field_0x98; // 0x00000098 length: 4
            int field_0x9c; // 0x0000009C length: 4
            int calculations; // 0x000000A0 length: 4
            int DAT_Mini_spreads; // 0x000000A4 length: 4
            int DAT_Easy; // 0x000000A8 length: 4
            int DAT_Hard; // 0x000000AC length: 4
            int searchNonmatchCount; // 0x000000B0 length: 4
            int searchMatchCounter; // 0x000000B4 length: 4
            undefined1 padding_0xb8[4]; // 0x000000B8 length: 4
            int DAT_Ass; // 0x000000BC length: 4
            int field_0xc0; // 0x000000C0 length: 4
            int DAT_Test_likely; // 0x000000C4 length: 4
            int DAT_Test_gatehouse; // 0x000000C8 length: 4
            int totalZones; // 0x000000CC length: 4
            undefined1 padding_0xd0[8]; // 0x000000D0 length: 8
            int numberOfClimbTeleports; // 0x000000D8 length: 4
            int debugGreatestClimbLoading; // 0x000000DC length: 4
            int zoneSizesArray[1000]; // 0x000000E0 length: 4000
            int sum; // 0x00001080 length: 4
            ClimbData climbData[200]; // 0x00001084 length: 103200
            PathFindingStatePartB searchQueue; // 0x0001A3A4 length: 729804

        private:
            PathFindingState(PathFindingState const&);
            void operator=(PathFindingState const&);

        public:
            PathFindingState() {};
            ~PathFindingState() {};

            // Constructor
            PathFindingState* Constructor_PathFindingState();

            undefined4 getComputationalTileIndex();

            int getTileInSearchQueue(int index);

            void clearPathFindingTileMaps();

            void bindPathPlanToAlgorithmStateAndReset(byte* pPathPlan);

            int findClosestTileToStartingTile(int param_1);

            int findNextTileInExistingSearchThatIsModuloDistanceAway(int modulo, int x, int y);

            dword pathFindingResultBased(int param_1, int x, int y, int extraDistance);

            dword findNextTileByModuloAmongPreviousSearchNotOnDefensiveStructure(int modulo, int x, int y);

            BOOLEnum doMoveFromTileToTile(
                int unitID, int tile, int y, int direction, int moveRelatedFlag, int ignoreAssassinClimbing);

            BOOL findNeighbourTileThatCanServeAsClimbPointClosestToXY(uint x, uint y, uint x2, uint y2);

            void findPositionForGivenClimbArea(int area, uint x, uint y);

            BOOLEnum findLinkageBasedPathOrWalkRadius(
                uint x, uint y, uint x2, uint y2, int maxIterations, BOOLEnum continuePreviousSearch);

            BOOLEnum findSuitableSpawnLocationUnk(
                int x, int y, int x2, int y2, int maxIterations, BOOLEnum continuePreviousSearch);

            BOOLEnum findPathUsingClimbingWithHeightMargin16(
                uint x, uint y, uint x2, uint y2, int budget, BOOLEnum continueSearch);

            BOOLEnum pathFindingWithBuildingsIncluded(
                uint x, uint y, uint x2, uint y2, int maxOptionsToTry, int zeroMeansResetAlgorithm);

            BOOLEnum calculatePathKeepAndWallsGatesNotAllowed(int x1, int y1, int x2, int y2, int maxTries);

            uint commitUnitPathPlanUsingWalkLayer(uint param_1, int param_2, int param_3);

            BOOLEnum updateSeparateAreaTileMap(BOOLEnum forceUpdate);

            BOOLEnum updatePathLinkageLayerBasedOnBuildingsUnk(int yUnk, int tile);

            void updatePathLinkageLayerAtTileForSomeLogicalReason(int tile, int y);

            void updatePathLinkageTileMapRelatedToGates(int buildingID);

            void updatePathLinkageTileMapRelatedToKeeps(int buildingID);

            void updatePathLinkageTileMapRelatedToSiegeTower(int param_1);

            BOOLEnum tracePathPlanToDestinationViaUnoccupiedTiles(uint x, uint y, uint destX, uint destY);

            void reverseCurrentPathPlan();

            void raiseLand2(uint x, uint y, int maxDistance);

            void updateWalkAndPathLayer(int param_1, uint xPosition, uint yPosition);

            void setChangedLayerZeroBasedOn40x40Layer(uint flag_and_offset);

            BOOLEnum getYSmallerThanYLimit();

            void pathFindingDeerAndLionsUnk(int originArea, uint destinationX, uint destinationY);

            void algTunnelerFindTarget(int playerID, int targetPlayerID, int distance, int originX, int originY);

            void findMapBorderEdgeTileAndStoreInSignpostData(int signpostID, int maxDistance, uint x, uint y);

            void findFurthestSeaTile(int budget, uint x, uint y);

            void getTileInSquareBrush(int brushTileIndex, uint x, uint y);

            BOOLEnum setupBabyTreeLocationInfo(int param_1, int treeType, uint x, uint y);

            BOOLEnum findNoTreeInRange(int budget, uint x, uint y);

            BOOLEnum findDestinationCostLowerThan6(int tile, int maxDistance);

            void computeTotalUnitsWithinDistance(
                int playerID, int sameTeamUnits, int someLogicalTileProperty, int tile, int distance);

            void computeNextRallyPointDestination(int unitID, uint xPos, uint yPos);

            BOOLEnum findDirectNeighbourWalkableTile(uint x, uint y);

            void findPathableTileWithoutUnitWithBuildingAtXY(int unitID, uint x, uint y);

            void findFreeTileOnDefensiveStructure(int unitID, uint x, uint y);

            void findWalkableTileThatDoesNotContainUnit(int unitID, uint x, uint y, int considerUnits);

            BOOLEnum someBinaryAlgFunctionPathFinding(int unitID);

            BOOLEnum findClosestFreeTileNearUnitOnBuilding(int buildingID, int unitID, int x, int y, int* pX, int* pY);

            BOOLEnum checkEnemyBuildingOrDefensiveStructureWithin12Tiles(int playerID, uint x, uint y);

            void budgetFloodFillOnCertainPathLayer(uint x, uint y, int marker, int budget);

            void updateUnitDeathHeatmapIn3SpacesAroundTile(uint x, uint y);

            void recomputeALGPathFindingTileMapUnk(int someMax, uint x, uint y, undefined4 aiInfoFlag);

            void updateAIZoneWithFloodFill0x20(int max, uint x, uint y);

            BOOLEnum findAIZoneWithFlags(int maxDistance, uint x, uint y, byte aiInfoFlags);

            int findArcherRelatedAttackInfoIndex(int max, uint x, uint y, int tribeID);

            int findSupportPointIndex(int max, uint x, uint y, int tribeID);

            int algFindAttackAngle(int maxDistance200, uint x, uint y, int tribeID);

            dword findAppropriateLocationForSiegeTent(
                int distanceUnk, uint x, uint y, undefined4 selectionID, uint requiredDistanceFromAIZone, int playerID);

            dword pathFindingRelated(int param_1, uint param_2, uint param_3, int param_4);

            int pathfindingRelated49ff20(uint x, uint y, int playerID, uint distanceUnk, int usePenalty);

            int findBestAttackTileByPathCost(uint param_1, uint param_2, int param_3, uint param_4);

            int findNearestEnemyBuildingWithinDistance(int param_1, int param_2, int param_3, int param_4);

            int findNearestEnemyUnitWithinDistance(int param_1, int param_2, int param_3, int param_4);

            int getGatehouseNearSomethingUnk(int param_1, int param_2, int param_3, int maxDistance);

            int findDistanceOrThreatLevelToUnitUnk(int param_1, int param_2, int param_3, int param_4);

            void setWalkabilityBorderLogicLayerForSmallerMapSizes();

            void aggressiveStanceTargetBuildingAtRange(int unitID, int maxDistance);

            BOOLEnum isEnemyTooCloseUnk(int playerID, uint x, uint y, int requiredDistance);

            int tracePathToFriendlyDefensesAndReturnTileUnk(int playerID, uint x, uint y);

            dword findOwnedGatehouse(int playerID, uint x, uint y);

            BOOLEnum isTileInRangeOfKeepRange(int playerID, uint x, uint y, int range);

            BOOLEnum findSomeSuitableLocationUnk(int playerID, uint x, uint y, int maxDistance);

            void placeCommemoratingStatueAtGoodLocation(int playerID);

            BOOLEnum isSignPostWithinDistance(uint x, uint y, int limit);

            BOOLEnum spreadAlgorithmForFlagsAndBraziersUnk(
                int playerID, uint x, uint y, int maxDistance, int destroyFound);

            BOOLEnum igniteFireAtTilesDistanceAway(int tile, int maxDistance, int playerID);

            BOOLEnum findAccessibleWallAndNearbyFreeTile(uint unitID, int tile, int* pFreeTile, int* pDefensesTile);

            BOOLEnum healUnitsOfPlayerWithinRadius(int param_1, int param_2, int param_3, int param_4);

            BOOLEnum certainDamageToUnitsUnk(int tile, int maxDistance, int playerID, int damage, bool isArrowVolley);

            bool pathFindingToAttackCastleIncludingMoat(
                int playerID, int wallOwnerPlayerID, uint x, uint y, byte* out_reachedWall, int* out_x, int* out_y);

            void computeAIZoneLayer(int attackedPlayerID, int canReachKeep, int param_3);

            int setClimbBasedOnClosestClimbData(int unitID, int ladderWallGroup, int ladderArea);

            BOOLEnum isUsableClimbWithinArea(int area, int wallDataID);

            void clearClimbData(int param_1);

            void recountUnitsUsingClimbData(int climbDataID);

            int registerUnitOnClimbData(int climbDataID, int unitID);

            void clearActiveClimbDataOfType6And7();

            int calculateCanPlayerUnitsNavigateToAreaFromArea(
                int playerID, dword fromArea, dword toArea, int permitClimb);

            int findConnectingAreaBetweenTwoAreas(int playerID, dword fromArea, dword toArea);

            BOOLEnum calculateCanReachUsingCachedAreaLogic(int tile1, int tile2);

            undefined4 findBestAdjacentClimbTileToTarget(
                int param_1, uint param_2, uint param_3, uint param_4, uint param_5);

            void updatePathLinkageLayerForEachBuildingAtEachTile();

            void updatePathLinkagesInAllEightDirections(int y, int tile);

            void findBestAttackTargetTileWithHeightAndOwner(int maxDistance, uint x, uint y, int direction,
                int heightMargin, int attackFacingDirection, int targetPlayerID, int maxZoneDistance,
                BOOLEnum isFireBallista);

            void storeDestinationOptionsUnk(int signpostID);

            void setDestinationPairsBasedOnPreviousSearch(int playerIDMin1, int attackedPlayerID);

            void setMoveDestinationPairs(int playerIDmin1, int playerID, int maxCost);

            void spawnUnitAndAddToTribe(int playerID, int displayColor, int count, UnitType unitType, int tribeID);

            void searchCertainPathLayer();

            void computeAttackVectorsBasedOnXAndY(int playerID);

            BOOLEnum findCrossAreaBridgeTileToTarget(int param_1, uint param_2, uint param_3);

            int canNavigateFunctionReturnsArea(int playerID, dword targetArea, uint unitX, uint unitY);

            void updateWalkLayerAndAIPathCostLayer(int limit, uint borderDistance, dword fromArea, int playerID);

            void pathfindingForAttacksUnk(int tribeID, int buildingID, int param_3, dword param_4, int param_5);

            void pathPlanningForTribe(
                uint tribeID, undefined4 targetUnitID, uint x, uint y, int unitCount, dword area, int playerID);

            void findFreeSpaceNextToEnemyDefensiveStructureInSameAreaWithinDistance(
                int tile, int maxDestinations, int area, int playerID, int shortenedDistance, int direction);

            void populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea(
                int tile, int maxDestinations, dword area, int playerID);

            int findUnitPreferredOrientationBasedConnectedTile(int unitID, int tile);

            int findBuildingAccessPoint(int unitID, int buildingID, int* pResultTile);

            void pathfindingUpdate_0x4a8ab0(int param_1);

            BOOLEnum isOpponentBuildingInRange(
                int playerID, int x, int y, int range, int param_5, int param_6, int keepRange);

            void clearAllClimbData();

            int createClimbData(int size, int buildingID, int unitID, int direction, int param_5);

            void updateClimbData();

            void traceAndCommitPathPlan(uint x, uint y, uint x2, uint y2, int traceMode);

            dword doPathfinding(int param_1, int param_2);

            undefined4 retraceAndCommitPathPlan();
        };

        static_assert_cpp98_obj(sizeof(PathFindingState) == 837232, PathFindingState);

#pragma pack(pop)

    } // namespace Navigation
} // namespace Map
} // namespace OpenSHC
