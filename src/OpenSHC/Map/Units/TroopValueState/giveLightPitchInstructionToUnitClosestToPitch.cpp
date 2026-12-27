#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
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

        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C2F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051BF70
        BOOLEnum TroopValueState::giveLightPitchInstructionToUnitClosestToPitch(int tile)
        {
            int _ditchID = DAT_TileMapState.getPitchDitchIDForTile(tile);
            int _minUnitID = 0;
            int _minDistance = 100000000;
            int _unitID = 1;
            if (1 < DAT_UnitsState.maxUnitCount) {
                Unit* _pUnit = &DAT_UnitsState.units[1];
                do {
                    if (_pUnit->logicalState != Map::Units::ULS_INVISIBLE
                        && this->getPlayerNot1AndHasKeep((int)_pUnit->owner)
                        && (_pUnit->unitType == Map::Units::UT_E_ARCHER
                            || (_pUnit->unitType == Map::Units::UT_A_ARCHER))
                        && !_pUnit->dying && _pUnit->isNearBrazier != false
                        && _pUnit->targetingType != Map::Units::UIT_LIGHT_PITCH) {
                        int const _ditchY = (int)DAT_TileMapState.pitchDitches[_ditchID].y;
                        int const _ditchX = (int)DAT_TileMapState.pitchDitches[_ditchID].x;
                        int const _unitY = _ditchY - _pUnit->y;
                        int const _unitX = _ditchX - _pUnit->x;
                        int _distancePyth = _unitX * _unitX + _unitY * _unitY;
                        if (_distancePyth <= PTLT_ARCHER_MAX_DISTANCE_SQUARED
                            && 0 < DAT_EntityState.computeLineOfSightDistanceEitherDirection(
                                   (int)_pUnit->microXPosition, (int)(_pUnit->microYPosition),
                                   (int)(_pUnit->buildingHeight + 30 + _pUnit->terrainOrClimbHeight), _ditchX * 8 + 4,
                                   _ditchY * 8 + 4,
                                   (int)(DAT_TileMapState.HeightLayer[DAT_TileMapState.pitchDitches[_ditchID].tile]))
                            && _distancePyth < _minDistance) {
                            _minDistance = _distancePyth;
                            _minUnitID = _unitID;
                        }
                    }
                    _unitID++;
                    _pUnit++;
                } while (_unitID < DAT_UnitsState.maxUnitCount);
            }
            if (!_minUnitID) {
                return 0;
            }
            DAT_UnitsState.units[_minUnitID].shootTargetMicroX = DAT_TileMapState.pitchDitches[_ditchID].x * 8 + 4;
            DAT_UnitsState.units[_minUnitID].shootTargetMicroY = DAT_TileMapState.pitchDitches[_ditchID].y * 8 + 4;
            DAT_UnitsState.units[_minUnitID].shootTargetZ
                = DAT_TileMapState.HeightLayer[DAT_TileMapState.pitchDitches[_ditchID].tile];
            DAT_UnitsState.units[_minUnitID].targetID_OR_targetBuildingID = (short)_ditchID;
            DAT_UnitsState.units[_minUnitID].shootTargetedUnit = -1;
            DAT_UnitsState.units[_minUnitID]
                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                = DAT_TileMapState.pitchDitches[_ditchID].uid;
            DAT_UnitsState.units[_minUnitID].queuedInstructionType = 34;
            DAT_UnitsState.units[_minUnitID].targetingType = Map::Units::UIT_LIGHT_PITCH;
            DAT_UnitsState.units[_minUnitID].field_0x3f8 = 0;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(_minUnitID);
            // the arabian archer's USAA_SHOOTING has the same value
            DAT_UnitsState.units[_minUnitID].state.crusaderArcher = Map::Units::States::USCA_SHOOTING;
            DAT_UnitsState.units[_minUnitID].forceShotPending = true;
            return 1;
        }

    }
}
}
