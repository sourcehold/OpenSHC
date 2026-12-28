#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/AI/AIV/AIVSpec.hpp"
#include "OpenSHC/Map/ClimbData.hpp"
#include "OpenSHC/Map/Entities/Entity.hpp"
#include "OpenSHC/Map/Moat.hpp"
#include "OpenSHC/Map/PitchDitch.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048CDA0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048CC90
    void GameSynchronyState::recomputeHashesAndSendResync(int dontSendSyncCommand)
    {
        if (this->DAT_GameHalted) {
            return;
        }
        if (this->DAT_HashCountdown) {
            this->DAT_HashCountdown--;
            return;
        }
        this->HASH_HashTotal[this->currentPlayerSlotID] = 0;
        this->DAT_PlayerMatchTimes[this->currentPlayerSlotID] = DAT_GameCore.mapTimeInTicks;
        // one hash variable for the whole function keeps each sum right after its call
        uint hash;
        int subTotal = 0;
        for (int unit = 0; unit < countof(DAT_UnitsState.units); unit = unit + 1) {
            // two fields are left out of the hash
            int const saved41c = DAT_UnitsState.units[unit].ropeDrawX;
            int const saved420 = DAT_UnitsState.units[unit].ropeDrawY;
            DAT_UnitsState.units[unit].ropeDrawY = 0;
            DAT_UnitsState.units[unit].ropeDrawX = 0;
            hash = DAT_DirectionAlgorithmState.computeHash(1028, (int*)&DAT_UnitsState.units[unit].logicalState);
            hash += DAT_UnitsState.units[unit].animationLeapTicksTotal + DAT_UnitsState.units[unit].animationSpeed
                + DAT_UnitsState.units[unit].animationTicker;
            subTotal += hash;
            this->HASH_Units[this->currentPlayerSlotID][unit] = hash;
            DAT_UnitsState.units[unit].ropeDrawX = saved41c;
            DAT_UnitsState.units[unit].ropeDrawY = saved420;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[0] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        for (int building = 0; building < countof(DAT_BuildingsState.buildings); building = building + 1) {
            int const wheatFieldIndexToGrow = DAT_BuildingsState.buildings[building].wheatFieldIndexToGrow;
            DAT_BuildingsState.buildings[building].wheatFieldIndexToGrow = 0;
            hash = DAT_DirectionAlgorithmState.computeHash(
                604, (int*)&DAT_BuildingsState.buildings[building].logicalState);
            hash += DAT_BuildingsState.buildings[building].animationIndex;
            hash += DAT_BuildingsState.buildings[building].extraAnimationFrame3
                + DAT_BuildingsState.buildings[building].extraAnimationFrame2
                + DAT_BuildingsState.buildings[building].extraAnimationFrame1
                + DAT_BuildingsState.buildings[building].stateAnimationFrame
                + DAT_BuildingsState.buildings[building].animAdvanceThrottle;
            DAT_BuildingsState.buildings[building].wheatFieldIndexToGrow = wheatFieldIndexToGrow;
            subTotal += hash;
            this->HASH_Buildings[this->currentPlayerSlotID][building] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[1] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        for (int tree = 0; tree < countof(DAT_LandscapeState.trees); tree = tree + 1) {
            hash = DAT_DirectionAlgorithmState.computeHash(88, (int*)&DAT_LandscapeState.trees[tree].state);
            subTotal += hash;
            this->HASH_Trees[this->currentPlayerSlotID][tree] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[2] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        for (int tribe = 0; tribe < countof(DAT_TribesState.tribes); tribe = tribe + 1) {
            hash = DAT_DirectionAlgorithmState.computeHash(
                sizeof(DAT_TribesState.tribes[tribe]) - offsetof(Map::Units::Tribe, owner),
                &DAT_TribesState.tribes[tribe].owner);
            subTotal += hash;
            this->HASH_Tribes[this->currentPlayerSlotID][tribe] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[3] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        for (int player = 0; player < 9; player = player + 1) {
            // four countdowns and the ignition time are left out of the hash
            int const countdown3 = DAT_GameState.playerDataArray[player].anger2BikCooldown;
            int const countdown4 = DAT_GameState.playerDataArray[player].victory2BikCooldown;
            int const countdown5 = DAT_GameState.playerDataArray[player].nervous1BikCooldown;
            int const countdown6 = DAT_GameState.playerDataArray[player].requestHelpBikCooldown;
            int const ignitionTime = DAT_GameState.playerDataArray[player].ignitionTime;
            DAT_GameState.playerDataArray[player].ignitionTime = 0;
            DAT_GameState.playerDataArray[player].requestHelpBikCooldown = 0;
            DAT_GameState.playerDataArray[player].nervous1BikCooldown = 0;
            DAT_GameState.playerDataArray[player].victory2BikCooldown = 0;
            DAT_GameState.playerDataArray[player].anger2BikCooldown = 0;
            hash = DAT_DirectionAlgorithmState.computeHash(
                sizeof(DAT_GameState.playerDataArray[player]) - offsetof(Game::Player::PlayerData, padding_0x58),
                (int*)DAT_GameState.playerDataArray[player].padding_0x58);
            subTotal += hash;
            this->HASH_PlayerDatas[this->currentPlayerSlotID][player] = hash;
            DAT_GameState.playerDataArray[player].anger2BikCooldown = countdown3;
            DAT_GameState.playerDataArray[player].victory2BikCooldown = countdown4;
            DAT_GameState.playerDataArray[player].nervous1BikCooldown = countdown5;
            DAT_GameState.playerDataArray[player].requestHelpBikCooldown = countdown6;
            DAT_GameState.playerDataArray[player].ignitionTime = ignitionTime;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[4] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        int section;
        for (section = 0; section < OPENSHC_MAP_AND_TIME_SYNC_PARTS; section = section + 1) {
            hash = DAT_DirectionAlgorithmState.computeHash(OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES,
                (int*)((int)&DAT_GameState.mapAndTime.syncedStateBase
                    + section * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES));
            subTotal += hash;
            this->HASH_Section1023[this->currentPlayerSlotID][section] = hash;
        }
        // the bytes behind the last block, 16 with the original's unit limit
        hash = DAT_DirectionAlgorithmState.computeHash(OPENSHC_MAP_AND_TIME_SYNC_LAST_PART_BYTES,
            (int*)((int)&DAT_GameState.mapAndTime.syncedStateBase + section * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES));
        subTotal += hash;
        this->HASH_Section1023[this->currentPlayerSlotID][section] = hash;
        hash = DAT_DirectionAlgorithmState.computeHash(816, (int*)&DAT_AIVState.mapExtraInfo.totalWoodAvailable);
        subTotal += hash;
        this->HASH_Section1023[this->currentPlayerSlotID][OPENSHC_MAP_AND_TIME_SYNC_PARTS + 1] = hash;
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[5] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        // every tile layer is hashed in blocks of 0x9d0 bytes
        for (int row = 0; row < 128; row = row + 1) {
            hash = DAT_DirectionAlgorithmState.computeHash(2512, DAT_TileMapState.LogicLayer + row * 628);
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0].componentArray[row] = hash;
        }
        for (int row = 0; row < 64; row = row + 1) {
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[1].componentArray[row] = 0;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[2].componentArray[row] = 0;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.OrganismLayer + row * 1256));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[3].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.BuildingLayer + row * 1256));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[4].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.UnitLayer + row * 1256));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[5].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.EntityLayer + row * 1256));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[6].componentArray[row] = hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[7].componentArray[row] = 0;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.PathConnectionLayer + row * 1256));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[8].componentArray[row] = hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[9].componentArray[row] = 0;
        }
        for (int row = 0; row < 32; row = row + 1) {
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.DamageLayer + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[10].componentArray[row] = hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[11].componentArray[row] = 0;
            hash = DAT_DirectionAlgorithmState.computeMaskedBitAccumulator(
                2512, (uint*)(DAT_TileMapState.WallOwnerLayer + row * 2512), 0x7070707);
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[12].componentArray[row] = hash;
            hash
                = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.PathLinkageLayer + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[13].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.OccupancyLayer + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[14].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.HeightLayer + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[15].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.AIInfoLayer + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[16].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.AIZoneLayer + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[17].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.SEC_TileMap1104 + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[18].componentArray[row] = hash;
            hash
                = DAT_DirectionAlgorithmState.computeHash(2512, (int*)(DAT_TileMapState.unitDeathHeatMap + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[19].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[0] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[20].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[1] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[21].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[2] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[22].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[3] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[23].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[4] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[24].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[5] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[25].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[6] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[26].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[7] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[27].componentArray[row] = hash;
            hash = DAT_DirectionAlgorithmState.computeHash(
                2512, (int*)(DAT_TileMapState.SEC_PathfindingCostTileMap1105[8] + row * 2512));
            subTotal += hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[28].componentArray[row] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[6] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        for (int entity = 25; entity < OPENSHC_MAX_ENTITIES; entity = entity + 1) {
            // the display state is left out of the hash; save and restore order and widths are the original's
            int const screenDirection = DAT_EntityState.entityArray[entity].screenDirection;
            int const x1 = DAT_EntityState.entityArray[entity].x1;
            int const y1 = DAT_EntityState.entityArray[entity].y1;
            int const originX = DAT_EntityState.entityArray[entity].originX;
            int const originY = DAT_EntityState.entityArray[entity].originY;
            int const graphicType2 = DAT_EntityState.entityArray[entity].graphicType2;
            int const imageID = DAT_EntityState.entityArray[entity].imageID;
            short const overlayGmID = DAT_EntityState.entityArray[entity].overlayGmID;
            short const overlayGmPictureIndex = DAT_EntityState.entityArray[entity].overlayGmPictureIndex;
            int const displayValue = DAT_EntityState.entityArray[entity].displayValue;
            short const overlayOffsetX = DAT_EntityState.entityArray[entity].overlayOffsetX;
            short const displayValueOffsetX = DAT_EntityState.entityArray[entity].displayValueOffsetX;
            short const overlayOffsetY = DAT_EntityState.entityArray[entity].overlayOffsetY;
            short const displayValueOffsetY = DAT_EntityState.entityArray[entity].displayValueOffsetY;
            DAT_EntityState.entityArray[entity].screenDirection = 0;
            DAT_EntityState.entityArray[entity].x1 = 0;
            DAT_EntityState.entityArray[entity].y1 = 0;
            DAT_EntityState.entityArray[entity].originX = 0;
            DAT_EntityState.entityArray[entity].originY = 0;
            DAT_EntityState.entityArray[entity].graphicType2 = 0;
            DAT_EntityState.entityArray[entity].imageID = 0;
            DAT_EntityState.entityArray[entity].displayValueOffsetY = 0;
            DAT_EntityState.entityArray[entity].displayValueOffsetX = 0;
            DAT_EntityState.entityArray[entity].overlayOffsetY = 0;
            DAT_EntityState.entityArray[entity].overlayOffsetX = 0;
            DAT_EntityState.entityArray[entity].displayValue = 0;
            DAT_EntityState.entityArray[entity].overlayGmPictureIndex = 0;
            DAT_EntityState.entityArray[entity].overlayGmID = 0;
            hash = DAT_DirectionAlgorithmState.computeHash(232, (int*)&DAT_EntityState.entityArray[entity]);
            DAT_EntityState.entityArray[entity].screenDirection = screenDirection;
            DAT_EntityState.entityArray[entity].x1 = x1;
            DAT_EntityState.entityArray[entity].y1 = y1;
            DAT_EntityState.entityArray[entity].originX = originX;
            DAT_EntityState.entityArray[entity].originY = originY;
            DAT_EntityState.entityArray[entity].graphicType2 = graphicType2;
            DAT_EntityState.entityArray[entity].imageID = imageID;
            DAT_EntityState.entityArray[entity].overlayGmID = overlayGmID;
            subTotal += hash;
            DAT_EntityState.entityArray[entity].overlayGmPictureIndex = overlayGmPictureIndex;
            DAT_EntityState.entityArray[entity].displayValue = displayValue;
            DAT_EntityState.entityArray[entity].overlayOffsetX = overlayOffsetX;
            DAT_EntityState.entityArray[entity].displayValueOffsetX = displayValueOffsetX;
            DAT_EntityState.entityArray[entity].overlayOffsetY = overlayOffsetY;
            DAT_EntityState.entityArray[entity].displayValueOffsetY = displayValueOffsetY;
            this->HASH_Entities[this->currentPlayerSlotID][entity] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[7] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        // the moats are hashed in blocks of 100 (the block number is an unsigned division in the original)
        for (int moat = 0; moat < countof(DAT_TileMapState.moats); moat += 100) {
            hash = DAT_DirectionAlgorithmState.computeHash(1600, (int*)&DAT_TileMapState.moats[moat]);
            subTotal += hash;
            this->HASH_Moats[this->currentPlayerSlotID][(uint)moat / 100] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[8] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        for (int climb = 0; climb < countof(DAT_PathFindingState.climbData); climb = climb + 1) {
            hash = DAT_DirectionAlgorithmState.computeHash(516, (int*)&DAT_PathFindingState.climbData[climb].canBeUsed);
            subTotal += hash;
            this->HASH_ClimbData[this->currentPlayerSlotID][climb] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[9] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        // the pitch ditches are hashed in blocks of 100
        for (int pitchDitch = 0; pitchDitch < countof(DAT_TileMapState.pitchDitches); pitchDitch += 100) {
            hash = DAT_DirectionAlgorithmState.computeHash(2000, (int*)&DAT_TileMapState.pitchDitches[pitchDitch].tile);
            subTotal += hash;
            this->HASH_PitchDitches[this->currentPlayerSlotID][(uint)pitchDitch / 100] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[10] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        for (int i = 0; i < 40; i = i + 1) {
            this->HASH_Unknown2[this->currentPlayerSlotID][i] = 0;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[11] = 0;
        subTotal = 0;
        for (int aiv = 0; aiv < 9; aiv = aiv + 1) {
            hash = DAT_DirectionAlgorithmState.computeHash(28056, (int*)&DAT_AIVState.aivs[aiv].playerID);
            subTotal += hash;
            this->HASH_AIVS[this->currentPlayerSlotID][aiv] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[12] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        subTotal = 0;
        for (int column = 0; column < 80; column = column + 1) {
            // fixme: it is wasteful to network latency to send the heatmap because it is a derivative of the map
            // state, as long as the map and tree state is correct, this is unnecessary
            hash = DAT_DirectionAlgorithmState.computeHash(3840, (int*)DAT_AIVState.heatMaps[column]);
            subTotal += hash;
            this->HASH_HeatMaps[this->currentPlayerSlotID][column] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[13] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] += subTotal;
        if (!dontSendSyncCommand) {
            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_CHECK_SYNC);
        }
    }

}
}
