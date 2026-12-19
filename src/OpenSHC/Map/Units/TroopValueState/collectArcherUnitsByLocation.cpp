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

        // FUNCTION: STRONGHOLDCRUSADER 0x0051CA50
        void TroopValueState::collectArcherUnitsByLocation()
        {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.unitIDArray_0x2b57c), 0,
                DAT_TroopValueState.attackInfo.unitIDArray_0x2b57c);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.tileArray_0x2bd50), 0,
                DAT_TroopValueState.attackInfo.tileArray_0x2bd50);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.unitIDArray_0x2c070), 0,
                DAT_TroopValueState.attackInfo.unitIDArray_0x2c070);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.uidArray_0x2c200), 0,
                DAT_TroopValueState.attackInfo.uidArray_0x2c200);
            DAT_TroopValueState.attackInfo.unitIDIndex_0x2bd4c = 0;
            DAT_TroopValueState.attackInfo.unitIDIndex_0x2c520 = 0;
            for (int _unitID = 1; _unitID < DAT_UnitsState.maxUnitCount; ++_unitID) {
                if (DAT_UnitsState.units[_unitID].logicalState != Map::Units::ULS_INVISIBLE
                    && this->getPlayerNot1AndHasKeep(DAT_UnitsState.units[_unitID].owner)
                    && (DAT_UnitsState.units[_unitID].unitType == Map::Units::UT_E_ARCHER
                        || DAT_UnitsState.units[_unitID].unitType == Map::Units::UT_E_XBOW)) {
                    if (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[_unitID].tile]
                        & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) {
                        if (DAT_TroopValueState.attackInfo.unitIDIndex_0x2c520
                            < countof(DAT_TroopValueState.attackInfo.tileArray_0x2bd50)) {
                            int const _tribeID = DAT_UnitsState.units[_unitID].tribeID;
                            if (_tribeID == 0 || DAT_TribesState.tribes[_tribeID].isRallyingUnk == 0) {
                                DAT_TroopValueState.attackInfo
                                    .tileArray_0x2bd50[DAT_TroopValueState.attackInfo.unitIDIndex_0x2c520]
                                    = DAT_UnitsState.units[_unitID].tile;
                                DAT_TroopValueState.attackInfo
                                    .uidArray_0x2c200[DAT_TroopValueState.attackInfo.unitIDIndex_0x2c520]
                                    = DAT_UnitsState.units[_unitID].uid;
                                DAT_TroopValueState.attackInfo
                                    .unitIDArray_0x2c070[DAT_TroopValueState.attackInfo.unitIDIndex_0x2c520] = _unitID;
                                DAT_TroopValueState.attackInfo.unitIDIndex_0x2c520++;
                            }
                        }
                    } else {
                        if (DAT_TroopValueState.attackInfo.unitIDIndex_0x2bd4c
                            < countof(DAT_TroopValueState.attackInfo.unitIDArray_0x2b57c)) {
                            DAT_TribesState.removeUnitFromTribe(_unitID, DAT_UnitsState.units[_unitID].tribeID);
                            DAT_TroopValueState.attackInfo
                                .unitIDArray_0x2b57c[DAT_TroopValueState.attackInfo.unitIDIndex_0x2bd4c] = _unitID;
                            DAT_TroopValueState.attackInfo.unitIDIndex_0x2bd4c++;
                        }
                    }
                }
            }
        }

    }
}
}
