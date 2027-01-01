/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/AI/AICState.hpp'
*/

#pragma once

#include "OpenSHC/AI/AIC/AICSpecification.hpp"
#include "OpenSHC/AI/AINervousDestroyBuildingCategory.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"
#include "OpenSHC/AI/AIVUnitType.hpp"
#include "OpenSHC/AI/TileDistancePair.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AINervousDestroyBuildingCategory;
    using OpenSHC::AI::AIUnitBehaviourType;
    using OpenSHC::AI::AIVUnitType;
    using OpenSHC::AI::TileDistancePair;
    using OpenSHC::AI::AIC::AICSpecification;
    using OpenSHC::Game::Resources::ResourceType;
    using OpenSHC::Map::MappersEnum;
    using OpenSHC::Map::Units::UnitType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x00006D90
    class AICState {
    public:
        AICSpecification aics[20]; // 0x00000000 length: 13520
        int aiBorderTilesIndex; // 0x000034D0 length: 4
        TileDistancePair aiBorderTiles[1000]; // 0x000034D4 length: 8000
#ifdef OPENSHC_EXTREME
        byte unused01[500]; // 0x00005414 length: 500
        char* extremeTrailCsv; // 0x00005608 length: 4
        int extremeTrailCsvSize; // 0x0000560C length: 4
        int extremeTrailCsvPosition; // 0x00005610 length: 4
#else
        byte unused01[512]; // 0x00005414 length: 512
#endif
        short tribeIDArray[1000]; // 0x00005614 length: 2000
        int tribeUIDArray[1000]; // 0x00005DE4 length: 4000
        undefined4 aiTauntResponseTimeWindow; // 0x00006D84 length: 4
        byte unused02[8]; // 0x00006D88 length: 8

    private:
        AICState(AICState const&);
        void operator=(AICState const&);

    public:
        ~AICState();

        AICState();

#ifdef OPENSHC_EXTREME
        char* readExtremeTrailCsvField();

        int readExtremeTrailCsvNumber();

        int readExtremeTrailCsvAIType();

#endif
        void wipeAICMemory();

        void setAICParametersRat(int aicID);

        void setAICParametersSnake(int param_1);

        void setAICParametersPig(int param_1);

        void setAICParametersWolf(int param_1);

        void setAICParametersSaladin(int param_1);

        void setAICParametersCaliph(int param_1);

        void setAICParametersSultan(int param_1);

        void setAICParametersRichard(int param_1);

        void setAICParametersFrederick(int param_1);

        void setAICParametersPhilipp(int param_1);

        void setAICParametersWazir(int param_1);

        void setAICParametersEmir(int param_1);

        void setAICParametersNizar(int param_1);

        void setAICParametersSheriff(int param_1);

        void setAICParametersMarshal(int param_1);

        void setAICParametersAbbot(int param_1);

        void clearAIDataOfNonAIPlayers();

        void setTargetForTribeBasedOnTargetChoiceLogic(int owner, int tribe);

        void aiUpdateTaxesAndRations(int playerID);

        void setFoodBuyPlan(int playerID);

        int getAIBuildInterval(int playerID);

        int getResourceRebuildDelay(int param_1);

        int aiFarmChoice(int playerID);

        int setNextFarmTypeToBuild(int playerID);

        BOOLEnum aiShouldBuildFarm(int playerID);

        BOOLEnum aiShouldBuildWoodcutter(int playerID);

        BOOLEnum aiShouldBuildQuarry(int playerID);

        BOOLEnum aiRequiresExtraOxtethers(int playerID);

        BOOLEnum aiShouldBuildIronMine(int playerID);

        BOOLEnum aiShouldBuildPitchrig(int playerID);

        BOOLEnum shouldNotBeBuildingHovel(int playerID, MappersEnum mapper);

        BOOLEnum shouldWaitWithBuildingNegativeFearFactor(int param_1, MappersEnum param_2);

        BOOLEnum shouldWaitWithBuildingAPositiveFearFactor(int playerID, MappersEnum mapper);

        BOOLEnum destroyHouse(int playerID);

        BOOLEnum tryDestroyWoodcutterHut(int playerID);

        BOOLEnum destroyBuildingIfNoWorker(int buildingID);

        BOOLEnum shouldNotBuildMarketArmoryGranaryBarracksMercenarypost(int playerID, MappersEnum mapper);

        void planToBuyWhenLowOnResourceAndSnoozeBuildings(int playerID);

        void setupWorkshopProductionType(int playerID, int buildingID);

        void sellGoods(int playerID, ResourceType resourceType, int amount);

        BOOLEnum buyGoods(int playerID, ResourceType resourceType, int amount);

        AIUnitBehaviourType randomlySelectAttackUnitTypeToRecruit(int playerID);

        UnitType getUnitTypeForUnitBehaviourType(int playerID, AIUnitBehaviourType unitBehaviourType);

        AIVUnitType getUnitTypeIndexForUnitID(int unitID, int allowSlaveSlotForRanged);

        void generateSiegeCreationInformation(int playerID, int buildingID, int unitID);

        void aiRecruitEngineers(int playerID);

        int assignRequiredIdleEngineersToNewTribe(int playerID, int count);

        int addEngineersToSelection(int playerID, int unitCount);

        void gatherSortieRangedUnitsIntoTribe(int playerID);

        void syncBehaviourType7UnitTribes(int param_1);

        void aiAddUnitToMoatDiggerTribe(int unitID);

        BOOLEnum unitIDIsRangedOrArmored(int unitID);

        int createTribeForUnitType(int playerID, int unitSelectionTypeIndex);

        int smallestTribeOfUnitType(int playerID, AIVUnitType aivUnitType);

        int getSmallestPatrolTribe(int playerID, int tribeCount);

        int getRaidTribeForUnit(int playerID, int unitID);

        int addUnitToSmallestBehaviourTypeTribe(
            undefined4 playerID, undefined4 param_2, undefined4 aiUnitBehaviourType);

        int checksAndGenerateAITribesForPlayerIfNotExisting(int playerID, int maxAmount, BOOLEnum checkOnly);

        BOOLEnum checkTribeActivityPercentages(int tribeID, BOOLEnum ignoreShooting, BOOLEnum includeMoving);

        void sendUnitsToKeep(int tribeID, int playerID);

        void sendUnitsToCampfire(int tribeID, int playerID);

        void digNearestMoat(int playerID);

        BOOLEnum canNavigateUnitsFromTileToTargetTile(int tribeID, int tile);

        void recruitHarrassingSiegeEngines(int playerID);

        void aiRecruitSortieRangedUnits(int playerID);

        void aiRecruitSortieMeleeUnits(int playerID);

        void commandSortieRangedTribe(int playerID);

        void giveMoveCommandToSortieUnits(int playerID);

        void addBuildingToTargetableBuildings(int buildingID);

        int selectBuildingFromAListOfBuildingTypes(int playerID);

        int chooseRandomBuildingIDFromPlayersArrayOfBuildings(int playerID);

        int getTargetableBuildingForPlayerID(int playerID, int patrolGroupIndex);

        int selectRandomBuildingIDFromListOfBuildingTypes(int playerID, undefined4 raidTribeIndex);

        BOOLEnum aiShouldAttackOrWaitForTeamCoordination(int playerID);

        void setCurrentAttackStrength(int playerID);

        void setCurrentAttackRaidParameter(int playerID);

        void setAttackPrimeInfo(int playerID, int attackedPlayerID);

        void recomputeAIPathCostToAttackedKeep(int playerID, int useBorderDistance);

        void recomputeAttackAIZone();

        void recomputeAIZonerLayer();

        void computeEnemyKeepApproachTile(int playerID);

        void setNextMoveLocationForUnits(int playerID);

        void removeOrganismsAndSetMoveDestinationPairs(int playerID);

        void aiRetreatUnits(int playerID);

        void sendUnitsToPlayerIDsKeepIfPossible(int playerID1, int playerID2);

        void clearRallyFlagOnAllAIAttackTribes(int param_1);

        void moveAttackTribesToLocations(int playerID);

        void findAttackTribePositionAndPathToDefenses(int playerID);

        void retreatAttackTribesToDefensePoint(int param_1);

        void giveMoveCommandToAttackTribes(int playerID);

        BOOLEnum aiChoiceAttForceRallyPercentage(int param_1);

        BOOLEnum percentageNonMovingTribesGTEAICSpecified(int playerID);

        BOOLEnum processAttForceRallyPercentage(int playerID);

        void useAITribe_0x12_toPlaceSiegeTentsAndAssignEngineers(int playerID);

        void useAITribe_0xe_toPlaceTunnels(int playerID);

        void aiCommandTribe13DefensiveWave(int param_1);

        void aiCommandTribe12AggressiveApproach(int param_1);

        void setTribe0xCtoAggressiveAndAttack(int playerID);

        void aiCommandTribe11StandGroundToGate(int playerID);

        void sendAITribe_0xf_toAttackPatrol(int playerID);

        void setTribe0x11ToAggressiveAndAttackIfConditionMet(int param_1);

        void setEightTribe0xc0TribesToAggressiveAndAttack(int playerID);

        void aiCommandWallAssaultTribes(int param_1);

        void setTribe0xbToAggressiveAndAttack(int playerID);

        void sendTribeToAttack(int playerID);

        void commandFourTribesToMove(int playerID);

        void clearOutdatedAITribes(int playerID);

        BOOLEnum assignBuildingAttackTargetToTribe(int tribeIndex, int tribeType);

        void addRallyPointForTribe(int tribeID);

        void disbandAIPlayerSiegeUnits(int playerID);

        int countSiegeEngineUnits(int playerID);

        void aiCommandSiegeEngineTribes(int playerID);

        BOOLEnum yieldCowThrow(int playerID);

        BOOLEnum hasNoTroopsOrAllAreDiggers(int playerID);

        BOOLEnum hasNotEnoughSupplies(int playerID);

        void setAttackCoordinationLevel(int playerID);

        BOOLEnum teamIsWeakRelativeToEnemy(int playerID, BOOLEnum alreadyNervous);

        void destroyAnyBuildingInCategory(int playerID, AINervousDestroyBuildingCategory buildingCategory);

        BOOLEnum isResourceLargerOrEqualThanMinimumGoodsRequiredAfterTrade(
            int playerID, ResourceType resourceType, int buffer);

        BOOLEnum aiOfTypeInCurrentGame(int param_1);

        void shareGoldAmongTeamMembers(int playerID, int gold);

        void playTauntToAttackedPlayerBikFromPlayer(int playerID);

        void playAnger1BikFromPlayer(int playerID);

        void playPlayerKilledBiksFromKilledAndKillerPlayer(int killerPlayerID, int killedPlayerID);

        void playGoodsRequestBikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playThanksBikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playNervous2BikFromPlayer(int playerID);

        void playGoodsNotSentBikFromPlayer(int playerID);

        void playGoodsSentBikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playAnger2BikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playVictory2BikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playNervous1BikFromPlayer(int playerID);

        void playRequestHelpBikFromPlayer(int playerID);

        void playWillNotHelp1BikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playWillNotHelp2BikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playWillHelpBikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playWillNotAttack1BikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playWillNotAttack2BikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playWillAttackBikFromPlayerToPlayer(int playerID, int targetPlayerID);

        void playJokeBikFromAIToHuman(int playerID, int aiType);

        void playFriendlyVictoryBikFromPlayer(int playerID);

        void playTeamWinningBikFromPlayer(int playerID);

        void playNoHelpBikFromPlayer(int playerID);

        void setTriggerForAITauntResponse();

        void sendAITauntResponse();

        int getCurrentDesiredAttackRaidUnitCount(int aiType, int playerID);

        void renderDebugDataAiInfo(int x, int y, int width, int height);

        void setInitialAIC();

#ifdef OPENSHC_EXTREME
        void loadExtremeTrailCsv();
#endif

        void aiRegisterTribeAndAssignTarget(int tribeID, int tribeUID);

        void decideOnTribeAttackLocation(uint tribeID_OR_moatWasHit);

        void sellExcessGoods(int param_1);

        void requestGoods(int playerID, ResourceType resourceType, int amount);

        void aiCreateSiegeUnits(int playerID);

        void aiRecruitEngineerForOilDuty(int playerID);

        void assignUnitToATribe(int unitID);

        void addUnitToSmallestPatrolTribe(int unitID);

        void aiAssignUnitToRaidTribe(int unitID);

        void addUnitToItsTribe(int unitID, int aiUnitBehaviourType);

        void ifHasTribe0SendUnitsToKeep(int playerID);

        void sendTribeAtOffset1ToCampfire(int playerID);

        void aiGiveOuterPatrolCommand(int playerID);

        void aiGiveRaidInstructions(int playerID);

        void sendTribeToAIVLocationSlot(int tribeID, AIVUnitType aivUnitType, int slotIndex);

        void computeAttackPossibilities(int playerID);

        void moveAttackingUnitsToNextRallyPoint(int playerID);

        BOOLEnum sendUnitsToAttackBreachedCastle(int attackingPlayerIndex);

        void updateAIStrengthState(int playerID, bool isMonthlyUpdate);

        void computeNervousness(int playerID);

        BOOLEnum determineAIPlayerHelp(int playerID, int requestedByPlayerID);

        BOOLEnum determineAIPlayerAttackRequestResponse(
            int playerID, undefined4 targetPlayerID, int requestedByPlayerID);

        void makeOutpostTribesAttack();

        void buyRequiredGoods(int param_1);

        void aiRecruitUnits(int playerID);

        void aiAssignMoatDiggers(int playerID);

        void addEngineersToTribe(int playerID);

        void aiReassignTunnelersToTribe(int param_1);

        void sendRangedUnitTribesToAIVSlotsOrKeepIfNervous(int playerID);

        void sendCertainUnitTribesToAIVSlotsOrKeepIfNervousAndNotEnclosed(int playerID);

        void sendWallPatrolUnitTribesToAIVLocations(int playerID);

        void sendOilMenForOilPickupOrToAIVLocations(int playerID);

        void abortAttackAndGoIdle(int playerID);

        void recreateEngineersTribe(int playerID);

        void selectAttackTarget(int playerID);

        void aiBuyAndSellGoods(int playerID);

        void updateTribeLocations(int playerID);

        void updateAIPlayerState(int playerID);

        void updateAIBehaviour();

        BOOLEnum shouldNotBeBuildingGranary(int playerID, MappersEnum param_2);

        BOOLEnum shouldNotBeBuildingArmoury(int playerID, MappersEnum param_2);

        BOOLEnum shouldNotBuildKillingPits(int playerID, MappersEnum commandBuildingType);

        BOOLEnum mapperIsWoodCuttersHutWhileNoWoodAvailable(undefined4 playerID, MappersEnum param_2);
    };

    static_assert_cpp98_obj(sizeof(AICState) == 28048, AICState);

#pragma pack(pop)

} // namespace AI
} // namespace OpenSHC
