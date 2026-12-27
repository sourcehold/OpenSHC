#include "../BuildingsState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Buildings/Enums/GiveBackResourceSource.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00421D80
        // FUNCTION: STRONGHOLDCRUSADER 0x00421D70
        void BuildingsState::giveBackResourceForDestroyedBuilding(
            int buildingIDORIfNegResourceType, int playerID, int returnPercentage)
        {
            // Matching note: each branch makes its own pitch and gold calls, as the original only shares that tail
            // from the pitch call on (with one shared tail our compiler cross-jumps from the stone call). In the
            // building branch the type is read from the field at every use: the compiler keeps one value for the
            // five cost rows and reads the field again through its kept address for the siege call, as the original
            // does. The five shares are declared in the cost row's order, which is the order the original computes
            // them in.
            if (returnPercentage == 0) {
                return;
            }
            int percentage = returnPercentage;
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                percentage = DBRF_SIEGE_THAT_PERCENTAGE;
            }

            if (buildingIDORIfNegResourceType == Enums::GBRS_WALL_STONE) {
                // erased wall tiles
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    ++DAT_GameState.playerDataArray[playerID].startResources[OpenSHC::Game::Resources::RT_STONE];
                    return;
                }
                DAT_GameState.playerDataArray[playerID].stoneGainedFraction
                    += percentage * DBRF_WALL_STONE_QUARTERS / 100;
                int const stone = DAT_GameState.playerDataArray[playerID].stoneGainedFraction / 4;
                DAT_GameState.playerDataArray[playerID].stoneGainedFraction -= stone * 4;
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_STONE, stone)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                return;
            }
            if (buildingIDORIfNegResourceType == Enums::GBRS_WOOD) {
                DAT_GameState.playerDataArray[playerID].woodGainedFraction += percentage * DBRF_WOOD_QUARTERS / 100;
                int const wood = DAT_GameState.playerDataArray[playerID].woodGainedFraction / 4;
                DAT_GameState.playerDataArray[playerID].woodGainedFraction -= wood * 4;
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_WOOD, wood)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                return;
            }

            // the tower mangonel's and tower ballista's prices are kept in the cost rows of the tower 1 and 2 ruins
            if (buildingIDORIfNegResourceType == Enums::GBRS_TOWER_MANGONEL) {
                int const wood = DAT_BuildingsState.buildingCosts[BT_TOWER1_DESTROYED].requiredWood * percentage / 100;
                int const stone
                    = DAT_BuildingsState.buildingCosts[BT_TOWER1_DESTROYED].requiredStone_0x4 * percentage / 100;
                int const iron
                    = DAT_BuildingsState.buildingCosts[BT_TOWER1_DESTROYED].requiredIron_0x8 * percentage / 100;
                int const pitch
                    = DAT_BuildingsState.buildingCosts[BT_TOWER1_DESTROYED].requiredPitch_0xc * percentage / 100;
                int const gold = DAT_BuildingsState.buildingCosts[BT_TOWER1_DESTROYED].requiredGold * percentage / 100;
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_WOOD, wood)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_STONE, stone)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_IRON, iron)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_PITCH, pitch)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_GOLD, gold)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
            } else if (buildingIDORIfNegResourceType == Enums::GBRS_TOWER_BALLISTA) {
                int const wood = DAT_BuildingsState.buildingCosts[BT_TOWER2_DESTROYED].requiredWood * percentage / 100;
                int const stone
                    = DAT_BuildingsState.buildingCosts[BT_TOWER2_DESTROYED].requiredStone_0x4 * percentage / 100;
                int const iron
                    = DAT_BuildingsState.buildingCosts[BT_TOWER2_DESTROYED].requiredIron_0x8 * percentage / 100;
                int const pitch
                    = DAT_BuildingsState.buildingCosts[BT_TOWER2_DESTROYED].requiredPitch_0xc * percentage / 100;
                int const gold = DAT_BuildingsState.buildingCosts[BT_TOWER2_DESTROYED].requiredGold * percentage / 100;
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_WOOD, wood)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_STONE, stone)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_IRON, iron)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_PITCH, pitch)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_GOLD, gold)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
            } else {
                int const wood
                    = DAT_BuildingsState.buildingCosts[this->buildings[buildingIDORIfNegResourceType].buildingType]
                          .requiredWood
                    * percentage / 100;
                int const stone
                    = DAT_BuildingsState.buildingCosts[this->buildings[buildingIDORIfNegResourceType].buildingType]
                          .requiredStone_0x4
                    * percentage / 100;
                int const iron
                    = DAT_BuildingsState.buildingCosts[this->buildings[buildingIDORIfNegResourceType].buildingType]
                          .requiredIron_0x8
                    * percentage / 100;
                int const pitch
                    = DAT_BuildingsState.buildingCosts[this->buildings[buildingIDORIfNegResourceType].buildingType]
                          .requiredPitch_0xc
                    * percentage / 100;
                int const gold
                    = DAT_BuildingsState.buildingCosts[this->buildings[buildingIDORIfNegResourceType].buildingType]
                          .requiredGold
                    * percentage / 100;
                // The siege mode adjusts copies, which the original stores before testing the mode
                int siegeStone;
                int siegeGold;
                // match-driven: identical arms of an arbitrary test, so that wood outranks stone for a register
                if (wood == 0) {
                    siegeStone = stone;
                    siegeGold = gold;
                } else {
                    siegeStone = stone;
                    siegeGold = gold;
                }
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    this->resourceGainForKillingPitAndPitchDitch(
                        (BuildingType)this->buildings[buildingIDORIfNegResourceType].buildingType, &siegeStone,
                        &siegeGold);
                    DAT_GameState.playerDataArray[playerID].startResources[OpenSHC::Game::Resources::RT_STONE]
                        += siegeStone;
                    DAT_GameState.playerDataArray[playerID].startResources[OpenSHC::Game::Resources::RT_GOLD]
                        += siegeGold;
                    return;
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_WOOD, wood)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_STONE, stone)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_IRON, iron)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_PITCH, pitch)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
                if (!DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_GOLD, gold)) {
                    DAT_GameState.playSFXNoSpaceInTheStockPile(playerID);
                }
            }
        }

    }
}
}
