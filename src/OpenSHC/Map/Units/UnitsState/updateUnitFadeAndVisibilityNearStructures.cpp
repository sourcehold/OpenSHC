#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534170
        // FUNCTION: STRONGHOLDCRUSADER 0x00533D50
        void UnitsState::updateUnitFadeAndVisibilityNearStructures(int unitID)
        {
            int _fadeType = 0;
            BOOLEnum _isOnDefensiveStructure = FALSE;
            int _towerFadeType = 0;
            int _gateFadeType = 0;
            int _tile = DAT_UnitsState.units[unitID].tile;
            int const buildingID = DAT_TileMapState.BuildingLayer[_tile];
            uint _logicFlags = DAT_TileMapState.LogicLayer[_tile];
            if (DAT_UnitsState.units[unitID].gatePassageCountdown != 0) {
                --DAT_UnitsState.units[unitID].gatePassageCountdown;
            }
            if (buildingID != 0) {
                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case OpenSHC::Map::Buildings::BT_TOWER1:
                    _towerFadeType = 1;
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER2:
                    _towerFadeType = 2;
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER3:
                    _towerFadeType = 3;
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER4:
                case OpenSHC::Map::Buildings::BT_TOWER5:
                    _towerFadeType = 4;
                    break;
                case OpenSHC::Map::Buildings::BT_WOODGATE1:
                    _gateFadeType = 10;
                    break;
                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                    _gateFadeType = 11;
                    break;
                }
            } else if ((_logicFlags & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                _isOnDefensiveStructure = TRUE;
            }
            if (DAT_UnitsState.units[unitID].previousStructureKind == 2 && _isOnDefensiveStructure) {
                _fadeType = 1;
            }
            if (DAT_UnitsState.units[unitID].previousStructureKind == 1 && _towerFadeType != 0) {
                _fadeType = _towerFadeType;
            }
            if (DAT_UnitsState.units[unitID].previousStructureKind == 0 && _gateFadeType != 0) {
                if ((DAT_TileMapState.LogicLayer[DAT_UnitsState.units[unitID].destinationTilePosition]
                        & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        != 0
                    || DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState
                            .buildings[DAT_TileMapState
                                    .BuildingLayer[DAT_UnitsState.units[unitID].destinationTilePosition]]
                            .buildingType]) {
                    _fadeType = _gateFadeType;
                }
            }
            if (_gateFadeType != 0) {
                int const destinationBuildingID
                    = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[unitID].destinationTilePosition];
                uint const destinationFlags
                    = DAT_TileMapState.LogicLayer[DAT_UnitsState.units[unitID].destinationTilePosition];
                if ((destinationFlags & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0
                    && (destinationFlags & LogicHelpers::L_STOCKPILE) == 0) {
                    DAT_UnitsState.units[unitID].gatePassageCountdown = 0;
                } else if (DAT_BuildingDefinedData
                               .IsGateOrTowerArray[DAT_BuildingsState.buildings[destinationBuildingID].buildingType]) {
                    DAT_UnitsState.units[unitID].gatePassageCountdown = 0;
                } else {
                    DAT_UnitsState.units[unitID].gatePassageCountdown = 10;
                }
            }
            if (_isOnDefensiveStructure) {
                DAT_UnitsState.units[unitID].previousStructureKind = 1;
            } else if (_towerFadeType != 0) {
                DAT_UnitsState.units[unitID].previousStructureKind = 2;
            } else if (_gateFadeType != 0) {
                DAT_UnitsState.units[unitID].previousStructureKind = 3;
            } else {
                DAT_UnitsState.units[unitID].previousStructureKind = 0;
            }
            // 0 is stored in both arms (one arm behind an || loses the match)
            if (DAT_UnitsState.units[unitID].gatePassageCountdown != 0) {
                if ((DAT_TileMapState.MiscDisplayLayer[DAT_UnitsState.units[unitID].nextTile]
                        & LogicHelpers::MD_BATCHED_SPRITES)
                    == 0) {
                    if ((DAT_TileMapState.MiscDisplayLayer[DAT_UnitsState.units[unitID].stepStartTile]
                            & LogicHelpers::MD_BATCHED_SPRITES)
                        != 0) {
                        DAT_UnitsState.units[unitID].vanish = 15;
                    } else if (DAT_UnitsState.units[unitID].vanish <= 0) {
                        DAT_UnitsState.units[unitID].vanish = 1;
                    }
                } else {
                    DAT_UnitsState.units[unitID].vanish = 0;
                }
            } else {
                DAT_UnitsState.units[unitID].vanish = 0;
            }
            if (_fadeType != 0) {
                DAT_UnitsState.units[unitID].fadeType = _fadeType;
                DAT_UnitsState.units[unitID].fadeCounter = 0;
            }
        }

    }
}
}
