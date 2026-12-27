#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;
        using Map::Buildings::BuildingType;
        using Map::Buildings::BuildingTypeShort;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using Map::Units::Instructions::UnitMatchSpeedEnum;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051CB80
        // FUNCTION: STRONGHOLDCRUSADER 0x0051C800
        void TroopValueState::commandUnitsToMoveToKeep()
        {
            uint y1;
            uint x1;
            int _playerID = DAT_TroopValueState.attackInfo.defendingPlayerID;
            uint _keep = DAT_GameState.playerDataArray[_playerID].buildingEntryInfos[Game::Player::Enums::BEIE_KEEP].id;
            if (0 < (int)_keep) {
                BuildingTypeShort _buildingType = DAT_BuildingsState.buildings[_keep].buildingType;
                if (_buildingType == Map::Buildings::BT_MANORHOUSE) {
                    x1 = (int)(short)DAT_BuildingsState.buildings[_keep].x + 3;
                    y1 = (int)(short)DAT_BuildingsState.buildings[_keep].y + 8;
                } else if (_buildingType == Map::Buildings::BT_STONEKEEP) {
                    x1 = (int)(short)DAT_BuildingsState.buildings[_keep].x + 3;
                    y1 = (int)(short)DAT_BuildingsState.buildings[_keep].y + 3;
                } else if (_buildingType == Map::Buildings::BT_STRONGHOLD) {
                    x1 = (int)(short)DAT_BuildingsState.buildings[_keep].x + 3;
                    y1 = (int)(short)DAT_BuildingsState.buildings[_keep].y + 3;
                } else if (_buildingType == Map::Buildings::BT_KEEPFOUR) {
                    x1 = (int)(short)DAT_BuildingsState.buildings[_keep].x + 4;
                    y1 = (int)(short)DAT_BuildingsState.buildings[_keep].y + 4;
                } else if (_buildingType == Map::Buildings::BT_KEEPFIVE) {
                    x1 = (int)(short)DAT_BuildingsState.buildings[_keep].x + 5;
                    y1 = (int)(short)DAT_BuildingsState.buildings[_keep].y + 5;
                } else {
                    return;
                }
                int _swordsTribe = DAT_TribesState.createTribe(DAT_TroopValueState.attackInfo.defendingPlayerID, 0);
                DAT_TribesState.tribes[_swordsTribe].tribeType = AI::Tribes::AITT_SWORDSMEN;
                int _archersTribe = DAT_TribesState.createTribe(_playerID, 0);
                DAT_TribesState.tribes[_archersTribe].tribeType = AI::Tribes::AITT_ARCHERS;
                for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                    if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_INVISIBLE) {
                        continue;
                    }
                    if (!this->getPlayerNot1AndHasKeep(DAT_UnitsState.units[unitID].owner)) {
                        continue;
                    }
                    if (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_MACE
                        && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_SWORD
                        && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_SPEAR) {
                        if (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_ARCHER
                            && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_XBOW) {
                            continue;
                        }
                        if (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[unitID].tile] & 0x10000100U) {
                            continue;
                        }
                    }
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, x1, y1);
                    if (DAT_DirectionAlgorithmState.distanceHigh >= KDD_GATHER_DISTANCE) {
                        continue;
                    }
                    DAT_TribesState.removeUnitFromTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
                    if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_E_SWORD) {
                        DAT_TribesState.addUnitToTribe(unitID, _swordsTribe);
                    } else {
                        DAT_TribesState.addUnitToTribe(unitID, _archersTribe);
                    }
                }
                if (DAT_TribesState.tribes[_swordsTribe].size <= 0) {
                    DAT_TribesState.tribes[_swordsTribe].tribeState = 3;
                } else {
                    DAT_TribesState.giveTribeMoveInstruction(
                        _swordsTribe, x1, y1 + 1, 0, 0, Map::Units::Instructions::UMSE_0);
                }
                if (DAT_TribesState.tribes[_archersTribe].size <= 0) {
                    DAT_TribesState.tribes[_archersTribe].tribeState = 3;
                } else {
                    DAT_TribesState.giveTribeMoveInstruction(
                        _archersTribe, x1, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                }
            }
        }

    }
}
}
