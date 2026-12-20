/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/TribesState.hpp'
*/

#pragma once

#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitStateShort.hpp"
#include "OpenSHC/Map/Units/Tribe.hpp"
#include "OpenSHC/Map/Units/UnitIDMovementDistancePair.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::AI::Tribes::AITribeType;
        using OpenSHC::IO::PackagedFileMagicNum;
        using OpenSHC::Map::MappersEnum;
        using OpenSHC::Map::Units::SomeTribeBehaviorType;
        using OpenSHC::Map::Units::Tribe;
        using OpenSHC::Map::Units::UnitIDMovementDistancePair;
        using OpenSHC::Map::Units::UnitInstructionType;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::Map::Units::Behavior::UnitStanceEnum;
        using OpenSHC::Map::Units::Instructions::UnitMatchSpeedEnum;
        using OpenSHC::Map::Units::States::UnitStateShort;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

        // SIZE: 0x000FB3D0 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
        // limit's too
        class TribesState {
        public:
            undefined4 DAT_CurrentTribeID; // 0x00000000 length: 4
            int clans; // 0x00000004 length: 4
            undefined4 highestActiveTribeID; // 0x00000008 length: 4
            undefined4 ALG_ResultX; // 0x0000000C length: 4
            undefined4 ALG_ResultY; // 0x00000010 length: 4
            undefined4 ALG_ResultTileIndex; // 0x00000014 length: 4
            undefined4 field_0x18; // 0x00000018 length: 4
            BOOLEnum patrolButtonPressed; // 0x0000001C length: 4
            undefined4 rallyCount; // 0x00000020 length: 4
            undefined4 field_0x24; // 0x00000024 length: 4
            Tribe tribes[OPENSHC_MAX_TRIBES]; // 0x00000028 length: 1025000
            UnitIDMovementDistancePair unitsByMovementDistance[1001]; // 0x000FA410 length: 4004
            int unitsByMovementDistanceCount; // 0x000FB3B4 length: 4
            int fcn_mtribe; // 0x000FB3B8 length: 4
            int tribeCopiedToSlot0; // 0x000FB3BC length: 4
            int lastRabbitSpawnX; // 0x000FB3C0 length: 4
            int lastRabbitSpawnY; // 0x000FB3C4 length: 4
            DWORD constructorTime; // 0x000FB3C8 length: 4
            undefined1 padding_0xfb3cc[4]; // 0x000FB3CC length: 4

        private:
            TribesState(TribesState const&);
            void operator=(TribesState const&);

        public:
            ~TribesState();

            TribesState();

            void giveUnitSelectionMoveInstructionNoMatchedSpeed(
                int tribeID, uint x, uint y, int rallyBool, int doRally);

            void clearAllTribes();

            void reassignActiveTribesOwner(int param_1, int param_2);

            void swapTribeOwnership(int playerA, int playerB);

            BOOLEnum moveUnitToBehaviorTarget(int unitID, int param_2);

            void predictUnitInterceptPosition(int targetUnitID, int unitID, int* unitCurrentX, int* unitCurrentY);

            UnitType getMajoritySelectedUnitType(int tribeID, int* maximumCount);

            void playUnitSelectionSound(int tribeID);

            void playUnitCombatSpeechForTarget(int selectionID, int unitID);

            void playUnitSelectSpeech(undefined4 param_1);

            void playUnitMoveSpeech(int tribeID);

            void playAttackCommandFeedback(int tribeID);

            void playPatrolCommandSpeech(undefined4 param_1);

            void playTunnelerCommandSpeech();

            void playWorkCommandSpeech(undefined4 param_1);

            void applyTribeBehaviorType(int attackWave, SomeTribeBehaviorType tribeBehaviorType);

            void updatePeasantSeatingAtBuilding(int buildingID, int peasantCountUnk, int resetAlwaysZeroUnk);

            BOOLEnum tribeCorrespondsWithUID(int tribeID, uint tribeUID);

            int getUnitIDForIndexInTribe(int tribeID, int unitSelectionIndex);

            int getSpecificUnitFromTribe(int tribeID, int iterationIndex);

            int setWhetherTribeContainsAnyUnits(int tribeID);

            void addUnitToSelected(int unitID);

            BOOLEnum unitIsSelectedByPlayer(uint unitID);

            void addUnitToTribe(int unitID, int tribeID);

            void removeUnitFromThisTribeIfInTribe(int unitID, int tribeID);

            int getAvailableTribeID(int playerID);

            int createTribeForPlayer(int playerID);

            int createTribe(int playerID, int setAsCurrentTribeID);

            int createPlayerTribe(int playerID, undefined4 one, int tribeID);

            void addUnitsToTribeAndComputeMovementSpeed(int playerID, int tribeID);

            void addUnitToTribeAndUpdateTribeMovementSpeed(int param_1, uint unitID, int tribeID);

            void clearTribe(int param_1);

            void queueUnitStance(undefined4 stanceID, undefined4 param_2);

            void setUnitStance(int tribeID, UnitStanceEnum unitStance);

            void addRallyPoint(int tribeID, int destinationX, int destinationY, int step);

            void snapshotSelectionTribeAndComputeStance(int playerID);

            void restoreSelectionTribeSnapshot(undefined4 param_1, int tribeID);

            void trimTribeToSize(int tribeID, int smallerSize);

            void spawnUnitsForAITribe(AITribeType tribeType, int tileX, int tileY, int spawnOwnerUnk, UnitType unitType,
                int unitCount, int ownerPlayerIndex);

            dword spawnUnitsIntoNewTribe(undefined4 counter, int tribeType, int x, int y, int playerID,
                UnitType unitType, UnitType unitType2, int unitType1Count, int unitType2Count);

            int createTribeWithSpawnedUnit(
                int someIndex, AITribeType tribeType, int x, int y, int playerID, UnitType unitType, int count);

            int spawnUnitsAroundLocation(
                AITribeType tribeType, int aroundX, int aroundY, int playerID, UnitType unitType, int count);

            void clearAnimalSpawnLocations();

            void storeDeerXAndYinMapInfo(undefined4 x, undefined4 y);

            void storeLionXAndYInMapInfo(undefined4 x, undefined4 y);

            void setRabbitSpawnXY(int x, int y);

            void setCamelSpawnXY(undefined4 x, undefined4 y);

            BOOLEnum findRecentOrSignpostSpawnLocation(uint* _outX, uint* _outY);

            BOOLEnum hasAvailableSpawnSlotForWildlifeOrMercs();

            void updateAnimalHerdBehaviorState(int tribeID);

            int getNonDyingUnit(int tribeID);

            void countDeerEfficiently();

            void markTribeAsAnimalTribe(int param_1);

            void flagTribesOfType(int tribeType);

            void consumeFlaggedTribesOfType(int tribeType, int maxTribesToConsume);

            void aiAssignNewUnitToTribe(int playerID, int unitType, int unitID);

            BOOLEnum scatterTribeUnitsRandomly(int tribeID);

            void drawFlagsAndUnitDestinations(int tribeID);

            void upgradeTribeArrayLayoutForMapVersion(
                PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion);

            BOOLEnum updateTribeRallyFlags(int tribeID);

            void clearTribeUnitsMoveExclusionFlag(int tribeID);

            BOOLEnum isTribeAllAssassins(int tribeID);

            int getFirstUnitInTribeThatIsOnXTerrain(int selectionID);

            BOOLEnum tribeHasActiveLaddermanUnit(int tribeID);

            BOOLEnum tribeContainsUnitThatCanClimb(int tribeID);

            BOOLEnum selectionContainsHorses(int tribeID);

            UnitType getMajorityArcherTypeEuropeanOrArabian(int selectionID);

            BOOLEnum applyMoveCommandOrRallyCommandToTribe(
                int tribeID, int x1, int y1, int isRallying, int storeAsRallyPoint);

            BOOLEnum assignAttackTargetsForTribe(int tribeID, SomeTribeBehaviorType targetType);

            BOOLEnum stopTribeMovementAndCheckIdle(int param_1);

            void sortTribePathDestinationsByCost(int tribeID, int horseAndRamCount);

            BOOLEnum isTribeUnitBlockedByOtherUnit(int param_1);

            int getTribeArrivalStatus(int tribeID);

            BOOLEnum isTribePathToDestinationClear(int param_1, uint param_2, uint param_3, uint param_4, uint param_5);

            void applyLadderDestructionToTribeUnits(int param_1);

            void applyUnitTopSpeedDelayBasedOnTribeSize(int tribeID, BOOLEnum param_2);

            void playArcherCommandSpeech(int selectionID);

            BOOLEnum anyUnitsOfTribeAreOutsideCoverageOfPathFindingAlg(int tribeID, int algTileFlag);

            void applyMovementDistanceToUnitsInTribe(int tribeID);

            void applyMovementDistanceToUnitsInTribeBasedOnUnitNumberInTribe(int tribeID);

            BOOLEnum hasEveryTribeUnitStoppedWalking(int tribeID, int param_2);

            void setTargetUnitForTribe(int tribeID);

            void setStateForAllTribeUnits(int tribeID, UnitStateShort unitState);

            void standUpAllTribeUnits(int tribeID);

            BOOLEnum allUnitsReachedTheirDestination(int tribeID);

            void removeAllTribeUnits(int tribeID);

            BOOLEnum addUnitToNewTribe(uint unitID);

            void removeSelectedUnitsFromTheirCurrentTribes(int playerID);

            void clearTribesOfUnitType(int param_1, int param_2);

            void clearTribesNotOfUnitType(int playerID, int unitType);

            void removeUnitFromTribe(int unitID, int tribeID);

            int popUnitFromTribe(int tribeID);

            dword createAnimal(MappersEnum animalType, uint x, uint y, int tile);

            BOOLEnum spawnDeerLionOrRabbit(int tribeID, int spawnInterval, UnitType unitType);

            BOOLEnum trySpawnAdditionalWildlifeForTribe(
                int tribeID, int spawnIntervalTicks, int maxUnitsOfType, int unitType);

            void respawnDeer();

            void spawnRabbitAtFirstFreeSpawnPoint();

            void upgradeMapTribesState(
                PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion);

            undefined4 giveTribeMoveInstruction(
                int tribeID, uint x1, uint y1, int rallyBool, int storeAsRallyPoint, UnitMatchSpeedEnum speedMatching);

            BOOLEnum commandUnitsToLocation(int tribeID, uint destinationX, uint destinationY, bool matchUnitSpeeds);

            void computeTribePercentages(int tribeID);

            void updateTribeUnitAssignments();

            void spawnQueuedReinforcementWaves();

            BOOLEnum giveTribeAnInstruction(
                int tribeID, UnitInstructionType unitInstructionType, int id__x__tile, int unitUID__Y, int param_5);

            void moveTribeToNearbyClearTile(int tribeID);

            void moveTribeToIndexedNearbyTile(int tribeID);

            void updateTribeCombatStanceBehavior(int tribeID);

            void processDeerMoving(int tribeID);

            void updateLionWolfTribeBehavior(int tribeID);

            void updateRabbitTribeBehavior(int tribeID);

            void updateCamelTribeBehavior(int tribeID);

            void updateTribes();
        };

        static_assert_cpp98_obj(!OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(TribesState) == 1029072, TribesState);

#pragma pack(pop)

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
