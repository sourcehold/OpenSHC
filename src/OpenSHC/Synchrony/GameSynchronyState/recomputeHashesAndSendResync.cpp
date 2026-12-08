#include "../../Synchrony.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/AI/AIV/AIVSpec.hpp"
#include "OpenSHC/Commands/GameCommandType.hpp"
#include "OpenSHC/Map/ClimbData.hpp"
#include "OpenSHC/Map/Entities/Entity.hpp"
#include "OpenSHC/Map/Moat.hpp"
#include "OpenSHC/Map/PitchDitch.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"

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

    // FUNCTION: STRONGHOLDCRUSADER 0x0048CC90
    void GameSynchronyState::recomputeHashesAndSendResync(int dontSendSyncCommand)
    {
        if (this->DAT_GameHalted) {
            return;
        }
        if (this->DAT_HashCountdown) {
            this->DAT_HashCountdown = this->DAT_HashCountdown + -1;
            return;
        }
        this->HASH_HashTotal[this->currentPlayerSlotID] = 0;
        this->DAT_PlayerMatchTimes[this->currentPlayerSlotID] = DAT_GameCore::instance.mapTimeInTicks;
        // One hash variable for the whole function: with a variable per call MSVC sums the hashes of an
        // iteration at its end instead of adding each one right after its call, as the original does.
        uint hash;
        int subTotal = 0;
        for (int unit = 0; unit < 2500; unit = unit + 1) {
            // two fields are left out of the hash
            int const saved41c = DAT_UnitsState::instance.units[unit].field_0x41c;
            int const saved420 = DAT_UnitsState::instance.units[unit].field_0x420;
            DAT_UnitsState::instance.units[unit].field_0x420 = 0;
            DAT_UnitsState::instance.units[unit].field_0x41c = 0;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(1028, (int*)&DAT_UnitsState::instance.units[unit].logicalState);
            hash += DAT_UnitsState::instance.units[unit].animationLeapTicksTotal
                + DAT_UnitsState::instance.units[unit].animationSpeed
                + DAT_UnitsState::instance.units[unit].animationTicker;
            subTotal = subTotal + hash;
            this->HASH_Units[this->currentPlayerSlotID][unit] = hash;
            DAT_UnitsState::instance.units[unit].field_0x41c = saved41c;
            DAT_UnitsState::instance.units[unit].field_0x420 = saved420;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[0] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        for (int building = 0; building < 2000; building = building + 1) {
            int const wheatFieldIndexToGrow = DAT_BuildingsState::instance.buildings[building].wheatFieldIndexToGrow;
            DAT_BuildingsState::instance.buildings[building].wheatFieldIndexToGrow = 0;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x25c, (int*)&DAT_BuildingsState::instance.buildings[building].logicalState);
            hash += DAT_BuildingsState::instance.buildings[building].animationIndex;
            hash += DAT_BuildingsState::instance.buildings[building].extraAnimationFrame3
                + DAT_BuildingsState::instance.buildings[building].extraAnimationFrame2
                + DAT_BuildingsState::instance.buildings[building].extraAnimationFrame1
                + DAT_BuildingsState::instance.buildings[building].campgroundVclock
                + DAT_BuildingsState::instance.buildings[building].animAdvanceThrottle;
            DAT_BuildingsState::instance.buildings[building].wheatFieldIndexToGrow = wheatFieldIndexToGrow;
            subTotal = subTotal + hash;
            this->HASH_Buildings[this->currentPlayerSlotID][building] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[1] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        for (int tree = 0; tree < 2000; tree = tree + 1) {
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(88, (int*)&DAT_LandscapeState::instance.trees[tree].state);
            subTotal = subTotal + hash;
            this->HASH_Trees[this->currentPlayerSlotID][tree] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[2] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        for (int tribe = 0; tribe < 1250; tribe = tribe + 1) {
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(816, &DAT_TribesState::instance.tribes[tribe].owner);
            subTotal = subTotal + hash;
            this->HASH_Tribes[this->currentPlayerSlotID][tribe] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[3] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        for (int player = 0; player < 9; player = player + 1) {
            // four countdowns and the ignition time are left out of the hash
            int const countdown3 = DAT_GameState::instance.playerDataArray[player].someAiCountdown3;
            int const countdown4 = DAT_GameState::instance.playerDataArray[player].someAiCountdown4;
            int const countdown5 = DAT_GameState::instance.playerDataArray[player].someAiCountdown5;
            int const countdown6 = DAT_GameState::instance.playerDataArray[player].someAiCountdown6;
            int const ignitionTime = DAT_GameState::instance.playerDataArray[player].ignitionTime;
            DAT_GameState::instance.playerDataArray[player].ignitionTime = 0;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown6 = 0;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown5 = 0;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown4 = 0;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown3 = 0;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                14748, (int*)DAT_GameState::instance.playerDataArray[player].padding_0x58);
            subTotal = subTotal + hash;
            this->HASH_PlayerDatas[this->currentPlayerSlotID][player] = hash;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown3 = countdown3;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown4 = countdown4;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown5 = countdown5;
            DAT_GameState::instance.playerDataArray[player].someAiCountdown6 = countdown6;
            DAT_GameState::instance.playerDataArray[player].ignitionTime = ignitionTime;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[4] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        int section;
        for (section = 0; section < 18; section = section + 1) {
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                14566, (int*)((int)&DAT_GameState::instance.mapAndTime.syncedStateBase + section * 14566));
            subTotal = subTotal + hash;
            this->HASH_Section1023[this->currentPlayerSlotID][section] = hash;
        }
        // the 16 bytes behind the last block
        hash = MACRO_CALL_MEMBER(
            Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
            0x10, (int*)((int)&DAT_GameState::instance.mapAndTime.syncedStateBase + section * 14566));
        subTotal = subTotal + hash;
        this->HASH_Section1023[this->currentPlayerSlotID][section] = hash;
        hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
            DAT_DirectionAlgorithmState::ptr)(0x330, (int*)&DAT_AIVState::instance.mapExtraInfo.totalWoodAvailable);
        subTotal = subTotal + hash;
        this->HASH_Section1023[this->currentPlayerSlotID][0x13] = hash;
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[5] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        // Every tile layer is hashed in blocks of 0x9d0 bytes: 128 blocks for the int layer, 64 for the 16-bit
        // layers and 32 for the byte layers.
        for (int row = 0; row < 128; row = row + 1) {
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, DAT_TileMapState::instance.LogicLayer + row * 0x274);
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0].componentArray[row] = hash;
        }
        for (int row = 0; row < 64; row = row + 1) {
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[1].componentArray[row] = 0;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[2].componentArray[row] = 0;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.OrganismLayer + row * 0x4e8));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[3].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.BuildingLayer + row * 0x4e8));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[4].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(0x9d0, (int*)(DAT_TileMapState::instance.UnitLayer + row * 0x4e8));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[5].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(0x9d0, (int*)(DAT_TileMapState::instance.EntityLayer + row * 0x4e8));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[6].componentArray[row] = hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[7].componentArray[row] = 0;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.PathConnectionLayer + row * 0x4e8));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[8].componentArray[row] = hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[9].componentArray[row] = 0;
        }
        for (int row = 0; row < 32; row = row + 1) {
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(0x9d0, (int*)(DAT_TileMapState::instance.DamageLayer + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[10].componentArray[row] = hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0xb].componentArray[row] = 0;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeMaskedBitAccumulator,
                DAT_DirectionAlgorithmState::ptr)(
                2512, (uint*)(DAT_TileMapState::instance.WallOwnerLayer + row * 0x9d0), 0x7070707);
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0xc].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.PathLinkageLayer + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0xd].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.OccupancyLayer + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0xe].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(0x9d0, (int*)(DAT_TileMapState::instance.HeightLayer + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0xf].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(0x9d0, (int*)(DAT_TileMapState::instance.AIInfoLayer + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x10].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(0x9d0, (int*)(DAT_TileMapState::instance.AIZoneLayer + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x11].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_TileMap1104 + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x12].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.unitDeathHeatMap + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x13].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[0] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x14].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[1] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x15].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[2] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x16].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[3] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x17].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[4] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x18].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[5] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x19].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[6] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x1a].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[7] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x1b].componentArray[row] = hash;
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                0x9d0, (int*)(DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[8] + row * 0x9d0));
            subTotal = subTotal + hash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0x1c].componentArray[row] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[6] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        for (int entity = 25; entity < 3000; entity = entity + 1) {
            // The display state of an entity is left out of the hash. The 16-bit fields in front of overlayGmID are
            // kept in an int because the original sign-extends them (movsx); the others are loaded with movzx.
            // The order of the saves and of the restores is the original's: it decides which of eax/ecx/edx
            // carries each value and which stack slot it gets.
            int const screenDirection = DAT_EntityState::instance.entityArray[entity].screenDirection;
            int const x1 = DAT_EntityState::instance.entityArray[entity].x1;
            int const y1 = DAT_EntityState::instance.entityArray[entity].y1;
            int const originX = DAT_EntityState::instance.entityArray[entity].originX;
            int const originY = DAT_EntityState::instance.entityArray[entity].originY;
            int const graphicType2 = DAT_EntityState::instance.entityArray[entity].graphicType2;
            int const imageID = DAT_EntityState::instance.entityArray[entity].imageID;
            short const overlayGmID = DAT_EntityState::instance.entityArray[entity].overlayGmID;
            short const overlayGmPictureIndex = DAT_EntityState::instance.entityArray[entity].overlayGmPictureIndex;
            int const displayValue = DAT_EntityState::instance.entityArray[entity].displayValue;
            short const overlayOffsetX = DAT_EntityState::instance.entityArray[entity].overlayOffsetX;
            short const displayValueOffsetX = DAT_EntityState::instance.entityArray[entity].displayValueOffsetX;
            short const overlayOffsetY = DAT_EntityState::instance.entityArray[entity].overlayOffsetY;
            short const displayValueOffsetY = DAT_EntityState::instance.entityArray[entity].displayValueOffsetY;
            DAT_EntityState::instance.entityArray[entity].screenDirection = 0;
            DAT_EntityState::instance.entityArray[entity].x1 = 0;
            DAT_EntityState::instance.entityArray[entity].y1 = 0;
            DAT_EntityState::instance.entityArray[entity].originX = 0;
            DAT_EntityState::instance.entityArray[entity].originY = 0;
            DAT_EntityState::instance.entityArray[entity].graphicType2 = 0;
            DAT_EntityState::instance.entityArray[entity].imageID = 0;
            DAT_EntityState::instance.entityArray[entity].displayValueOffsetY = 0;
            DAT_EntityState::instance.entityArray[entity].displayValueOffsetX = 0;
            DAT_EntityState::instance.entityArray[entity].overlayOffsetY = 0;
            DAT_EntityState::instance.entityArray[entity].overlayOffsetX = 0;
            DAT_EntityState::instance.entityArray[entity].displayValue = 0;
            DAT_EntityState::instance.entityArray[entity].overlayGmPictureIndex = 0;
            DAT_EntityState::instance.entityArray[entity].overlayGmID = 0;
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(0xe8, (int*)&DAT_EntityState::instance.entityArray[entity]);
            DAT_EntityState::instance.entityArray[entity].screenDirection = screenDirection;
            DAT_EntityState::instance.entityArray[entity].x1 = x1;
            DAT_EntityState::instance.entityArray[entity].y1 = y1;
            DAT_EntityState::instance.entityArray[entity].originX = originX;
            DAT_EntityState::instance.entityArray[entity].originY = originY;
            DAT_EntityState::instance.entityArray[entity].graphicType2 = graphicType2;
            DAT_EntityState::instance.entityArray[entity].imageID = imageID;
            DAT_EntityState::instance.entityArray[entity].overlayGmID = overlayGmID;
            subTotal = subTotal + hash;
            DAT_EntityState::instance.entityArray[entity].overlayGmPictureIndex = overlayGmPictureIndex;
            DAT_EntityState::instance.entityArray[entity].displayValue = displayValue;
            DAT_EntityState::instance.entityArray[entity].overlayOffsetX = overlayOffsetX;
            DAT_EntityState::instance.entityArray[entity].displayValueOffsetX = displayValueOffsetX;
            DAT_EntityState::instance.entityArray[entity].overlayOffsetY = overlayOffsetY;
            DAT_EntityState::instance.entityArray[entity].displayValueOffsetY = displayValueOffsetY;
            this->HASH_Entities[this->currentPlayerSlotID][entity] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[7] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        // the moats are hashed in blocks of 100: a signed index, and an unsigned division for the block number
        for (int moat = 0; moat < (int)countof(DAT_TileMapState::instance.moats); moat += 100) {
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(1600, (int*)&DAT_TileMapState::instance.moats[moat]);
            subTotal = subTotal + hash;
            this->HASH_Moats[this->currentPlayerSlotID][(uint)moat / 100] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[8] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        for (int climb = 0; climb < 200; climb = climb + 1) {
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                516, (int*)&DAT_PathFindingState::instance.climbData[climb].canBeUsed);
            subTotal = subTotal + hash;
            this->HASH_ClimbData[this->currentPlayerSlotID][climb] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[9] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        // the pitch ditches are hashed in blocks of 100
        for (int pitchDitch = 0; pitchDitch < (int)countof(DAT_TileMapState::instance.pitchDitches);
            pitchDitch += 100) {
            hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2000, (int*)&DAT_TileMapState::instance.pitchDitches[pitchDitch].tile);
            subTotal = subTotal + hash;
            this->HASH_PitchDitches[this->currentPlayerSlotID][(uint)pitchDitch / 100] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[10] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        for (int i = 0; i < 40; i = i + 1) {
            this->HASH_Unknown2[this->currentPlayerSlotID][i] = 0;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[11] = 0;
        subTotal = 0;
        for (int aiv = 0; aiv < 9; aiv = aiv + 1) {
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(28056, (int*)&DAT_AIVState::instance.aivs[aiv].playerID);
            subTotal = subTotal + hash;
            this->HASH_AIVS[this->currentPlayerSlotID][aiv] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[12] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        subTotal = 0;
        for (int column = 0; column < 80; column = column + 1) {
            // fixme: it is wasteful to network latency to send the heatmap because it is a derivative of the map
            // state, as long as the map and tree state is correct, this is unnecessary
            hash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(3840, (int*)DAT_AIVState::instance.heatMaps[column]);
            subTotal = subTotal + hash;
            this->HASH_HeatMaps[this->currentPlayerSlotID][column] = hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[13] = subTotal;
        this->HASH_HashTotal[this->currentPlayerSlotID] = this->HASH_HashTotal[this->currentPlayerSlotID] + subTotal;
        if (!dontSendSyncCommand) {
            MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                Commands::GCT_ANNOUNCE_PLAYER_INFORMATION_AVAILABLE_AIVSSPECIALTRANSMITLOGIC);
        }
    }

}
}
