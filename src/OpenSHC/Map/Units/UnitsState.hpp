/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/UnitsState.hpp'
*/

#pragma once

#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/Instructions/MatchSpeedInstructionEnum.hpp"
#include "OpenSHC/Map/Units/Selection/UnitHitBoxFilter.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Game::Resources::ResourceType;
        using OpenSHC::IO::PackagedFileMagicNum;
        using OpenSHC::IO::Graphics::GmID;
        using OpenSHC::Map::Entities::EntityType;
        using OpenSHC::Map::Units::Unit;
        using OpenSHC::Map::Units::UnitInstructionType;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::Map::Units::Instructions::MatchSpeedInstructionEnum;
        using OpenSHC::Map::Units::Selection::UnitHitBoxFilter;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

        // SIZE: 0x002CA7E4 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
        // limit's too
        class UnitsState {
        public:
            int maxUnitCount; // 0x00000000 length: 4
            int unitCount; // 0x00000004 length: 4
            int blockedMoveCounter; // 0x00000008 length: 4
            int lastSelectedUnitID; // 0x0000000C length: 4
            int unitControlMode; // 0x00000010 length: 4
            int pendingUnitControlMode; // 0x00000014 length: 4
            int lostChimps; // 0x00000018 length: 4
            int assassinNearestEnemyDistance; // 0x0000001C length: 4
            int totalUnitsInSelection; // 0x00000020 length: 4
            int unitCountOfSelection[9]; // 0x00000024 length: 36
            byte unusedBytes01[44]; // 0x00000048 length: 44
            short selectedUnitsBitFlags[OPENSHC_UNIT_BITMASK_WORDS]; // 0x00000074 length: 400
            // a larger bitmask takes these bytes; Crusader Extreme's 625 words leave two of them
#if OPENSHC_UNIT_BITMASK_WORDS < 626
            byte unusedBytes02[852 - 2 * (OPENSHC_UNIT_BITMASK_WORDS - OPENSHC_UNIT_BITMASK_WORDS_ORIGINAL)]; // 0x204
#endif
            BOOLEnum hasEngineerSelected; // 0x00000558 length: 4
            int selectedForeignUnitOwner; // 0x0000055C length: 4
            int unitIDSelectedCatapultOrTrebuchet; // 0x00000560 length: 4
            int selectionUnitType[27]; // 0x00000564 length: 108
            int selectionSlots[8]; // 0x000005D0 length: 32
            int nHasOwnedUnitInSelection; // 0x000005F0 length: 4
            int climbX2; // 0x000005F4 length: 4
            int climbY2; // 0x000005F8 length: 4
            byte unusedBytes03[8]; // 0x000005FC length: 8
            dword timePreviousDoubleClick; // 0x00000604 length: 4
            int doubleClickCandidateUnitID; // 0x00000608 length: 4
            int euroUnitAcquisitionFailReason; // 0x0000060C length: 4
            int euroUnitRequiredResource; // 0x00000610 length: 4
            Unit units[OPENSHC_MAX_UNITS]; // 0x00000614 length: 2920000
            short unusedUnitIDArray[OPENSHC_MAX_UNITS]; // 0x002C9454 length: 5000
            int unusedUnitIDArrayIndex; // 0x002CA7DC length: 4
            DWORD creationTime; // 0x002CA7E0 length: 4

        private:
            UnitsState(UnitsState const&);
            void operator=(UnitsState const&);

        public:
            ~UnitsState();

            UnitsState();

            void clearAllUnits();

            int assignPeasantToBuilding(UnitType unitType, int buildingID, int playerID, int workerIndex);

            int euroRecruit(int unitType, undefined4 playersBarracksID, int playerID, int onlyCheckAvailability);

            int nonEuroRecruit(UnitType unitType, int recruitmentBuildingID, int playerID, int onlyCheckAvailability);

            void disbandUnit(int unitID);

            void assignNameToUnit(int unitID);

            void removeUnitFromItsTribe(uint unitID, int unitUID);

            void makeUnitStopWalkingByClearingPathProgressState(int unitID);

            int checkUnitHasPropertyBasedOnUnitType(int unitID, int property);

            void recomputeUnitStandingHeight(int unitID);

            void setMoveDelayForUnitsOnSameTiles(int unitID, int unitIDCurrentTilePosition);

            void setupUnitSharingTileIDs(int unitID, int unitCurrentTilePosition);

            BOOLEnum isUnitRegisteredOnItsOwnTile(int unitID);

            BOOLEnum ifAnyUnitOnSameTileIsLadder(int unitID);

            BOOLEnum ifAnyUnitOnSameTileIsLadderInRightDirection(int tile, int y);

            void triggerDesyncIfTileUnitLinkageInvalid(int tile);

            void removeUnitsSameTileLinkageIfNoLongerApplicable();

            void calculateUnitMovementSpeed(int unitID);

            BOOLEnum standUpIfSeated(int param_1);

            BOOLEnum sitDownIfStanding(int param_1);

            void setFacingDirectionTowardUnit(int param_1, int param_2);

            void setFacingDirectionTowardCoords(int param_1, int param_2, int param_3);

            BOOLEnum setUnitFacingDirectionTowardsTarget(int unitID, int targetUnitID);

            void setFacingDirectionTowardUnitMicro(int param_1, int param_2);

            BOOLEnum setUnitFacingDirectionForTargetXandY(int unitID, int targetX, int targetY);

            BOOLEnum setUnitFacingDirectionBasedOnBuilding(int unitID, int buildingID);

            BOOLEnum isComputerManagedNonPeasant(int param_1);

            void playHurtSFXForUnit(int unitID);

            int countLivingNondyingUnitsForPlayer(int unitType);

            void triggerStoneTowerDeathForPlayer(int param_1);

            void killAllUnownedUnits();

            void triggerDeathAnimationForAllWildlife();

            void killUnits(int playerID);

            void transferNonCourtUnitsToPlayer(int fromPlayer, int toPlayer);

            void makeCourtMemberUnitsDisappearAndSwapAllOtherUnitsOwnership(int param_1, int param_2);

            void makeUnitsDisappearThatCannotReachTheKeep(int playerID);

            void setRandomNumberOnCows(int playerID);

            void setMissionNumberSpecificLord(int missionNumber);

            BOOLEnum isUnitInDeathState(int unitID);

            BOOLEnum shouldUnitsEngageInMelee(int param_1, int param_2);

            int computeDamageFearFactorBonus(int damage, int playerID);

            BOOLEnum processUnitAttackOtherUnit(int unitID, int unit2ID);

            BOOLEnum processEntityDamageToUnit(int unitID, int entityID, int tileDistance);

            BOOLEnum processFireDamageToUnit(int unitID, int playerID, int halfTheDamage);

            void shootProjectile(int unitID, EntityType projectileType, int targetX, int targetY, int targetZUnk);

            void recomputeTroopValuesForPlayer(int playerID);

            int getArmySize(int playerID);

            int computeDistanceToNearestEnemyForLegacyMissions(int param_1);

            BOOLEnum returnFalseStub(int param_1);

            void setRandomShootLocation(int unitID, int microX, int microY, int z);

            int getRemainingRequiredEngineers(int unitID);

            BOOLEnum checkTargetBuildingPossibilityOrState(int unitID);

            BOOLEnum findAndAttackNearbyEnemyLaddermanInPosition(int unitID);

            int findAndDestroyAdjacentEnemyLadder(int param_1, int param_2);

            BOOLEnum getDestination2EqualsGivenCoordinates(int unitID, int x, int y);

            BOOLEnum isAtSecondaryDestination(int param_1);

            BOOLEnum hasUnitReachedDestination(int unitID);

            BOOLEnum hasUnitStoppedMoving(int unitID);

            BOOLEnum planRandomWalkForUnit(
                int unitID, uint searchBudgetLevel, int allowReturnPhase, int skipEqualDistance);

            void changeDestinationByAmount(int unitID, int leftover);

            void changeDestinationByLeftover(int unitID);

            void tracePathFromLadderExitSetDestination(int unitID);

            void updateUnitFadeAndVisibilityNearStructures(int unitID);

            void saveUnitStateBeforeInterruption(int param_1);

            void despawnUnreachableUnit(int param_1);

            void updateMicroPosition(int unitID);

            void stepMicroPositionAlongFacingDirection(int param_1);

            void applyTunnelDamageAlongPathPlan(uint unitID);

            int stopUnitIfNextToTarget(int unitID);

            BOOLEnum isWorkplaceBuildingOnAdjacentTile(int param_1);

            BOOLEnum setWorkplaceBuildingEntryAsTarget(int unitID, int entryAngleUnk);

            BOOLEnum unitIsInMoat(int unitID);

            void stampOccupancyFlagOnSurroundingTiles(int param_1);

            void writeSixToTileMap1104InAllDirections(int unitID, undefined4 six);

            int findEligibleUnitByTimeAndLocation(
                int unitID, int playerID, int unitXPosition, int unitYPosition, int zero1, int zero2);

            int selectNewBlessingTarget(int unitID);

            void applyDragBoxSelectionByPriority();

            void selectUnitsInDragBoxForCurrentPlayer();

            void selectFirstUnitInDragBoxAnyPlayer();

            void selectAllUnitsOfTypeForPlayer(int param_1, int param_2);

            void deselectAllUnitsOneByOne();

            void deselectUnit(int unitID);

            void filterUnitSelectionExcludeUnitType(int unitType);

            void filterUnitSelectionForUnitType(int unitType);

            void recountUnitsInSelection();

            BOOLEnum selectionContainsEngineersOnly();

            BOOLEnum selectionHasEngineers();

            BOOLEnum selectionHasArchers();

            BOOLEnum selectionHasMobileAssaultUnits();

            BOOLEnum selectionHasMixedAssaultAndInfantry();

            uint getSelectedEngineerCarryingResource();

            int selectionContainsTunnelersOnly();

            BOOLEnum selectionContainsRangedOnlyUnits();

            BOOLEnum selectionContainsLaddermenOnly();

            BOOLEnum selectionContainsOnlyArabAssassins();

            int selectionContainsShieldmenOnly();

            BOOLEnum selectionHasShieldOrSiegeMobileUnits();

            BOOLEnum selectionHasShieldOrSiegeTower();

            BOOLEnum selectionHasNoRangedUnits();

            BOOLEnum selectionHasFootSoldiers();

            uint getSelectedLordIDIfOwnedByCurrentPlayer();

            int createUnitSelection();

            int createTribeFromSelectedUnits();

            void playerMakeUnitSelection(int playerID, int tribeID);

            void getFirstSelectedUnitID(int unitID);

            void selectSiegeEngineAndPlayFeedback(int playerID, int unitID, int tribeID);

            void makeSelectionBasedOnShortcut(int section1099ID);

            BOOLEnum isUnitShortcutAvailable(int unitHotKeyNumber);

            void selectTribeUnitsForPlayer(int playerID, int tribeID);

            UnitType getUnitTypeOfFirstSelectedUnit();

            BOOLEnum selectionHasMovableNonSiegeUnit();

            uint getFirstSelectedUnitOfEitherType(int param_1, int param_2);

            int getMaxStoneAmmoInSelectedSiegeEngines();

            undefined4 countSelectedCatapultsAndTrebuchets();

            uint returnFirstSelectedEngineer();

            uint getTunnelerIDOnlyIfFirstSelected();

            uint getFirstSelectedLadderUnitID();

            BOOLEnum canAUnitClimb();

            uint getFirstSelectedSiegeEngineID();

            uint getFirstSelectedCatapultOrTrebuchetID();

            BOOLEnum isTowerTileOvercrowdedByCurrentPlayer(int param_1);

            BOOLEnum checkAnySelectedUnitCannotClimb();

            BOOLEnum selectionHasUnmannedSiegeEngine(int param_1);

            int selectionContainsCombatUnit(uint unitID);

            void queueEscapeCommand();

            void queueUnitTypeCommand(undefined4 unitType);

            void queueClickNavigateMenuOrEscape(undefined4 param_1);

            void clearOrDeselectUnitFromSelection(int playerID, int unitID, int unitType);

            void clearSelectionCountsAndPlayerIDs();

            void giveMoveCommand(int tribeID, int x, int y, int patrol, int matchUnitSpeeds);

            void giveTribeMoveInstructionHumans(
                int tribeID, uint x, uint y, int rallyBool, MatchSpeedInstructionEnum speedMatching);

            void extendRallyPoint(int tribeID, int mouseX, int mouseY, int rallyCount);

            void queueDisbandAndAttackCommand2Params(undefined4 param_1, undefined4 param_2);

            void queueDisbandAndAttackCommand3Params(int tribeID, UnitInstructionType instruction, int targetID);

            void queueDisbandAndAttackCommand4Params(
                int tribeID, UnitInstructionType instruction, int targetID, int targetUID);

            void queueDisbandAndAttackCommand5Params(
                int tribeID, UnitInstructionType instruction, int targetID, int targetUID, int instructionParamUnk);

            void relayTribeInstruction(
                int tribeID, UnitInstructionType instructionType, int targetID_1, int targetID_2, int param_5);

            uint findFreeTileNearby(uint unitID, uint tile);

            BOOLEnum findTunnelTarget(int originBuildingID, int targetPlayer);

            int getAliveLordForPlayer(int playerID);

            int getRawDeerCount();

            int findNearestShootableDeer(int param_1);

            int findNearestIdleCowForPlayer(int param_1, int param_2, int param_3);

            int findClosestAnimalStoreResult(int maxDistance, BOOLEnum excludeCows, uint x, uint y);

            int findClosestEnemyByAreaAndRange(int param_1, uint param_2, uint param_3, int param_4);

            BOOLEnum tryAttackUnitID(int unitID_1, int unitID_2);

            void removeSiegeEngineFromTower(int buildingID);

            void holdBackAllAIPlayers();

            int getUnitStateTextParameterAndResourceType(int unitIndex, ResourceType* pResourceType);

            GmID getPeasantGmID(int unitID);

            BOOLEnum chooseHusbandAndWife(int* husbandID, int* wifeID);

            BOOLEnum isWorkerTakingGoodsToStore(int unitID);

            int getWorkerBlockingStateIfStuck(int param_1);

            int findActiveSiegeEngineForTribe(int param_1);

            int getLivingSelectableUnit(int playerID);

            void renderDebugDataUnitData(int x, int y, int width, int height);

            void setUnitValues(int unitID, UnitType unitType);

            void commitPendingUnitPosition(int unitID);

            void setupUnitSharingCurrentTilePosition(int unitID);

            void teleportUnitToUnitXAndY(int unitID);

            int getEnemyUnitIDNearby(int unitID, int tileUnk, int unitHeight);

            void prepareProjectileTarget(int shooterID, int targetID, int leadDistanceUnk);

            BOOLEnum harassBuildingsWithSiegeAI(int unitID);

            BOOLEnum setDestinationForUnit(int unitID, uint x, uint y, int reusePathingInfo);

            void resumeMovementAfterInterruption(int unitID);

            void exitLadder(int unitID);

            uint getUnitInHitBox(UnitHitBoxFilter filterMode);

            BOOLEnum setDestinationNearTargetedBuilding(int unitID, int param_2);

            int selectWorkerSpeechOrMoraleStateID(int unitID);

            void upgradeMapFormatForUnits(
                PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion);

            int spawnUnit(int playerID, int displayColor, int microXPosition, int microYPosition, int terrainHeight,
                UnitType unitType);

            int changeUnitType(int unitID);

            void deleteUnit(uint unitID);

            void commitUnitLocation(int unitID);

            void resetUnitMovementState(int unitID);

            void clearHiddenFlagAndUpdatePosition(int unitID);

            void setPositionOfUnit(int unitID, int x, int y, undefined4 height);

            void commitMimmicLocation(int unitID);

            BOOLEnum ifOnADefensiveStructureSetDestinationInDirectionOfTarget(int unitID);

            void processMeleeInitiation(int unitID);

            void resumeMovementIfNoAttackTarget(int param_1);

            dword findNearestEnemyAndHeadTowardsIt(int unitID);

            BOOLEnum acquireShootTarget(int unitID);

            BOOLEnum updateClimbing(int unitID);

            void unitClimbing(int param_1);

            int handleUnitMovementWhenTargetingBuildings(int unitID);

            BOOLEnum moveToFreeTileNearby(int unitID);

            BOOLEnum processUnitMove(int unitID, int speedCategory);

            void updateUnits();
        };

        static_assert_cpp98_obj(!OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(UnitsState) == 2926564, UnitsState);

#pragma pack(pop)

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
