#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Baker.hpp"
#include "OpenSHC/Map/Units/States/UnitState_DairyFarmer.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Fletcher.hpp"
#include "OpenSHC/Map/Units/States/UnitState_HopsFarmer.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Hunter.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Miller.hpp"
#include "OpenSHC/Map/Units/States/UnitState_QuarryWorker.hpp"
#include "OpenSHC/Map/Units/States/UnitState_WheatFarmer.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Woodcutter.hpp"
#include "OpenSHC/Map/Units/States/WorkerBlockingState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053A570
        // FUNCTION: STRONGHOLDCRUSADER 0x0053A150
        int UnitsState::getWorkerBlockingStateIfStuck(int unitID)
        {
            int _state = this->units[unitID].state.generic;
            if (this->units[unitID].dying) {
                return OpenSHC::Map::Units::States::WBS_NONE;
            }
            switch (this->units[unitID].unitType) {
            case OpenSHC::Map::Units::UT_WOODCUTTER:
                if (_state == OpenSHC::Map::Units::States::USWC_AWAITING_STORE_SPACE) {
                    return OpenSHC::Map::Units::States::WBS_STOCKPILE_FULL;
                }
                if (_state == OpenSHC::Map::Units::States::USWC_RESTING) {
                    if (DAT_LandscapeState.findTree(
                            this->units[unitID].owner, this->units[unitID].x, this->units[unitID].y)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_TREES;
                }
                break;
            case OpenSHC::Map::Units::UT_FLETCHER:
                switch (_state) {
                case OpenSHC::Map::Units::States::USF_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_ARMOURY_FULL;
                case OpenSHC::Map::Units::States::USF_RESTING:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_WOOD, 1, this->units[unitID].owner)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_WOOD;
                }
                break;
            case OpenSHC::Map::Units::UT_HUNTER:
                if (_state == OpenSHC::Map::Units::States::USH_AWAITING_STORE_SPACE) {
                    return OpenSHC::Map::Units::States::WBS_GRANARY_FULL;
                }
                if (_state == OpenSHC::Map::Units::States::USH_RESTING) {
                    if (this->findNearestShootableDeer(unitID) != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_DEER;
                }
                break;
            case OpenSHC::Map::Units::UT_QUARRYWORKER:
            case OpenSHC::Map::Units::UT_PITCHMAN:
                switch (_state) {
                // the pitchman's USPM_AWAITING_STORE_SPACE has the same value
                case OpenSHC::Map::Units::States::USQW_WAITING_FOR_STONE_AT_QUARRY:
                    return OpenSHC::Map::Units::States::WBS_STOCKPILE_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_WHEATFARMER:
                if (_state == OpenSHC::Map::Units::States::USWF_AWAITING_STORE_SPACE) {
                    return OpenSHC::Map::Units::States::WBS_STOCKPILE_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_HOPSFARMER:
                if (_state == OpenSHC::Map::Units::States::USHF_AWAITING_STORE_SPACE) {
                    return OpenSHC::Map::Units::States::WBS_STOCKPILE_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_APPLEFARMER:
                if (_state == OpenSHC::Map::Units::States::USAF_AWAITING_STORE_SPACE) {
                    return OpenSHC::Map::Units::States::WBS_GRANARY_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_DAIRYFARMER:
                if (_state == OpenSHC::Map::Units::States::USDF_AWAITING_STORE_SPACE) {
                    return OpenSHC::Map::Units::States::WBS_GRANARY_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_MILLER:
                switch (_state) {
                case OpenSHC::Map::Units::States::USM_WAITING_FOR_WHEAT:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_WHEAT, 1, this->units[unitID].owner)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_WHEAT;
                case OpenSHC::Map::Units::States::USM_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_STOCKPILE_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_BAKER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USB_WAITING_FOR_FLOUR:
                    // fixme: reads the flour of DAT_CurrentUnitSlotID's workplace, not unitID's. This runs while the
                    // fixme: status panel renders, when the counter holds whatever unit the last loop over the units
                    // fixme: stopped at (the unit limit, one past the array, after updateUnits), so the "no flour"
                    // fixme: comment of a selected baker depends on an unrelated unit.
                    if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1,
                            DAT_BuildingsState
                                .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                                .uid,
                            OpenSHC::Game::Resources::RT_FLOUR)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_FLOUR;
                case OpenSHC::Map::Units::States::USB_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_GRANARY_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_BREWER:
                switch (_state) {
                case OpenSHC::Map::Units::States::USBR_WAITING_FOR_HOPS:
                    // fixme: checks the hops of DAT_CurrentUnitSlotID's owner, not unitID's, the same stale unit as
                    // fixme: the baker's flour check above.
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_HOPS, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_HOPS;
                case OpenSHC::Map::Units::States::USBR_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_STOCKPILE_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_POLETURNER:
                switch (_state) {
                case OpenSHC::Map::Units::States::USPT_WAITING_FOR_WOOD:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_WOOD, 1, this->units[unitID].owner)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_WOOD;
                case OpenSHC::Map::Units::States::USPT_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_ARMOURY_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_SMITH:
                switch (_state) {
                case OpenSHC::Map::Units::States::USBS_LOOKING_FOR_IRON:
                case OpenSHC::Map::Units::States::USBS_WAITING_FOR_IRON:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_IRON, 1, this->units[unitID].owner)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_IRON;
                case OpenSHC::Map::Units::States::USBS_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_ARMOURY_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_ARMORER:
                switch (_state) {
                case OpenSHC::Map::Units::States::USAR_LOOKING_FOR_IRON:
                case OpenSHC::Map::Units::States::USAR_WAITING_FOR_IRON:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_IRON, 1, this->units[unitID].owner)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_IRON;
                case OpenSHC::Map::Units::States::USAR_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_ARMOURY_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_TANNER:
                switch (_state) {
                case OpenSHC::Map::Units::States::USTN_WAITING_FOR_COW:
                    if (this->findNearestIdleCowForPlayer(
                            this->units[unitID].owner, this->units[unitID].x, this->units[unitID].y)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_COWS;
                case OpenSHC::Map::Units::States::USTN_AWAITING_STORE_SPACE:
                    return OpenSHC::Map::Units::States::WBS_ARMOURY_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_TRANSPORTMINER:
                if (_state == OpenSHC::Map::Units::States::USIF_AWAITING_STORE_SPACE) {
                    return OpenSHC::Map::Units::States::WBS_STOCKPILE_FULL;
                }
                break;
            case OpenSHC::Map::Units::UT_INNKEEPER:
                switch (_state) {
                case OpenSHC::Map::Units::States::USIK_WAITING_FOR_ALE:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_ALE, 1, this->units[unitID].owner)
                        != 0) {
                        return OpenSHC::Map::Units::States::WBS_NONE;
                    }
                    return OpenSHC::Map::Units::States::WBS_NO_ALE;
                }
                break;
            }
            return OpenSHC::Map::Units::States::WBS_NONE;
        }

    }
}
}
