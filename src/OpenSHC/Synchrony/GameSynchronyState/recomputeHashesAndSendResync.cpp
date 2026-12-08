#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Commands/GameCommandType.hpp"
#include "OpenSHC/Map/Entities/Entity.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityConstants.hpp"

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

#include "string.h"

namespace OpenSHC {
namespace Synchrony {

    using Game::Player::PlayerData;
    using Map::Buildings::Building;
    using Map::Entities::Entity;
    using Map::Units::Unit;

    // FUNCTION: STRONGHOLDCRUSADER 0x0048CC90
    void GameSynchronyState::recomputeHashesAndSendResync(int dontSendSyncCommand)
    {
        if (this->DAT_GameHalted) {
            return;
        }
        if (this->DAT_HashCountdown) {
            this->DAT_HashCountdown -= 1;
            return;
        }
        this->HASH_HashTotal[this->currentPlayerSlotID] = 0;
        this->DAT_PlayerMatchTimes[this->currentPlayerSlotID] = DAT_GameCore::instance.mapTimeInTicks;

        int unitsHash = 0;
        for (int unitID = 0; unitID < 2500; ++unitID) {
            Unit& unit = DAT_UnitsState::instance.units[unitID];
            int const savedField420 = unit.field_0x420;
            int const savedField41c = unit.field_0x41c;
            unit.field_0x420 = 0;
            unit.field_0x41c = 0;
            int const unitHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                                     DAT_DirectionAlgorithmState::ptr)(1028, (int*)&unit.logicalState)
                + (unit.animationLeapTicksTotal + unit.animationSpeed + unit.animationTicker);
            unitsHash += unitHash;
            this->HASH_Units[this->currentPlayerSlotID][unitID] = unitHash;
            unit.field_0x41c = savedField41c;
            unit.field_0x420 = savedField420;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[0] = unitsHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += unitsHash;

        int buildingsHash = 0;
        for (int buildingID = 0; buildingID < 2000; ++buildingID) {
            Building& building = DAT_BuildingsState::instance.buildings[buildingID];
            short const savedWheatFieldIndexToGrow = building.wheatFieldIndexToGrow;
            building.wheatFieldIndexToGrow = 0;
            int const buildingHash = building.animationIndex
                + MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                    DAT_DirectionAlgorithmState::ptr)(604, (int*)&building.logicalState)
                + building.extraAnimationFrame3 + building.extraAnimationFrame2 + building.extraAnimationFrame1
                + building.campgroundVclock + building.animAdvanceThrottle;
            building.wheatFieldIndexToGrow = savedWheatFieldIndexToGrow;
            buildingsHash += buildingHash;
            this->HASH_Buildings[this->currentPlayerSlotID][buildingID] = buildingHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[1] = buildingsHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += buildingsHash;

        int treesHash = 0;
        for (int treeID = 0; treeID < 2000; ++treeID) {
            int const treeHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(88, (int*)&DAT_LandscapeState::instance.trees[treeID].state);
            treesHash += treeHash;
            this->HASH_Trees[this->currentPlayerSlotID][treeID] = treeHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[2] = treesHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += treesHash;

        int tribesHash = 0;
        for (int tribeID = 0; tribeID < 1250; ++tribeID) {
            int const tribeHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(816, &DAT_TribesState::instance.tribes[tribeID].owner);
            tribesHash += tribeHash;
            this->HASH_Tribes[this->currentPlayerSlotID][tribeID] = tribeHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[3] = tribesHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += tribesHash;

        int playerDatasHash = 0;
        for (int playerID = 0; playerID < 9; ++playerID) {
            PlayerData& playerData = DAT_GameState::instance.playerDataArray[playerID];
            int const savedAiCountdown5 = playerData.someAiCountdown5;
            int const savedAiCountdown4 = playerData.someAiCountdown4;
            int const savedAiCountdown6 = playerData.someAiCountdown6;
            int const savedAiCountdown3 = playerData.someAiCountdown3;
            int const savedIgnitionTime = playerData.ignitionTime;
            playerData.ignitionTime = 0;
            memset(&playerData.someAiCountdown3, 0, 16);
            int const playerDataHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(14748, (int*)playerData.padding_0x58);
            playerDatasHash += playerDataHash;
            this->HASH_PlayerDatas[this->currentPlayerSlotID][playerID] = playerDataHash;
            playerData.someAiCountdown4 = savedAiCountdown4;
            playerData.someAiCountdown3 = savedAiCountdown3;
            playerData.someAiCountdown5 = savedAiCountdown5;
            playerData.someAiCountdown6 = savedAiCountdown6;
            playerData.ignitionTime = savedIgnitionTime;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[4] = playerDatasHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += playerDatasHash;

        byte* const syncedState = (byte*)&DAT_GameState::instance.mapAndTime.syncedStateBase;
        int syncedStateHash = 0;
        int section;
        for (section = 0; section < 18; ++section) {
            int const sectionHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(14566, (int*)(syncedState + section * 14566));
            syncedStateHash += sectionHash;
            this->HASH_Section1023[this->currentPlayerSlotID][section] = sectionHash;
        }
        int const lastSectionHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
            DAT_DirectionAlgorithmState::ptr)(16, (int*)(syncedState + section * 14566));
        syncedStateHash += lastSectionHash;
        this->HASH_Section1023[this->currentPlayerSlotID][section] = lastSectionHash;
        int const mapExtraInfoHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
            DAT_DirectionAlgorithmState::ptr)(816, (int*)&DAT_AIVState::instance.mapExtraInfo);
        syncedStateHash += mapExtraInfoHash;
        this->HASH_Section1023[this->currentPlayerSlotID][19] = mapExtraInfoHash;
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[5] = syncedStateHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += syncedStateHash;

        int tileMapHash = 0;
        for (int chunk = 0; chunk < 128; ++chunk) {
            int const logicHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, &DAT_TileMapState::instance.LogicLayer[chunk * 628]);
            tileMapHash += logicHash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[0].componentArray[chunk] = logicHash;
        }
        for (int chunk = 0; chunk < 64; ++chunk) {
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[1].componentArray[chunk] = 0;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[2].componentArray[chunk] = 0;
            int const organismHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.OrganismLayer[chunk * 1256]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[3].componentArray[chunk] = organismHash;
            tileMapHash += organismHash;
            int const buildingHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.BuildingLayer[chunk * 1256]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[4].componentArray[chunk] = buildingHash;
            tileMapHash += buildingHash;
            int const unitHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.UnitLayer[chunk * 1256]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[5].componentArray[chunk] = unitHash;
            tileMapHash += unitHash;
            int const entityHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.EntityLayer[chunk * 1256]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[6].componentArray[chunk] = entityHash;
            tileMapHash += entityHash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[7].componentArray[chunk] = 0;
            int const pathConnectionHash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.PathConnectionLayer[chunk * 1256]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[8].componentArray[chunk]
                = pathConnectionHash;
            tileMapHash += pathConnectionHash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[9].componentArray[chunk] = 0;
        }
        for (int chunk = 0; chunk < 32; ++chunk) {
            int const damageHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.DamageLayer[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[10].componentArray[chunk] = damageHash;
            tileMapHash += damageHash;
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[11].componentArray[chunk] = 0;
            int const wallOwnerHash
                = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeMaskedBitAccumulator,
                    DAT_DirectionAlgorithmState::ptr)(
                    2512, (uint*)&DAT_TileMapState::instance.WallOwnerLayer[chunk * 2512], 0x07070707);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[12].componentArray[chunk]
                = wallOwnerHash;
            tileMapHash += wallOwnerHash;
            int const pathLinkageHash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.PathLinkageLayer[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[13].componentArray[chunk]
                = pathLinkageHash;
            tileMapHash += pathLinkageHash;
            int const occupancyHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.OccupancyLayer[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[14].componentArray[chunk]
                = occupancyHash;
            tileMapHash += occupancyHash;
            int const heightHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.HeightLayer[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[15].componentArray[chunk] = heightHash;
            tileMapHash += heightHash;
            int const aiInfoHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.AIInfoLayer[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[16].componentArray[chunk] = aiInfoHash;
            tileMapHash += aiInfoHash;
            int const aiZoneHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(2512, (int*)&DAT_TileMapState::instance.AIZoneLayer[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[17].componentArray[chunk] = aiZoneHash;
            tileMapHash += aiZoneHash;
            int const tileMap1104Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_TileMap1104[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[18].componentArray[chunk]
                = tileMap1104Hash;
            tileMapHash += tileMap1104Hash;
            int const unitDeathHash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.unitDeathHeatMap[chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[19].componentArray[chunk]
                = unitDeathHash;
            tileMapHash += unitDeathHash;
            int const pathfindingCost0Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[0][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[20].componentArray[chunk]
                = pathfindingCost0Hash;
            tileMapHash += pathfindingCost0Hash;
            int const pathfindingCost1Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[1][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[21].componentArray[chunk]
                = pathfindingCost1Hash;
            tileMapHash += pathfindingCost1Hash;
            int const pathfindingCost2Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[2][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[22].componentArray[chunk]
                = pathfindingCost2Hash;
            tileMapHash += pathfindingCost2Hash;
            int const pathfindingCost3Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[3][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[23].componentArray[chunk]
                = pathfindingCost3Hash;
            tileMapHash += pathfindingCost3Hash;
            int const pathfindingCost4Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[4][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[24].componentArray[chunk]
                = pathfindingCost4Hash;
            tileMapHash += pathfindingCost4Hash;
            int const pathfindingCost5Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[5][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[25].componentArray[chunk]
                = pathfindingCost5Hash;
            tileMapHash += pathfindingCost5Hash;
            int const pathfindingCost6Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[6][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[26].componentArray[chunk]
                = pathfindingCost6Hash;
            tileMapHash += pathfindingCost6Hash;
            int const pathfindingCost7Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[7][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[27].componentArray[chunk]
                = pathfindingCost7Hash;
            tileMapHash += pathfindingCost7Hash;
            int const pathfindingCost8Hash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                2512, (int*)&DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[8][chunk * 2512]);
            this->HASH_LogicalTileMap[this->currentPlayerSlotID].hashDataArray[28].componentArray[chunk]
                = pathfindingCost8Hash;
            tileMapHash += pathfindingCost8Hash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[6] = tileMapHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += tileMapHash;

        int entitiesHash = 0;
        for (int entityID = Map::Entities::Enums::EC_POPUP_RESERVED; entityID < 3000; ++entityID) {
            Entity& entity = DAT_EntityState::instance.entityArray[entityID];
            int const savedScreenDirection = entity.screenDirection;
            int const savedX1 = entity.x1;
            int const savedY1 = entity.y1;
            int const savedOriginX = entity.originX;
            int const savedOriginY = entity.originY;
            int const savedImageID = entity.imageID;
            int const savedGraphicType2 = entity.graphicType2;
            int const savedOverlayGmID = entity.overlayGmID;
            int const savedOverlayGmPictureIndex = entity.overlayGmPictureIndex;
            int const savedDisplayValue = entity.displayValue;
            int const savedOverlayOffsetX = entity.overlayOffsetX;
            int const savedOverlayOffsetY = entity.overlayOffsetY;
            int const savedDisplayValueOffsetX = entity.displayValueOffsetX;
            int const savedDisplayValueOffsetY = entity.displayValueOffsetY;
            entity.screenDirection = 0;
            entity.x1 = 0;
            entity.y1 = 0;
            entity.originX = 0;
            entity.originY = 0;
            entity.graphicType2 = 0;
            entity.imageID = 0;
            entity.displayValueOffsetY = 0;
            entity.displayValueOffsetX = 0;
            entity.overlayOffsetY = 0;
            entity.overlayOffsetX = 0;
            entity.displayValue = 0;
            entity.overlayGmPictureIndex = 0;
            entity.overlayGmID = 0;
            int const entityHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(sizeof(Entity), (int*)&entity);
            entity.screenDirection = savedScreenDirection;
            entity.x1 = savedX1;
            entity.y1 = savedY1;
            entity.originX = savedOriginX;
            entity.originY = savedOriginY;
            entity.graphicType2 = savedGraphicType2;
            entity.imageID = savedImageID;
            entity.overlayGmID = savedOverlayGmID;
            entitiesHash += entityHash;
            entity.displayValue = savedDisplayValue;
            entity.overlayGmPictureIndex = savedOverlayGmPictureIndex;
            entity.displayValueOffsetX = savedDisplayValueOffsetX;
            entity.overlayOffsetX = savedOverlayOffsetX;
            entity.displayValueOffsetY = savedDisplayValueOffsetY;
            entity.overlayOffsetY = savedOverlayOffsetY;
            this->HASH_Entities[this->currentPlayerSlotID][entityID] = entityHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[7] = entitiesHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += entitiesHash;

        int moatsHash = 0;
        for (int moat = 0; moat < 16000; moat += 100) {
            int const moatChunkHash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                100 * sizeof(Map::Moat), (int*)&DAT_TileMapState::instance.moats[moat]);
            moatsHash += moatChunkHash;
            this->HASH_Moats[this->currentPlayerSlotID][moat / 100u] = moatChunkHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[8] = moatsHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += moatsHash;

        int climbDataHash = 0;
        for (int climbID = 0; climbID < 200; ++climbID) {
            int const climbHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(516, (int*)&DAT_PathFindingState::instance.climbData[climbID]);
            climbDataHash += climbHash;
            this->HASH_ClimbData[this->currentPlayerSlotID][climbID] = climbHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[9] = climbDataHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += climbDataHash;

        int pitchDitchesHash = 0;
        for (int pitchDitch = 0; pitchDitch < 4000; pitchDitch += 100) {
            int const pitchDitchChunkHash = MACRO_CALL_MEMBER(
                Map::Navigation::DirectionAlgorithmState_Func::computeHash, DAT_DirectionAlgorithmState::ptr)(
                100 * sizeof(Map::PitchDitch), (int*)&DAT_TileMapState::instance.pitchDitches[pitchDitch]);
            pitchDitchesHash += pitchDitchChunkHash;
            this->HASH_PitchDitches[this->currentPlayerSlotID][pitchDitch / 100u] = pitchDitchChunkHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[10] = pitchDitchesHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += pitchDitchesHash;

        for (int i = 0; i < 40; ++i) {
            this->HASH_Unknown2[this->currentPlayerSlotID][i] = 0;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[11] = 0;

        int aivsHash = 0;
        for (int aivID = 0; aivID < 9; ++aivID) {
            int const aivHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(28056, (int*)&DAT_AIVState::instance.aivs[aivID]);
            aivsHash += aivHash;
            this->HASH_AIVS[this->currentPlayerSlotID][aivID] = aivHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[12] = aivsHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += aivsHash;

        int heatMapsHash = 0;
        for (int heatMapRow = 0; heatMapRow < 80; ++heatMapRow) {
            int const heatMapRowHash = MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::computeHash,
                DAT_DirectionAlgorithmState::ptr)(3840, (int*)DAT_AIVState::instance.heatMaps[heatMapRow]);
            heatMapsHash += heatMapRowHash;
            this->HASH_HeatMaps[this->currentPlayerSlotID][heatMapRow] = heatMapRowHash;
        }
        this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[13] = heatMapsHash;
        this->HASH_HashTotal[this->currentPlayerSlotID] += heatMapsHash;

        if (!dontSendSyncCommand) {
            MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                Commands::GCT_ANNOUNCE_PLAYER_INFORMATION_AVAILABLE_AIVSSPECIALTRANSMITLOGIC);
        }
    }

}
}
