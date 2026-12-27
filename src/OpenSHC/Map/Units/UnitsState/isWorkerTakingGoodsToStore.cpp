#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053A490
        // FUNCTION: STRONGHOLDCRUSADER 0x0053A070
        BOOLEnum UnitsState::isWorkerTakingGoodsToStore(int unitID)
        {
            int const _state = this->units[unitID].state.generic;
            // one arm per type (one arm per state loses the match)
            switch (this->units[unitID].unitType) {
            case OpenSHC::Map::Units::UT_WOODCUTTER:
                if (_state == OpenSHC::Map::Units::States::USWC_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_FLETCHER:
                if (_state == OpenSHC::Map::Units::States::USF_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_HUNTER:
                if (_state == OpenSHC::Map::Units::States::USH_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_QUARRYWORKER:
                if (_state == OpenSHC::Map::Units::States::USQW_ESCORTING_OX_TO_STOCKPILE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_QUARRYOX:
                if (_state == OpenSHC::Map::Units::States::USOX_CARRYING_STONE_TO_STOCKPILE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_PITCHMAN:
                if (_state == OpenSHC::Map::Units::States::USPM_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_WHEATFARMER:
                if (_state == OpenSHC::Map::Units::States::USWF_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_HOPSFARMER:
                if (_state == OpenSHC::Map::Units::States::USHF_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_APPLEFARMER:
                if (_state == OpenSHC::Map::Units::States::USAF_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_DAIRYFARMER:
                if (_state == OpenSHC::Map::Units::States::USDF_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_MILLER:
                if (_state == OpenSHC::Map::Units::States::USM_TAKING_GOODS_TO_STORE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_BAKER:
                if (_state == OpenSHC::Map::Units::States::USB_TAKING_BREAD_TO_GRANARY) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_BREWER:
                if (_state == OpenSHC::Map::Units::States::USBR_TAKING_ALE_TO_STOCKPILE) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_POLETURNER:
                if (_state == OpenSHC::Map::Units::States::USPT_TAKING_WEAPON_TO_ARMORY) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_SMITH:
                if (_state == OpenSHC::Map::Units::States::USBS_TAKING_WEAPON_TO_ARMORY) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_ARMORER:
                if (_state == OpenSHC::Map::Units::States::USAR_TAKING_ARMOR_TO_ARMORY) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_TANNER:
                if (_state == OpenSHC::Map::Units::States::USTN_TAKING_ARMOR_TO_ARMORY) {
                    return TRUE;
                }
                break;
            case OpenSHC::Map::Units::UT_TRANSPORTMINER:
                if (_state == OpenSHC::Map::Units::States::USIF_TAKING_IRON_TO_STOCKPILE) {
                    return TRUE;
                }
                break;
            }
            return FALSE;
        }

    }
}
}
