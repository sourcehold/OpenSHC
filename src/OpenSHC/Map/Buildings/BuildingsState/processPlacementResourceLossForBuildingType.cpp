#include "../BuildingsState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Game::GameMode;
        using OpenSHC::Game::GameMode2;
        using OpenSHC::Game::Resources::ResourceType;
        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041BFE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0041BFD0
        void BuildingsState::processPlacementResourceLossForBuildingType(
            int playerID, BuildingType buildingType, BOOLEnum dryRun)
        {
            if (DAT_GameCore.solitaryAllBuildingsAreFree || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR) {
                return;
            }
            // Keeps are free in solitary mode
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                && (buildingType == BT_MANORHOUSE || buildingType == BT_STONEKEEP || buildingType == BT_STRONGHOLD
                    || buildingType == BT_KEEPFOUR || buildingType == BT_KEEPFIVE)) {
                return;
            }
            // A woodcutter's hut is free if the player cannot afford one
            if (this->hasLessWoodThanTheCostOfAWoodcuttersHutAndNoWoodcutters(playerID, buildingType)) {
                return;
            }

            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                if (buildingType == BT_PITCHDITCH) {
                    return;
                }
            } else if (buildingType == BT_PITCHDITCH) {
                // Only one in PDPC_TILES_PER_PITCH pitch ditch tiles costs pitch
                if (DAT_GameState.playerDataArray[playerID].pitchDitchCounterTo4 == 0) {
                    this->processResourceLoss(playerID, OpenSHC::Game::Resources::RT_PITCH, 1, dryRun);
                    if (dryRun != 0) {
                        return;
                    }
                    DAT_GameState.playerDataArray[playerID].pitchDitchCounterTo4 = 1;
                    return;
                }
                if (dryRun != 0) {
                    return;
                }
                ++DAT_GameState.playerDataArray[playerID].pitchDitchCounterTo4;
                if (DAT_GameState.playerDataArray[playerID].pitchDitchCounterTo4 == PDPC_TILES_PER_PITCH) {
                    DAT_GameState.playerDataArray[playerID].pitchDitchCounterTo4 = 0;
                }
                return;
            }

            // fixme: placeBuilding also calls this for the ruin a collapsing tower leaves. The rows of
            // fixme: BT_TOWER1_DESTROYED and BT_TOWER2_DESTROYED hold the tower mangonel's and tower ballista's price,
            // fixme: so the owner of a destroyed lookout or perimeter tower pays 50 gold for its ruin.
            int const wood = DAT_BuildingsState.buildingCosts[buildingType].requiredWood;
            int stone = DAT_BuildingsState.buildingCosts[buildingType].requiredStone_0x4;
            int iron = DAT_BuildingsState.buildingCosts[buildingType].requiredIron_0x8;
            int pitch = DAT_BuildingsState.buildingCosts[buildingType].requiredPitch_0xc;
            int gold = DAT_BuildingsState.buildingCosts[buildingType].requiredGold;
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                iron = 0;
                pitch = 0;
                this->resourceGainForKillingPitAndPitchDitch(buildingType, &stone, &gold);
            } else if (wood != 0) {
                this->processResourceLoss(playerID, OpenSHC::Game::Resources::RT_WOOD, wood, dryRun);
            }
            if (stone != 0) {
                this->processResourceLoss(playerID, OpenSHC::Game::Resources::RT_STONE, stone, dryRun);
            }
            if (iron != 0) {
                this->processResourceLoss(playerID, OpenSHC::Game::Resources::RT_IRON, iron, dryRun);
            }
            if (pitch != 0) {
                this->processResourceLoss(playerID, OpenSHC::Game::Resources::RT_PITCH, pitch, dryRun);
            }
            if (gold != 0) {
                this->processResourceLoss(playerID, OpenSHC::Game::Resources::RT_GOLD, gold, dryRun);
            }
        }

    }
}
}
