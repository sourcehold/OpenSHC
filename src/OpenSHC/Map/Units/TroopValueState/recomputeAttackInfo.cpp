#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/TroopValueState.asm.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Game::GameMode;
        using Map::Buildings::BuildingType;
        using Map::Buildings::BuildingTypeShort;
        using Map::Units::UnitType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051E300
        void TroopValueState::recomputeAttackInfo(int playerID, int attackedPlayerID)
        {
            int _tileDefaultHeight;
            BOOLEnum _teamsDifferent;
            uint _neighbourTotalHeight;
            int (*_pDirectionRow)[8];
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            int _specialArea;
            int _candidateTile;
            uint _totalHeight;
            int _tile;
            int _directionStep;
            int* _pValueCount;
            int _direction;
            uint _defaultHeight;
            int _directionMin1;
            BuildingTypeShort _buildingType;
            uint _logic;
            ushort _buildingID;
            int _someY;
            int _someLimit;
            int _area;
            BOOLEnum const _isSolitary = DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hack1 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale1 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hack2 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale2 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].stone1 = 0;
            DAT_TroopValueState.attackInfo.high1 = 0;
            DAT_TroopValueState.attackInfo.arch1 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gate1 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide1 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town1 = 0;
            DAT_TroopValueState.attackInfo.people1 = 0;
            DAT_TroopValueState.attackInfo.lord1 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesCount = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide2 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town2 = 0;
            DAT_TroopValueState.attackInfo.people2 = 0;
            DAT_TroopValueState.attackInfo.lord3 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat1 = 0;
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat2 = 0;
            DAT_TroopValueState.attackInfo.high2 = 0;
            DAT_TroopValueState.attackInfo.arch2 = 0;
            DAT_TroopValueState.attackInfo.scaleZone = 1000;
            DAT_TroopValueState.attackInfo.lordArea = 0;
            DAT_TroopValueState.attackInfo.field127541_0x2c85c = 0;
            if (!_isSolitary) {
                DAT_TroopValueState.attackInfo.someDistanceLimit = 4;
            } else {
                DAT_TroopValueState.attackInfo.someDistanceLimit
                    = ((AZSZ_SMALL <= DAT_TroopValueState.attackInfo.zoneSize) - 1 & 6) + 4;
            }
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hackValuesArray), '\0',
                (void*)((int)(DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hackValuesArray)));
            // FIXME:: this clears 16000 bytes where the member is 16016, so sizeof would change the clear;
            // the constant stays until the header is corrected.
            DAT_LowLevelMemory.fillMemory_ByteValue(
                16000, '\0', (void*)((int)(DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray)));
            // FIXME:: this clears 16000 bytes where the member is 16016, so sizeof would change the clear;
            // the constant stays until the header is corrected.
            DAT_LowLevelMemory.fillMemory_ByteValue(
                16000, '\0', (void*)((int)(DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].townValuesArray)));
            // FIXME:: this clears 16000 bytes where the member is 4992, so sizeof would change the clear;
            // the constant stays until the header is corrected.
            DAT_LowLevelMemory.fillMemory_ByteValue(
                16000, '\0', (void*)((int)(DAT_TroopValueState.attackInfo.peopleValuesArray)));
            // FIXME:: this clears 16000 bytes where the member is 14672, so sizeof would change the clear;
            // the constant stays until the header is corrected.
            DAT_LowLevelMemory.fillMemory_ByteValue(
                16000, '\0', (void*)((int)(DAT_TroopValueState.attackInfo.lordValuesArray)));
            // FIXME:: this clears 16000 bytes where the member is 16016, so sizeof would change the clear;
            // the constant stays until the header is corrected.
            DAT_LowLevelMemory.fillMemory_ByteValue(
                16000, '\0', (void*)((int)(DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesArray)));
            // FIXME:: this clears 16000 bytes where the member is 10992, so sizeof would change the clear;
            // the constant stays until the header is corrected.
            DAT_LowLevelMemory.fillMemory_ByteValue(
                16000, '\0', (void*)((int)(DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wideValuesArray)));
            // FIXME:: this clears 16000 bytes where the member is 8992, so sizeof would change the clear;
            // the constant stays until the header is corrected.
            DAT_LowLevelMemory.fillMemory_ByteValue(
                16000, '\0', (void*)((int)(DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moatValuesArray)));
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.high2ValuesArray), '\0',
                (void*)((int)(DAT_TroopValueState.attackInfo.high2ValuesArray)));
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.arch2ValuesArray), '\0',
                (void*)((int)(DAT_TroopValueState.attackInfo.arch2ValuesArray)));
            int const _startCon = DAT_TroopValueState.attackInfo.startCon;
            for (_tile = 0; _tile < 80400; _tile++) {
                ushort const _unitID = DAT_TileMapState.UnitLayer[_tile];
                _logic = DAT_TileMapState.LogicLayer[_tile];
                if (_unitID
                    || (_logic
                        & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL | LogicHelpers::L_BUILDING
                            | LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_MOAT))) {
                    _buildingID = DAT_TileMapState.BuildingLayer[_tile];
                    if (_buildingID) {
                        int _buildingID_2 = (int)(short)_buildingID;
                        _buildingType = DAT_BuildingsState.buildings[_buildingID_2].buildingType;
                        if (_buildingType == Map::Buildings::BT_GATEHOUSELARGE) {
                            int _buildingHeight_GHL = DAT_BuildingsState.getBuildingHeightForBuildingID(_buildingID_2);
                            _defaultHeight = _buildingHeight_GHL + (uint)DAT_TileMapState.DefaultHeightLayer[_tile];
                        } else if (_buildingType == Map::Buildings::BT_GATEHOUSESMALL) {
                            int _buildingHeight_GHS = DAT_BuildingsState.getBuildingHeightForBuildingID(_buildingID_2);
                            _defaultHeight = _buildingHeight_GHS + (uint)DAT_TileMapState.DefaultHeightLayer[_tile];
                        } else {
                            int _buildingHeight_else = DAT_BuildingsState.getBuildingHeightForBuildingID(_buildingID_2);
                            _defaultHeight = _buildingHeight_else + (uint)DAT_TileMapState.HeightLayer[_tile];
                        }
                    } else {
                        _defaultHeight = (uint)DAT_TileMapState.HeightLayer[_tile];
                    }
                    if (_unitID) {
                        _teamsDifferent = DAT_GameState.getTeamsDifferent(
                            (int)DAT_UnitsState.units[(short)_unitID].owner, playerID);
                        if (_teamsDifferent) {
                            /*
                              path cost is zero
                             */
                            if (DAT_TileMapState.SEC_PathfindingCostTileMap1105[attackedPlayerID][_tile] <= 0) {
                                continue;
                            }
                            if ((short)DAT_TileMapState.PathConnectionLayer[_tile] == _startCon
                                && DAT_UnitsState.units[(short)_unitID].isStalked == 0
                                && DAT_UnitsState.units[(short)_unitID].isSelectable_OR_matchTime != 0) {
                                DAT_TileMapState.scanTile = _tile;
                                DAT_TileMapState.scanTileY
                                    = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                                DAT_TroopValueState.attackInfo.people1++;
                                MACRO_ASM_FILL_CARDINAL_PATH_CONNECTIONS();
                                for (_directionStep = 0; _directionStep < 8; _directionStep += 2) {
                                    if (DAT_TileMapState.specialAreasArray[_directionStep] == _startCon) {
                                        if ((1000 <= DAT_TroopValueState.attackInfo.people2)
                                            || (_teamsDifferent = this->getTileInTargetedBuildingTiles(_tile),
                                                _teamsDifferent)) {
                                            break;
                                        }
                                        int const _neighbourTile
                                            = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                         [_directionStep]
                                            + _tile;
                                        uint _height1 = DAT_TileMapState.getTotalHeightAtTile(_neighbourTile);
                                        if ((int)_defaultHeight <= (int)(_height1 + ASHT_MAX_STEP_HEIGHT)
                                            && (int)_defaultHeight >= (int)(_height1 - ASHT_MAX_STEP_HEIGHT)) {
                                            DAT_TroopValueState.attackInfo
                                                .peopleValuesArray[DAT_TroopValueState.attackInfo.people2]
                                                .tile = _tile;
                                            DAT_TroopValueState.attackInfo
                                                .peopleValuesArray[DAT_TroopValueState.attackInfo.people2]
                                                .tile2 = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState
                                                                 .scanTileY][_directionStep]
                                                + _tile;
                                            DAT_TroopValueState.attackInfo.people2++;
                                        }
                                    }
                                }
                            }
                            if (DAT_UnitsState.units[(short)_unitID].unitType == Map::Units::UT_LORD) {
                                DAT_TroopValueState.attackInfo.lordArea
                                    = (int)(short)DAT_TileMapState.PathConnectionLayer[_tile];
                                DAT_TroopValueState.attackInfo.lord1++;
                                if (DAT_TroopValueState.attackInfo.lordArea
                                    == DAT_TroopValueState.attackInfo.startCon) {
                                    DAT_TileMapState.scanTileY
                                        = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                                    _candidateTile = 0;
                                    _pDirectionRow
                                        = DAT_TileMapState.directionTranslationMatrix + DAT_TileMapState.scanTileY;
                                    _directionStep = DAT_TroopValueState.attackInfo.lord3;
                                    do {
                                        int _neighbourTile = (*_pDirectionRow)[0] + _tile;
                                        if (DAT_TileMapState.PathConnectionLayer[_neighbourTile] != 0) {
                                            if (1000 <= _directionStep) {
                                                break;
                                            }
                                            DAT_TroopValueState.attackInfo.lordValuesArray[_directionStep].tile = _tile;
                                            DAT_TroopValueState.attackInfo
                                                .lordValuesArray[DAT_TroopValueState.attackInfo.lord3]
                                                .tile2 = _neighbourTile;
                                            _directionStep = DAT_TroopValueState.attackInfo.lord3 + 1;
                                            DAT_TroopValueState.attackInfo.lord3 = _directionStep;
                                        }
                                        _candidateTile++;
                                        _pDirectionRow = (int (*)[8])(*_pDirectionRow + 1);
                                    } while (_candidateTile < 8);
                                }
                            }
                        }
                    }
                    undefined* _pPathConnectionBase = (undefined*)(DAT_TileMapState.ptr_SpecialAreasArray);
                    undefined* _pSpecialAreasBase = (undefined*)(DAT_TileMapState.ptr_PathConnectionLayer);
                    if ((!_buildingID)
                        || (DAT_BuildingsState.buildings[(short)_buildingID].owner != attackedPlayerID)) {
                        if (!(_logic & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL))
                            || (_logic & LogicHelpers::L_STOCKPILE)) {
                            if ((_logic & LogicHelpers::L_MOAT)
                                && 0 < DAT_TileMapState.SEC_PathfindingCostTileMap1105[attackedPlayerID][_tile]) {
                                _tileDefaultHeight = DAT_TileMapState.DefaultHeightLayer[_tile];
                                _pValueCount = &DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat1;
                                *_pValueCount = (int)((undefined*)(*_pValueCount + 1));
                                _pPathConnectionBase = (undefined*)(DAT_TileMapState.ptr_SpecialAreasArray);
                                _pSpecialAreasBase = (undefined*)(DAT_TileMapState.ptr_PathConnectionLayer);
                                DAT_TileMapState.scanTile = _tile;
                                DAT_TileMapState.scanTileY
                                    = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                                MACRO_ASM_FILL_CARDINAL_PATH_CONNECTIONS();
                                _directionStep = 0;
                                // a do loop: as a for it compiles differently (81.2% -> 76.6%)
                                do {
                                    _candidateTile = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                        playerID, (dword)((int)(DAT_TroopValueState.attackInfo.startCon)),
                                        (dword)((int)(DAT_TileMapState.specialAreasArray[_directionStep])), 0);
                                    if (_candidateTile) {
                                        if (1000 <= DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat2
                                            || (_teamsDifferent = this->getTileInTargetedBuildingTiles(_tile),
                                                _teamsDifferent)) {
                                            break;
                                        }
                                        _candidateTile
                                            = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                         [_directionStep]
                                            + _tile;
                                        if (!(DAT_TileMapState.LogicLayer[_candidateTile] & 0x10000100U)
                                            && (_totalHeight = DAT_TileMapState.getTotalHeightAtTile(_candidateTile),
                                                _someY = DAT_TileMapState.scanTileY,
                                                _tileDefaultHeight <= (int)(_totalHeight + ASHT_MAX_STEP_HEIGHT)
                                                    && (_tileDefaultHeight
                                                        >= (int)(_totalHeight - ASHT_MAX_STEP_HEIGHT)))) {
                                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                .moatValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                        .moat2]
                                                .tile = _tile;
                                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                .moatValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                        .moat2]
                                                .tile2
                                                = DAT_TileMapState.directionTranslationMatrix[_someY][_directionStep]
                                                + _tile;
                                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat2++;
                                            if (DAT_TileMapState.AIZoneLayer[_tile] != 0) {
                                                _directionStep
                                                    = DAT_ViewportRenderState.translationMatrix[_someY].addXgetTile;
                                                _someLimit = 1;
                                                // Duplicated from the gate scan; _someLimit is 1 here rather than
                                                // someDistanceLimit.
                                                DAT_TileMapState.scanTileX = _tile - _directionStep;
                                                DAT_PathFindingState.floodFillAIInfoLayerFlag(
                                                    _someLimit, (uint)(DAT_TileMapState.scanTileX), (uint)(_someY), 1);
                                            }
                                            break;
                                        }
                                    }
                                    _directionStep += 2;
                                } while (_directionStep < 8);
                            }
                        } else if (0 < DAT_TileMapState.SEC_PathfindingCostTileMap1105[attackedPlayerID][_tile]
                            && (DAT_TileMapState.WallOwnerLayer[_tile] & 7) + 1 == attackedPlayerID
                            && (_totalHeight = (uint)DAT_TileMapState.DefaultHeightLayer[_tile],
                                ASHT_MIN_WALL_HEIGHT < (int)(DAT_TileMapState.HeightLayer[_tile] - _totalHeight))
                            && !_buildingID) {
                            DAT_TileMapState.scanTile = _tile;
                            DAT_TileMapState.scanTileY
                                = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                            MACRO_ASM_FILL_CARDINAL_PATH_CONNECTIONS();
                            MACRO_ASM_FILL_DIAGONAL_PATH_CONNECTIONS();
                            bool wideHit = false;
                            for (_direction = 0; _direction < 8; _direction += 2) {
                                dword _toArea = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                    playerID, (dword)((int)(DAT_TroopValueState.attackInfo.startCon)),
                                    (dword)((int)(DAT_TileMapState.specialAreasArray[_direction])), 0);
                                if (_toArea) {
                                    _directionMin1 = _direction - 1;
                                    if (_directionMin1 < 0) {
                                        _directionMin1 = 7;
                                    }
                                    _directionStep = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                        playerID, (dword)((int)(DAT_TroopValueState.attackInfo.startCon)),
                                        (dword)((int)((int)DAT_TileMapState.specialAreasArray[_direction + 1])), 0);
                                    if (_directionStep
                                        && (_directionStep
                                            = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                                playerID, (dword)((int)(DAT_TroopValueState.attackInfo.startCon)),
                                                (dword)((int)(DAT_TileMapState.specialAreasArray[_directionMin1])), 0),
                                            _directionStep != 0)
                                        && !(DAT_TileMapState.AIInfoLayer[_tile] & 0x20)) {
                                        if (1000 <= DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide2
                                            || (_teamsDifferent = this->getTileInTargetedBuildingTiles(_tile),
                                                _teamsDifferent)) {
                                            break;
                                        }
                                        _directionStep
                                            = DAT_TileMapState
                                                  .directionTranslationMatrix[DAT_TileMapState.scanTileY][_direction]
                                            + _tile;
                                        if ((DAT_TileMapState.LogicLayer[_directionStep] & 0x10000100U)
                                            || (_neighbourTotalHeight
                                                = DAT_TileMapState.getTotalHeightAtTile(_directionStep),
                                                (int)_totalHeight > (int)(_neighbourTotalHeight + ASHT_MAX_STEP_HEIGHT)
                                                    || ((int)_totalHeight
                                                        < (int)(_neighbourTotalHeight - ASHT_MAX_STEP_HEIGHT)))) {
                                            continue;
                                        }
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                            .wideValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .wide2]
                                            .tile = _tile;
                                        _directionStep = DAT_TileMapState.scanTileY;
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                            .wideValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .wide2]
                                            .tile2
                                            = DAT_TileMapState
                                                  .directionTranslationMatrix[DAT_TileMapState.scanTileY][_direction]
                                            + _tile;
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide2++;
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide1++;
                                        DAT_TileMapState.scanTileX = _tile
                                            - DAT_ViewportRenderState.translationMatrix[_directionStep].addXgetTile;
                                        DAT_PathFindingState.markWideAttackSpotSurroundings(
                                            4, (uint)(DAT_TileMapState.scanTileX), (uint)(_directionStep));
                                        wideHit = true;
                                        break;
                                    }
                                }
                            }
                            if (wideHit) {
                                continue;
                            }
                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].stone1++;
                            for (_directionStep = 0; _directionStep < 8; _directionStep += 2) {
                                _candidateTile = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                    playerID, (dword)((int)(DAT_TroopValueState.attackInfo.startCon)),
                                    (dword)((int)(DAT_TileMapState.specialAreasArray[_directionStep])), 0);
                                if (_candidateTile) {
                                    if (1000 <= DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hack2
                                        || (_teamsDifferent = this->getTileInTargetedBuildingTiles(_tile),
                                            _teamsDifferent)) {
                                        break;
                                    }
                                    _candidateTile
                                        = DAT_TileMapState
                                              .directionTranslationMatrix[DAT_TileMapState.scanTileY][_directionStep]
                                        + _tile;
                                    if (!(DAT_TileMapState.LogicLayer[_candidateTile] & 0x10000100U)
                                        && (_neighbourTotalHeight
                                            = DAT_TileMapState.getTotalHeightAtTile(_candidateTile),
                                            (int)_totalHeight <= (int)(_neighbourTotalHeight + ASHT_MAX_STEP_HEIGHT)
                                                && ((int)_totalHeight
                                                    >= (int)(_neighbourTotalHeight - ASHT_MAX_STEP_HEIGHT)))) {
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                            .hackValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .hack2]
                                            .tile = _tile;
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                            .hackValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .hack2]
                                            .tile2
                                            = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                         [_directionStep]
                                            + _tile;
                                        _directionStep = DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hack2;
                                        DAT_TileMapState
                                            .AIZoneLayer[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .hackValuesArray[_directionStep]
                                                    .tile2] = 10;
                                        _tileDefaultHeight = DAT_TileMapState.AIZoneLayer[_tile];
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hack2
                                            = _directionStep + 1;
                                        if (_tileDefaultHeight) {
                                            DAT_TileMapState.scanTileX = _tile
                                                - DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.scanTileY]
                                                      .addXgetTile;
                                            DAT_PathFindingState.floodFillAIInfoLayerFlag(
                                                DAT_TroopValueState.attackInfo.someDistanceLimit,
                                                (uint)(DAT_TileMapState.scanTileX), (uint)(DAT_TileMapState.scanTileY),
                                                1);
                                        }
                                        break;
                                    }
                                }
                            }
                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].hack1++;
                            if (!(_logic & LogicHelpers::L_CRENEL_MERLON)) {
                                _directionStep = (int)(char)DAT_TileMapState.AIZoneLayer[_tile];
                                DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale1++;
                                if ((_directionStep) && (_directionStep < DAT_TroopValueState.attackInfo.scaleZone)) {
                                    DAT_TroopValueState.attackInfo.scaleZone = _directionStep;
                                }
                                _directionStep = 0;
                                // a do loop: as a for it compiles differently (81.2% -> 76.6%)
                                do {
                                    _candidateTile = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                        playerID, (dword)((int)(DAT_TroopValueState.attackInfo.startCon)),
                                        (dword)((int)(DAT_TileMapState.specialAreasArray[_directionStep])), 0);
                                    if (_candidateTile) {
                                        if (1000 <= DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale2
                                            || (_teamsDifferent = this->getTileInTargetedBuildingTiles(_tile),
                                                _teamsDifferent)) {
                                            break;
                                        }
                                        _candidateTile
                                            = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                         [_directionStep]
                                            + _tile;
                                        if (!(DAT_TileMapState.LogicLayer[_candidateTile] & 0x10000100U)
                                            && (_neighbourTotalHeight
                                                = DAT_TileMapState.getTotalHeightAtTile(_candidateTile),
                                                (int)_totalHeight <= (int)(_neighbourTotalHeight + ASHT_MAX_STEP_HEIGHT)
                                                    && ((int)_totalHeight
                                                        >= (int)(_neighbourTotalHeight - ASHT_MAX_STEP_HEIGHT)))) {
                                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                .scaleValuesArray
                                                    [DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale2]
                                                .tile = _tile;
                                            _someY = DAT_TileMapState.scanTileY;
                                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                .scaleValuesArray
                                                    [DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale2]
                                                .tile2 = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState
                                                                 .scanTileY][_directionStep]
                                                + _tile;
                                            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale2++;
                                            // Duplicated from the gate scan: the original shared one tail block between
                                            // the two scans.
                                            if (DAT_TileMapState.AIZoneLayer[_tile] != 0) {
                                                _directionStep
                                                    = DAT_ViewportRenderState.translationMatrix[_someY].addXgetTile;
                                                _someLimit = DAT_TroopValueState.attackInfo.someDistanceLimit;
                                                DAT_TileMapState.scanTileX = _tile - _directionStep;
                                                DAT_PathFindingState.floodFillAIInfoLayerFlag(
                                                    _someLimit, (uint)(DAT_TileMapState.scanTileX), (uint)(_someY), 1);
                                            }
                                            break;
                                        }
                                    }
                                    _directionStep += 2;
                                } while (_directionStep < 8);
                            }
                        }
                    } else {
                        _totalHeight = (uint)DAT_TileMapState.DefaultHeightLayer[_tile];
                        if (DAT_BuildingDefinedData
                                .IsGateOrTowerArray[DAT_BuildingsState.buildings[(short)_buildingID].buildingType]) {
                            if (0 < DAT_TileMapState.SEC_PathfindingCostTileMap1105[attackedPlayerID][_tile]) {
                                _pValueCount = &DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gate1;
                                *_pValueCount = (int)((undefined*)(*_pValueCount + 1));
                                _pPathConnectionBase = (undefined*)(DAT_TileMapState.ptr_SpecialAreasArray);
                                _pSpecialAreasBase = (undefined*)(DAT_TileMapState.ptr_PathConnectionLayer);
                                DAT_TileMapState.scanTileY
                                    = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                                DAT_TileMapState.scanTile = _tile;
                                DAT_TileMapState.scanTileX = _tile
                                    - DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.scanTileY].addXgetTile;
                                MACRO_ASM_FILL_CARDINAL_PATH_CONNECTIONS();
                                _directionStep = 0;
                                // The decompiler encoded this scan as a label plus a fragment after the tile
                                // loop: its "break" was the back edge and falling off the end left the scan.
                                for (_directionStep = 0; _directionStep < 8; _directionStep += 2) {
                                    if (DAT_TileMapState.specialAreasArray[_directionStep]
                                        != DAT_TroopValueState.attackInfo.startCon) {
                                        continue;
                                    }
                                    if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesCount < 1000
                                        && (_teamsDifferent = this->getTileInTargetedBuildingTiles(_tile),
                                            !_teamsDifferent)) {
                                        _candidateTile
                                            = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                         [_directionStep]
                                            + _tile;
                                        if ((DAT_TileMapState.LogicLayer[_candidateTile] & 0x10000100U)
                                            || (_neighbourTotalHeight
                                                = DAT_TileMapState.getTotalHeightAtTile(_candidateTile),
                                                (int)_totalHeight > (int)(_neighbourTotalHeight + ASHT_MAX_STEP_HEIGHT)
                                                    || ((int)_totalHeight
                                                        < (int)(_neighbourTotalHeight - ASHT_MAX_STEP_HEIGHT)))) {
                                            continue;
                                        }
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                            .gateValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .gateValuesCount]
                                            .tile = _tile;
                                        _someY = DAT_TileMapState.scanTileY;
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                            .gateValuesArray[DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .gateValuesCount]
                                            .tile2
                                            = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                         [_directionStep]
                                            + _tile;
                                        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesCount
                                            = DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesCount
                                            + 1;
                                        if (DAT_TileMapState.AIZoneLayer[_tile] != 0) {
                                            _directionStep
                                                = DAT_ViewportRenderState.translationMatrix[_someY].addXgetTile;
                                            _someLimit = DAT_TroopValueState.attackInfo.someDistanceLimit;
                                            DAT_TileMapState.scanTileX = _tile - _directionStep;
                                            DAT_PathFindingState.floodFillAIInfoLayerFlag(
                                                _someLimit, (uint)(DAT_TileMapState.scanTileX), (uint)(_someY), 1);
                                        }
                                    }
                                    break;
                                }
                            }
                        } else {
                            if (DAT_BuildingDefinedData.BuildingTypeHasHealth
                                    [DAT_BuildingsState.buildings[(short)_buildingID].buildingType]
                                != 0) {
                                if (!(DAT_TileMapState.LogicLayer[_tile] & 0xf000000U)) {
                                    DAT_TileMapState.scanTile = _tile;
                                    DAT_TileMapState.scanTileY
                                        = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                                    _pValueCount = &DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town1;
                                    *_pValueCount = (int)((undefined*)(*_pValueCount + 1));
                                    _pPathConnectionBase = (undefined*)(DAT_TileMapState.ptr_SpecialAreasArray);
                                    _pSpecialAreasBase = (undefined*)(DAT_TileMapState.ptr_PathConnectionLayer);
                                    MACRO_ASM_FILL_CARDINAL_PATH_CONNECTIONS();
                                    for (_directionStep = 0; _directionStep < 8; _directionStep += 2) {
                                        if (DAT_TileMapState.specialAreasArray[_directionStep]
                                            == DAT_TroopValueState.attackInfo.startCon) {
                                            if (1000 <= DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town2
                                                || (_teamsDifferent = this->getTileInTargetedBuildingTiles(_tile),
                                                    _teamsDifferent)) {
                                                break;
                                            }
                                            uint _heightTown = DAT_TileMapState.getTotalHeightAtTile(
                                                DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                           [_directionStep]
                                                + _tile);
                                            if ((int)_totalHeight <= (int)(_heightTown + ASHT_MAX_STEP_HEIGHT)
                                                && (int)_totalHeight >= (int)(_heightTown - ASHT_MAX_STEP_HEIGHT)) {
                                                DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .townValuesArray
                                                        [DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town2]
                                                    .tile = _tile;
                                                DAT_TroopValueState.attackInfo.playerInfo[playerID - 1]
                                                    .townValuesArray
                                                        [DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town2]
                                                    .tile2 = DAT_TileMapState
                                                                 .directionTranslationMatrix[DAT_TileMapState.scanTileY]
                                                                                            [_directionStep]
                                                    + _tile;
                                                DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town2++;
                                                break;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if ((_logic & LogicHelpers::L_KEEP_NON_MANOR_HOUSE)) {
                                    _area = (short)DAT_TileMapState.PathConnectionLayer[_tile];
                                    _buildingID = DAT_TileMapState.BuildingLayer[_tile];
                                    if (0 < DAT_TileMapState.SEC_PathfindingCostTileMap1105[attackedPlayerID][_tile]) {
                                        _teamsDifferent = this->attackInfoHasHigh2Building((short)_buildingID);
                                        if ((!_teamsDifferent)
                                            && (_teamsDifferent = this->attackInfoHasArch2Building((short)_buildingID),
                                                !_teamsDifferent)) {
                                            DAT_TileMapState.scanTile = _tile;
                                            DAT_TileMapState.scanTileY
                                                = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                                            MACRO_ASM_FILL_CARDINAL_AI_ZONES();
                                            _specialArea = 0;
                                            short* _pSpecialArea = DAT_TileMapState.specialAreasArray;
                                            do {
                                                if (*_pSpecialArea != 0) {
                                                    _specialArea = (int)*_pSpecialArea;
                                                }
                                                _pSpecialArea += 2;
                                            } while ((int)_pSpecialArea < (int)&DAT_TileMapState.specialAreasArray[8]);
                                            if (0 < _specialArea) {
                                                DAT_BuildingsState.buildings[(short)_buildingID].adjacentSpecialArea
                                                    = (short)_specialArea;
                                                _teamsDifferent = DAT_BuildingsState.hasHumanPlayerUnitsOnBuilding(
                                                    (short)_buildingID);
                                                if (_teamsDifferent) {
                                                    DAT_TroopValueState.attackInfo.high1++;
                                                    if (DAT_TroopValueState.attackInfo.high2 < 1000
                                                        && (_directionStep = DAT_PathFindingState
                                                                .calculateCanPlayerUnitsNavigateToAreaFromArea(playerID,
                                                                    (dword)((
                                                                        int)(DAT_TroopValueState.attackInfo.startCon)),
                                                                    (dword)_area, 0),
                                                            _directionStep != 0)) {
                                                        DAT_TroopValueState.attackInfo
                                                            .high2ValuesArray[DAT_TroopValueState.attackInfo.high2]
                                                            .buildingID = (short)_buildingID;
                                                        DAT_TroopValueState.attackInfo
                                                            .high2ValuesArray[DAT_TroopValueState.attackInfo.high2]
                                                            .tile2 = _tile;
                                                        DAT_TroopValueState.attackInfo
                                                            .high2ValuesArray[DAT_TroopValueState.attackInfo.high2]
                                                            .tile = _tile;
                                                        DAT_TroopValueState.attackInfo.high2++;
                                                    }
                                                } else {
                                                    DAT_TroopValueState.attackInfo.arch1++;
                                                    if (DAT_TroopValueState.attackInfo.arch2 < 1000
                                                        && (_directionStep = DAT_PathFindingState
                                                                .calculateCanPlayerUnitsNavigateToAreaFromArea(playerID,
                                                                    (dword)((
                                                                        int)(DAT_TroopValueState.attackInfo.startCon)),
                                                                    (dword)_area, 0),
                                                            _directionStep != 0)) {
                                                        DAT_TroopValueState.attackInfo
                                                            .arch2ValuesArray[DAT_TroopValueState.attackInfo.arch2]
                                                            .buildingID = (short)_buildingID;
                                                        DAT_TroopValueState.attackInfo
                                                            .arch2ValuesArray[DAT_TroopValueState.attackInfo.arch2]
                                                            .tile2 = _tile;
                                                        DAT_TroopValueState.attackInfo
                                                            .arch2ValuesArray[DAT_TroopValueState.attackInfo.arch2]
                                                            .tile = _tile;
                                                        DAT_TroopValueState.attackInfo.arch2++;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

    }
}
}
