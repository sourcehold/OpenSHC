#include "../TroopValueState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051CDD0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051CA50
        void TroopValueState::collectArcherUnitsByLocation()
        {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.reserveArcherUnitIDs), 0,
                DAT_TroopValueState.attackInfo.reserveArcherUnitIDs);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.archerPostTiles), 0,
                DAT_TroopValueState.attackInfo.archerPostTiles);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.archerPostUnitIDs), 0,
                DAT_TroopValueState.attackInfo.archerPostUnitIDs);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.archerPostUIDs), 0,
                DAT_TroopValueState.attackInfo.archerPostUIDs);
            DAT_TroopValueState.attackInfo.reserveArcherCount = 0;
            DAT_TroopValueState.attackInfo.archerPostCount = 0;
            for (int _unitID = 1; _unitID < DAT_UnitsState.maxUnitCount; ++_unitID) {
                if (DAT_UnitsState.units[_unitID].logicalState != Map::Units::ULS_INVISIBLE
                    && this->getPlayerNot1AndHasKeep(DAT_UnitsState.units[_unitID].owner)
                    && (DAT_UnitsState.units[_unitID].unitType == Map::Units::UT_E_ARCHER
                        || DAT_UnitsState.units[_unitID].unitType == Map::Units::UT_E_XBOW)) {
                    if (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[_unitID].tile]
                        & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) {
                        if (DAT_TroopValueState.attackInfo.archerPostCount
                            < countof(DAT_TroopValueState.attackInfo.archerPostTiles)) {
                            int const _tribeID = DAT_UnitsState.units[_unitID].tribeID;
                            if (_tribeID == 0 || DAT_TribesState.tribes[_tribeID].rallyMode == 0) {
                                DAT_TroopValueState.attackInfo
                                    .archerPostTiles[DAT_TroopValueState.attackInfo.archerPostCount]
                                    = DAT_UnitsState.units[_unitID].tile;
                                DAT_TroopValueState.attackInfo
                                    .archerPostUIDs[DAT_TroopValueState.attackInfo.archerPostCount]
                                    = DAT_UnitsState.units[_unitID].uid;
                                DAT_TroopValueState.attackInfo
                                    .archerPostUnitIDs[DAT_TroopValueState.attackInfo.archerPostCount] = _unitID;
                                DAT_TroopValueState.attackInfo.archerPostCount++;
                            }
                        }
                    } else {
                        if (DAT_TroopValueState.attackInfo.reserveArcherCount
                            < countof(DAT_TroopValueState.attackInfo.reserveArcherUnitIDs)) {
                            DAT_TribesState.removeUnitFromTribe(_unitID, DAT_UnitsState.units[_unitID].tribeID);
                            DAT_TroopValueState.attackInfo
                                .reserveArcherUnitIDs[DAT_TroopValueState.attackInfo.reserveArcherCount] = _unitID;
                            DAT_TroopValueState.attackInfo.reserveArcherCount++;
                        }
                    }
                }
            }
        }

    }
}
}
