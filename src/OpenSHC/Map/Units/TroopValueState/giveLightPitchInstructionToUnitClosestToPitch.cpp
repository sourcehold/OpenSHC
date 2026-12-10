#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051BF70
        BOOLEnum TroopValueState::giveLightPitchInstructionToUnitClosestToPitch(int tile)
        {
            int _ditchID
                = MACRO_CALL_MEMBER(Map::TileMapState_Func::getPitchDitchIDForTile, DAT_TileMapState::ptr)(tile);
            int _minUnitID = 0;
            int _minDistance = 100000000;
            for (int _unitID = 1; _unitID < DAT_UnitsState::instance.maxUnitCount; _unitID++) {
                if (DAT_UnitsState::instance.units[_unitID].logicalState == Map::Units::ULS_INVISIBLE) {
                    continue;
                }
                if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getPlayerNot1AndHasKeep, this)(
                        DAT_UnitsState::instance.units[_unitID].owner)) {
                    continue;
                }
                if ((DAT_UnitsState::instance.units[_unitID].unitType == Map::Units::UT_E_ARCHER
                        || DAT_UnitsState::instance.units[_unitID].unitType == Map::Units::UT_A_ARCHER)
                    && !DAT_UnitsState::instance.units[_unitID].dying
                    && DAT_UnitsState::instance.units[_unitID].field_0x40d
                    && DAT_UnitsState::instance.units[_unitID].targetingType != Map::Units::UIT_LIGHT_PITCH) {
                    int const _ditchY = DAT_TileMapState::instance.pitchDitches[_ditchID].y;
                    int const _ditchX = DAT_TileMapState::instance.pitchDitches[_ditchID].x;
                    int const _unitY = _ditchY - DAT_UnitsState::instance.units[_unitID].y;
                    int const _unitX = _ditchX - DAT_UnitsState::instance.units[_unitID].x;
                    int _distancePyth = _unitX * _unitX + _unitY * _unitY;
                    if (_distancePyth > 2500) {
                        continue;
                    }
                    int const _shot = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::arrowShootingRelated,
                        DAT_EntityState::ptr)(DAT_UnitsState::instance.units[_unitID].microXPosition,
                        DAT_UnitsState::instance.units[_unitID].microYPosition,
                        DAT_UnitsState::instance.units[_unitID].buildingHeight + 30
                            + DAT_UnitsState::instance.units[_unitID].terrainOrClimbHeight,
                        _ditchX * 8 + 4, _ditchY * 8 + 4,
                        DAT_TileMapState::instance.HeightLayer[DAT_TileMapState::instance.pitchDitches[_ditchID].tile]);
                    if (0 < _shot && _distancePyth < _minDistance) {
                        _minDistance = _distancePyth;
                        _minUnitID = _unitID;
                    }
                }
            }
            if (!_minUnitID) {
                return FALSE;
            }
            DAT_UnitsState::instance.units[_minUnitID].shootTargetMicroX
                = DAT_TileMapState::instance.pitchDitches[_ditchID].x * 8 + 4;
            DAT_UnitsState::instance.units[_minUnitID].shootTargetMicroY
                = DAT_TileMapState::instance.pitchDitches[_ditchID].y * 8 + 4;
            DAT_UnitsState::instance.units[_minUnitID].shootTargetZ
                = DAT_TileMapState::instance.HeightLayer[DAT_TileMapState::instance.pitchDitches[_ditchID].tile];
            DAT_UnitsState::instance.units[_minUnitID].targetID_OR_targetBuildingID = _ditchID;
            int _ditchUID = DAT_TileMapState::instance.pitchDitches[_ditchID].uid;
            DAT_UnitsState::instance.units[_minUnitID].shootTargetedUnit = -1;
            DAT_UnitsState::instance.units[_minUnitID]
                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID = _ditchUID;
            DAT_UnitsState::instance.units[_minUnitID].field_0x3c5 = 34;
            DAT_UnitsState::instance.units[_minUnitID].targetingType = Map::Units::UIT_LIGHT_PITCH;
            DAT_UnitsState::instance.units[_minUnitID].field_0x3f8 = 0;
            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                DAT_UnitsState::ptr)(_minUnitID);
            DAT_UnitsState::instance.units[_minUnitID].state.generic = Map::Units::States::US_FIRE_WEAPONUnk;
            DAT_UnitsState::instance.units[_minUnitID].field_0x40e = true;
            return TRUE;
        }

    }
}
}
