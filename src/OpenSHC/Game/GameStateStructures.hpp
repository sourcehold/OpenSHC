/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/GameStateStructures.hpp'
*/

#pragma once

#include "OpenSHC/Game/Player/PlayerData.hpp"
#include "OpenSHC/Game/Player/PlayerDataBuildingCategoryEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/State/MapAndTimeState.hpp"
#include "OpenSHC/Game/State/UnitSelectionHotKeyEntry.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Game {

    using OpenSHC::Game::Player::PlayerData;
    using OpenSHC::Game::Player::PlayerDataBuildingCategoryEnum;
    using OpenSHC::Game::Resources::ResourceType;
    using OpenSHC::Game::State::MapAndTimeState;
    using OpenSHC::Game::State::UnitSelectionHotKeyEntry;
    using OpenSHC::IO::PackagedFileMagicNum;
    using OpenSHC::Map::MappersEnum;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x00093BF4 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
    // limit's too
    class GameStateStructures {
    public:
        UnitSelectionHotKeyEntry hotkeyTribes[10]; // 0x00000000 length: 200000
        PlayerData playerDataArray[9]; // 0x00030D40 length: 133524
        MapAndTimeState mapAndTime; // 0x000516D4 length: 262608
        int gameTicksLoadBalancer; // 0x000918A4 length: 4
        short first500BuildingsPerPlayer[9][500]; // 0x000918A8 length: 9000
        int first500BuildingsCurrentIndexCounter[9]; // 0x00093BD0 length: 36

    private:
        GameStateStructures(GameStateStructures const&);
        void operator=(GameStateStructures const&);

    public:
        GameStateStructures();
        ~GameStateStructures();

        BOOLEnum isSameTeam(int playerID1, int playerID2);

        void clearMapAndTimeAndPlayerData();

        void clearCurrentResourcesAndStrongWalls();

        void resetVariousCountsAndStatisticsAndStartGoodsAndResources();

        void resetCountsAndStatistics();

        BOOLEnum isNonHumanPlayer(int param_1);

        void processUnitLossStatistic(int playerID, int unitID);

        void setLastEncounteredTroopUnit(int playerID, int unitID);

        void updateDateAndTime(BOOLEnum startOfWeekAsCurrentTickIs0, int currentTick);

        void setMonthAndYear(int month, int year);

        void clearSignpostData();

        void computeSignPostEntryData();

        void nof_fpoints_locationFinder();

        void calculateAttackVectorsToCampFireOfPlayer(int playerID);

        int countActiveSignposts();

        BOOLEnum hasAnySignpost();

        int pickRandomAccessibleSignpostEntry();

        void clearDataAndSignpostDataIfNecessary();

        void addSignpostToBuildingEntryData(int buildingID);

        void computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
            uint buildingID, int playerID, PlayerDataBuildingCategoryEnum category);

        void validateBuildingCategoryReference(int playerID, int param_2);

        BOOLEnum checkKeepEnclosed(int playerID);

        BOOLEnum canNavigateFromKeepToKeep(int playerID1, int playerID2);

        BOOLEnum canUnitsNavigateFromKeepToKeep(int playerID, int targetPlayerID);

        BOOLEnum unitsCanMoveFromKeepOfPlayerToAnotherArea(int playerID);

        BOOLEnum canKeepReachSignpostZone(int playerID, int param_2, int param_3);

        BOOLEnum canKeepReachSignpostZoneViaPathfinder(int param_1, int param_2, int param_3);

        void updatePrimaryBuildingPlayerDataReferences(uint buildingID);

        void changePlayerOwnership(int fromPlayer, int toPlayer);

        void swapOwnership(int playerID_1, int playerID_2);

        void destroyPlayerCompletely(int playerID);

        BOOLEnum checkRequiredResourcesForBuildingOrPlanToBuy(
            MappersEnum commandBuildingType, int playerID, BOOLEnum playResourceLackMsgUnk);

        int getWallTilesThatCanBeBuilt(int playerID, int wallMaterial);

        void showPopAndGoldPopup();

        void createStatsPopUpEntities();

        void displayPlayerTradeVisualEffect(int playerID, int param_2, int amount, undefined4 resourceType);

        void spawnChicken();

        void spawnMotherOrChild();

        BOOLEnum playerHasACampground(int playerID);

        int moveUnitAroundCampfire(int unitID, int availablePeasants);

        void activateTraderState();

        void resetTraderState();

        int findNextPlayerWithMarketplace(int param_1);

        BOOLEnum isResourceTypeTradeable(ResourceType resourceType);

        BOOLEnum anyGoodsAreAllowedForSale();

        int getNextGoodFilteringUnallowed(ResourceType param_1);

        int getPreviousGoodsFilteringUnallowed(ResourceType param_1);

        int getBatchBuyPrice(undefined4 playerID, int resourceType);

        int getBuyPrice(undefined4 playerID, int resourceType, int amount);

        int getBuyPriceForOneUnit(int param_1);

        int getSalePriceOfGood(ResourceType param_1);

        int getSellPrice(int playerID, int resourceType, int amount);

        int getSellResourceAmount(int playerID, int resourceType);

        void setVariousGameStateToInitialValues();

        void processPeasantsForBuildings();

        void updateFoodTypesInStockForAllPlayers();

        void processFoodConsumption();

        void updateAleRate();

        int computeAleCoverage(int playerID);

        void updateCrowding();

        void updateFearFactorProductivity();

        void recomputeReligionBonuses();

        int calculateTaxIncomeForPlayer(int playerIndex, int taxStep, int currentPeasants);

        int calculateTaxBribeExpenseForPlayer(int playerIndex, int taxStep, int currentPopulation);

        int getNumberToDisplayPlayerTaxIncome(int playerIndex, int taxStep, int currentPopulation);

        int getNumberToDisplayBribeIncome(int playerIndex, int taxStep, int currentPopulation);

        void despawnPeasantOrWorker(int playerID);

        void spawnDrunkard(int param_1);

        int singlePlayerHasKeepAndGranaryCheck();

        void resetTeams();

        BOOLEnum getTeamsDifferent(int firstPlayerId, int secondPlayerId);

        int findAITeamMate(int playerID1);

        uint getEnemyPlayerMaskForUnit(int unitID);

        BOOLEnum areActivePlayersMostlySameTeam();

        void recountStablesAndHorses();

        int takeHorseFromStableForUnit(int playerID, int unitID);

        void spawnPoisonCloudsAroundBuilding(int buildingID);

        void playSFXNoSpaceInTheStockPile(int playerID);

        void clearTribeHotKey(int hotkeyID);

        void fillWith0xFF();

        void assignSelectionToKey(int number, int tribeID);

        void computeArmySizeLimit();

        void handleActivateTacticalPowers(int param_1, int powerType, int param_3);

        void renderDebugDataCurrentPlayerData(int x, int y, int width, int height);

        void addBuildingInRegistry(int buildingID);

        void resetBuildingsCurrentIndexCounter();

        int selectARandomBuildingOwnedByPlayer(int playerID);

        void validateBuildingCategoryReferencesForAllPlayers();

        void computePopulationStatistics();

        void resetGameStateForNewMap();

        void initializeGameStateAfterMapLoad();

        void switchPlayerOwnership(int playerID);

        void processPeasantSpawnAndDespawnCycle();

        void updateTrader();

        int getSalesPrice(int playerID, int resourceType);

        void updatePopularity();

        void updateTaxing();

        void spawnPoisonCloudsAtRandomStorageOrArmyBuilding(int playerID, int count);

        void migrateGameStateForMapVersion(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion);

        void processSingleTimeTick();

        void processGameTick();
    };

    static_assert_cpp98_obj(
        !OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(GameStateStructures) == 605172, GameStateStructures);

#pragma pack(pop)

} // namespace Game
} // namespace OpenSHC
