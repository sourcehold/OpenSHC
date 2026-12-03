#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0053A070
        BOOLEnum UnitsState::isWorkerAtProductionIdleState(int unitID)
        {
            int const _state = this->units[unitID].state.generic;
            // one arm per type (one arm per state loses the match)
            switch (this->units[unitID].unitType) {
            case OpenSHC::Map::Units::UT_WOODCUTTER:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_FLETCHER:
                if (_state == OpenSHC::Map::Units::States::US_LOOK_AROUNDUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_HUNTER:
                if (_state == OpenSHC::Map::Units::States::US_AIM_WEAPONUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_QUARRYWORKER:
                if (_state == OpenSHC::Map::Units::States::US_STATE_3Unk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_QUARRYOX:
                if (_state == OpenSHC::Map::Units::States::US_IDLEUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_PITCHMAN:
                if (_state == OpenSHC::Map::Units::States::US_STATE_3Unk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_WHEATFARMER:
                if (_state == OpenSHC::Map::Units::States::US_UNKNOWN_10) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_HOPSFARMER:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_APPLEFARMER:
                if (_state == OpenSHC::Map::Units::States::US_LOOK_AROUNDUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_DAIRYFARMER:
                if (_state == OpenSHC::Map::Units::States::US_AIM_WEAPONUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_MILLER:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_BAKER:
                if (_state == OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_BREWER:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_POLETURNER:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_SMITH:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_ARMORER:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_TANNER:
                if (_state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_TRANSPORTMINER:
                if (_state == OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk) {
                    return TRUE;
                }
                break;
            }
            return FALSE;
        }

    }
}
}
