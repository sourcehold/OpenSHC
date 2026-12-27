#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/States/UnitState_AppleFarmer.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Baker.hpp"
#include "OpenSHC/Map/Units/States/UnitState_DairyFarmer.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Fletcher.hpp"
#include "OpenSHC/Map/Units/States/UnitState_HopsFarmer.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Hunter.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Miller.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Ox.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Peasant.hpp"
#include "OpenSHC/Map/Units/States/UnitState_PitchMan.hpp"
#include "OpenSHC/Map/Units/States/UnitState_QuarryMason.hpp"
#include "OpenSHC/Map/Units/States/UnitState_QuarryWorker.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Tunneler.hpp"
#include "OpenSHC/Map/Units/States/UnitState_WheatFarmer.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Woodcutter.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Game::Resources::ResourceType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00538380
        // FUNCTION: STRONGHOLDCRUSADER 0x00537F60
        int UnitsState::getUnitStateTextParameterAndResourceType(int unitIndex, ResourceType* pResourceType)

        {
            int _state = this->units[unitIndex].state.generic;
            *pResourceType = (ResourceType)0;
            if (this->units[unitIndex].dying != 0) {
                /*
                  "Dying"
                 */

                return 12;
            }
            if (_state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK
                || OpenSHC::Map::Units::CheckUnitProductionPaused(unitIndex)) {
                /*
                  This is an optimized % 4, producing -3 to 3
                 */

                int const _breakTextVariant = this->units[unitIndex].fixedRng % 4;
                /*
                  "Wandering around
                   Eating fire
                   (go to goodthing)
                   Having a rest
                   Enjoying a break
                   Taking some time off
                   Wandering randomly"
                 */

                return _breakTextVariant + 95;
            }
            if (_state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                /*
                  "Fighting"
                 */

                return 115;
            }
            switch (this->units[unitIndex].unitType) {
            case OpenSHC::Map::Units::UT_PEASANT:
                if (_state != OpenSHC::Map::Units::States::USP_SWEARING_LOYALTY) {
                    if (_state == OpenSHC::Map::Units::States::USP_WAITING_AT_CAMPFIRE) {
                        /*
                          "Listening
                           Waiting for job
                           Hanging around
                           Waiting
                           Talking
                           Making a speech
                           Telling a joke
                           Recounting a story"
                         */

                        /*
                          Waiting at campfire
                         */

                        switch (this->units[unitIndex].substate) {
                        case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                            return 30;
                        case OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL:
                            return 31;
                        case OpenSHC::Map::Units::States::US_DISAPPEAR:
                            return 32;
                        case OpenSHC::Map::Units::States::US_DEATH_01:
                            return 33;
                        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
                            return 34;
                        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
                            return 35;
                        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
                            return 36;
                        case OpenSHC::Map::Units::States::US_CORPSE:
                            return 37;
                        }
                    }
                    /*
                      "Waiting for job"
                     */

                    return 29;
                }
                /*
                  "Swearing loyalty"
                 */

                return 38;
            case OpenSHC::Map::Units::UT_BURNINGMAN:
                /*
                  "Burning"
                 */

                return 3;
            case OpenSHC::Map::Units::UT_WOODCUTTER:
                *pResourceType = OpenSHC::Game::Resources::RT_WOOD;
                /*
                  0x1: Waiting
                   0x6b: Going to chop wood
                   0x6c: Felling a tree
                   0x6d: Chopping a tree
                   0x6e: Returning with log
                   0x7: Working
                   0x7: Working
                   0x2: Awaiting store space
                   0xa: Taking goods to store
                   0x5: Going to workplace
                   0x4: Resting
                   0x0: (Unit actions) -
                   0x8: Attacking
                 */

                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK:
                    return 1;
                case OpenSHC::Map::Units::States::USWC_WALKING_TO_TREE:
                    /*
                      "Going to chop wood"
                     */

                    return 107;
                case OpenSHC::Map::Units::States::USWC_FELLING_TREE:
                    /*
                      "Felling a tree"
                     */

                    return 108;
                case OpenSHC::Map::Units::States::USWC_CHOPPING_FALLEN_TREE:
                    /*
                      "Chopping a tree"
                     */

                    return 109;
                case OpenSHC::Map::Units::States::USWC_RETURNING_WITH_LOG:
                    /*
                      "Returning with log"
                     */

                    return 110;
                case OpenSHC::Map::Units::States::USWC_SAWING_PLANK:
                case OpenSHC::Map::Units::States::USWC_PREPARING_NEXT_LOG:
                    return 7;
                case OpenSHC::Map::Units::States::USWC_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USWC_TAKING_GOODS_TO_STORE:
                    return 10;
                case OpenSHC::Map::Units::States::USWC_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USWC_RESTING:
                    return 4;
                }
                break;
            case OpenSHC::Map::Units::UT_FLETCHER:
                *pResourceType = OpenSHC::Game::Resources::RT_WOOD;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USF_CHOOSING_NEXT_TASK:
                    return 1;
                case OpenSHC::Map::Units::States::USF_GOING_TO_GET_SUPPLIES:
                    return 9;
                case OpenSHC::Map::Units::States::USF_RETURNING_WITH_SUPPLIES:
                    return 6;
                case OpenSHC::Map::Units::States::USF_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USF_CRAFTING_WEAPON:
                case OpenSHC::Map::Units::States::USF_PREPARING_TO_CRAFT:
                    return 7;
                case OpenSHC::Map::Units::States::USF_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USF_TAKING_GOODS_TO_STORE:
                    *pResourceType = OpenSHC::Game::Resources::RT_BOW;
                    return 10;
                case OpenSHC::Map::Units::States::USF_RESTING:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_WOOD, 1, this->units[unitIndex].owner)
                        != 0) {
                        return 4;
                    }
                    return 1;
                }
                break;
            case OpenSHC::Map::Units::UT_TUNNELER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::UST_CHOOSING_IDLE_ANIMATION:
                case OpenSHC::Map::Units::States::UST_WALKING_HIDDEN:
                case OpenSHC::Map::Units::States::UST_COLLAPSING_TUNNEL:
                case OpenSHC::Map::Units::States::UST_IDLING:
                case OpenSHC::Map::Units::States::UST_IDLING_NEAR_ENEMY:
                    return 1;
                case OpenSHC::Map::Units::States::UST_WORKING_UNUSED:
                case OpenSHC::Map::Units::States::UST_TUNNELING:
                case OpenSHC::Map::Units::States::UST_DIGGING_TUNNEL_ENTRANCE:
                case OpenSHC::Map::Units::States::UST_ENTERING_TUNNEL:
                    return 7;
                case OpenSHC::Map::Units::States::UST_WALKING_TO_TUNNEL_SITE:
                    return 11;
                }
                break;
            case OpenSHC::Map::Units::UT_HUNTER:
                *pResourceType = OpenSHC::Game::Resources::RT_MEAT;
                /*
                  0x1: Waiting
                   0x71: Hunting
                   0x72: Returning with kill
                   0x7: Working
                   0x2: Awaiting store space
                   0xa: Taking goods to store
                   0x5: Going to workplace
                   0x4: Resting
                   0x70: Stalking prey
                   0x73: Fighting
                   0x71: Hunting
                   0x73: Fighting
                   0x0: (Unit actions) -
                   0x8: Attacking
                 */

                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK:
                case OpenSHC::Map::Units::States::USH_WAITING_NEAR_ENEMY:
                    return 1;
                case OpenSHC::Map::Units::States::USH_RETURNING_WITH_KILL:
                    return 114;
                case OpenSHC::Map::Units::States::USH_BUTCHERING_CARCASS:
                    return 7;
                case OpenSHC::Map::Units::States::USH_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USH_TAKING_GOODS_TO_STORE:
                    return 10;
                case OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USH_RESTING:
                    return 4;
                case OpenSHC::Map::Units::States::USH_AIMING_AT_TARGET:
                    if (this->units[DAT_UnitsState.units[unitIndex].shootTargetedUnit].isStalked != 0) {
                        return 112;
                    }
                    return 115;
                case OpenSHC::Map::Units::States::USH_SHOOTING_AT_TARGET:
                    if (this->units[DAT_UnitsState.units[unitIndex].shootTargetedUnit].isStalked == 0) {
                        return 115;
                    }
                    return 113;
                case OpenSHC::Map::Units::States::USH_APPROACHING_DEER:
                case OpenSHC::Map::Units::States::USH_WALKING_TO_CARCASS:
                    return 113;
                }
                break;
            case OpenSHC::Map::Units::UT_FIREFIGHTER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USFW_LOOKING_OUT_FOR_FIRE:
                    return 4;
                case OpenSHC::Map::Units::States::USFW_RETURNING_FOR_WATER:
                    return 151;
                case OpenSHC::Map::Units::States::USFW_GOING_TO_FIRE:
                    return 150;
                case OpenSHC::Map::Units::States::USFW_DOUSING_FIRE:
                    return 152;
                }
                break;
            case OpenSHC::Map::Units::UT_GHOST:
                return (DAT_GameState.mapAndTime.drunkenManStatus & 3U) + 153;
            case OpenSHC::Map::Units::UT_QUARRYMASON:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                    return 1;
                case OpenSHC::Map::Units::States::USQM_WORKING_AT_QUARRY:
                    return 7;
                case OpenSHC::Map::Units::States::USQM_GOING_TO_WORKPLACE:
                    return 5;
                }
                return 7;
            case OpenSHC::Map::Units::UT_QUARRYWORKER:
                *pResourceType = OpenSHC::Game::Resources::RT_STONE;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                    return 7;
                case OpenSHC::Map::Units::States::USQW_WAITING_AT_OX_TETHER:
                case OpenSHC::Map::Units::States::USQW_UNLOADING_OX:
                    return 1;
                case OpenSHC::Map::Units::States::USQW_WAITING_FOR_STONE_AT_QUARRY:
                    return 2;
                case OpenSHC::Map::Units::States::USQW_ESCORTING_OX_TO_STOCKPILE:
                    return 10;
                case OpenSHC::Map::Units::States::USQW_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USQW_RESTING_UNUSED:
                    return 4;
                }
                return 7;
            case OpenSHC::Map::Units::UT_QUARRYOX:
                *pResourceType = OpenSHC::Game::Resources::RT_STONE;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USOX_CARRYING_STONE_TO_STOCKPILE:
                    return 10;
                case OpenSHC::Map::Units::States::USOX_UNLOADING_STONE:
                    return 1;
                case OpenSHC::Map::Units::States::USOX_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USOX_EATING_GRASS:
                    return 40;
                }
                break;
            case OpenSHC::Map::Units::UT_PITCHMAN:
                *pResourceType = OpenSHC::Game::Resources::RT_PARTIALPITCH;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USPM_WAITING:
                    return 1;
                case OpenSHC::Map::Units::States::USPM_COLLECTING_PITCH:
                    return 7;
                case OpenSHC::Map::Units::States::USPM_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USPM_TAKING_GOODS_TO_STORE:
                    return 10;
                case OpenSHC::Map::Units::States::USPM_GOING_TO_WORKPLACE:
                    return 5;
                }
                break;
            case OpenSHC::Map::Units::UT_WHEATFARMER:
                *pResourceType = OpenSHC::Game::Resources::RT_WHEAT;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USWF_WAITING_FOR_FIELD_WORK:
                    return 1;
                case OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH:
                case OpenSHC::Map::Units::States::USWF_PLOUGHING:
                case OpenSHC::Map::Units::States::USWF_SOWING:
                case OpenSHC::Map::Units::States::USWF_WALKING_TO_HARVEST:
                case OpenSHC::Map::Units::States::USWF_HARVESTING:
                case OpenSHC::Map::Units::States::USWF_COLLECTING_SHEAF:
                    return 7;
                case OpenSHC::Map::Units::States::USWF_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USWF_TAKING_GOODS_TO_STORE:
                    return 10;
                }
                break;
            case OpenSHC::Map::Units::UT_HOPSFARMER:
                *pResourceType = OpenSHC::Game::Resources::RT_HOPS;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USHF_WAITING_FOR_FIELD_WORK:
                    return 1;
                case OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USHF_WALKING_TO_PLANT:
                case OpenSHC::Map::Units::States::USHF_PLANTING:
                case OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST:
                case OpenSHC::Map::Units::States::USHF_HARVESTING:
                    return 7;
                case OpenSHC::Map::Units::States::USHF_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USHF_TAKING_GOODS_TO_STORE:
                    return 10;
                }
                break;
            case OpenSHC::Map::Units::UT_APPLEFARMER:
                *pResourceType = OpenSHC::Game::Resources::RT_APPLE;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USAF_CHOOSING_APPLE_TREE:
                case OpenSHC::Map::Units::States::USAF_RESTING:
                    return 1;
                case OpenSHC::Map::Units::States::USAF_WALKING_TO_APPLE_TREE:
                case OpenSHC::Map::Units::States::USAF_PICKING_APPLES:
                case OpenSHC::Map::Units::States::USAF_CARRYING_APPLES_TO_ORCHARD:
                case OpenSHC::Map::Units::States::USAF_WALKING_TO_NEXT_APPLE_TREE:
                    return 7;
                case OpenSHC::Map::Units::States::USAF_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USAF_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USAF_TAKING_GOODS_TO_STORE:
                    return 10;
                }
                break;
            case OpenSHC::Map::Units::UT_DAIRYFARMER:
                *pResourceType = OpenSHC::Game::Resources::RT_CHEESE;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USDF_WAITING_AT_DAIRY:
                    return 1;
                case OpenSHC::Map::Units::States::USDF_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USDF_MILKING_COW:
                    return 7;
                case OpenSHC::Map::Units::States::USDF_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USDF_TAKING_GOODS_TO_STORE:
                    return 10;
                }
                break;
            case OpenSHC::Map::Units::UT_MILLER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USM_WAITING_FOR_WHEAT:
                case OpenSHC::Map::Units::States::USM_WAITING_FOR_FREE_MILL:
                    return 1;
                case OpenSHC::Map::Units::States::USM_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USM_GOING_TO_GET_WHEAT:
                    return 9;
                case OpenSHC::Map::Units::States::USM_RETURNING_WITH_WHEAT:
                    *pResourceType = OpenSHC::Game::Resources::RT_WHEAT;
                    return 6;
                case OpenSHC::Map::Units::States::USM_MILLING_FLOUR:
                    return 7;
                case OpenSHC::Map::Units::States::USM_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USM_TAKING_GOODS_TO_STORE:
                    *pResourceType = OpenSHC::Game::Resources::RT_FLOUR;
                    return 10;
                }
                break;
            case OpenSHC::Map::Units::UT_BAKER:
                *pResourceType = OpenSHC::Game::Resources::RT_BREAD;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USB_WAITING_FOR_FLOUR:
                    return 1;
                case OpenSHC::Map::Units::States::USB_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USB_BAKING_BREAD:
                case OpenSHC::Map::Units::States::USB_STARTING_TO_BAKE:
                    return 7;
                default:
                    return 7;
                case OpenSHC::Map::Units::States::USB_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USB_TAKING_BREAD_TO_GRANARY:
                    return 10;
                case OpenSHC::Map::Units::States::USB_GOING_TO_GET_FLOUR:
                    *pResourceType = OpenSHC::Game::Resources::RT_FLOUR;
                    return 9;
                case OpenSHC::Map::Units::States::USB_RETURNING_WITH_FLOUR:
                    *pResourceType = OpenSHC::Game::Resources::RT_FLOUR;
                    return 6;
                }
            case OpenSHC::Map::Units::UT_BREWER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USBR_WAITING_FOR_HOPS:
                    return 1;
                case OpenSHC::Map::Units::States::USBR_GOING_TO_GET_HOPS:
                    *pResourceType = OpenSHC::Game::Resources::RT_HOPS;
                    return 9;
                case OpenSHC::Map::Units::States::USBR_RETURNING_WITH_HOPS:
                    *pResourceType = OpenSHC::Game::Resources::RT_HOPS;
                    return 6;
                case OpenSHC::Map::Units::States::USBR_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USBR_BREWING_ALE:
                case OpenSHC::Map::Units::States::USBR_LOADING_HOPS:
                    return 7;
                default:
                    return 7;
                case OpenSHC::Map::Units::States::USBR_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USBR_TAKING_ALE_TO_STOCKPILE:
                    *pResourceType = OpenSHC::Game::Resources::RT_ALE;
                    return 10;
                case OpenSHC::Map::Units::States::USBR_RESTING:
                    return 4;
                }
            case OpenSHC::Map::Units::UT_POLETURNER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USPT_WAITING_FOR_WOOD:
                    return 1;
                case OpenSHC::Map::Units::States::USPT_GOING_TO_GET_WOOD:
                    *pResourceType = OpenSHC::Game::Resources::RT_WOOD;
                    return 9;
                case OpenSHC::Map::Units::States::USPT_RETURNING_WITH_WOOD:
                    *pResourceType = OpenSHC::Game::Resources::RT_WOOD;
                    return 6;
                case OpenSHC::Map::Units::States::USPT_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USPT_TURNING_POLE:
                case OpenSHC::Map::Units::States::USPT_LOADING_WOOD:
                    return 7;
                case OpenSHC::Map::Units::States::USPT_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USPT_TAKING_WEAPON_TO_ARMORY:
                    *pResourceType = (ResourceType)(short)DAT_BuildingsState
                                         .buildings[DAT_UnitsState.units[unitIndex].workplaceBuildingID_1]
                                         .producedItemTypeNext;
                    return 10;
                }
                break;
            case OpenSHC::Map::Units::UT_SMITH:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USBS_LOOKING_FOR_IRON:
                    return 1;
                case OpenSHC::Map::Units::States::USBS_GOING_TO_GET_IRON:
                    *pResourceType = OpenSHC::Game::Resources::RT_IRON;
                    return 9;
                case OpenSHC::Map::Units::States::USBS_RETURNING_WITH_IRON:
                    *pResourceType = OpenSHC::Game::Resources::RT_IRON;
                    return 6;
                case OpenSHC::Map::Units::States::USBS_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USBS_FORGING_WEAPON:
                case OpenSHC::Map::Units::States::USBS_LOADING_IRON:
                    return 7;
                case OpenSHC::Map::Units::States::USBS_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USBS_TAKING_WEAPON_TO_ARMORY:
                    *pResourceType = (ResourceType)(short)DAT_BuildingsState
                                         .buildings[DAT_UnitsState.units[unitIndex].workplaceBuildingID_1]
                                         .producedItemTypeNext;
                    return 10;
                case OpenSHC::Map::Units::States::USBS_WAITING_FOR_IRON:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_IRON, 1, this->units[unitIndex].owner)
                        != 0) {
                        return 4;
                    }
                    return 1;
                }
                break;
            case OpenSHC::Map::Units::UT_ARMORER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USAR_LOOKING_FOR_IRON:
                    return 1;
                case OpenSHC::Map::Units::States::USAR_GOING_TO_GET_IRON:
                    *pResourceType = OpenSHC::Game::Resources::RT_IRON;
                    return 9;
                case OpenSHC::Map::Units::States::USAR_RETURNING_WITH_IRON:
                    *pResourceType = OpenSHC::Game::Resources::RT_IRON;
                    return 6;
                case OpenSHC::Map::Units::States::USAR_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USAR_FORGING_ARMOR:
                case OpenSHC::Map::Units::States::USAR_LOADING_IRON:
                    return 7;
                case OpenSHC::Map::Units::States::USAR_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USAR_TAKING_ARMOR_TO_ARMORY:
                    *pResourceType = OpenSHC::Game::Resources::RT_IRONARMOR;
                    return 10;
                case OpenSHC::Map::Units::States::USAR_WAITING_FOR_IRON:
                    if (DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                            OpenSHC::Game::Resources::RT_IRON, 1, this->units[unitIndex].owner)
                        != 0) {
                        return 4;
                    }
                    return 1;
                }
                break;
            case OpenSHC::Map::Units::UT_TANNER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USTN_WAITING_FOR_COW:
                    return 1;
                case OpenSHC::Map::Units::States::USTN_GETTING_COW:
                    return 104;
                case OpenSHC::Map::Units::States::USTN_RETURNING_WITH_COW:
                    return 105;
                case OpenSHC::Map::Units::States::USTN_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USTN_TANNING_HIDE:
                case OpenSHC::Map::Units::States::USTN_LOADING_HIDE:
                case OpenSHC::Map::Units::States::USTN_SLAUGHTERING_COW:
                    return 7;
                default:
                    return 7;
                case OpenSHC::Map::Units::States::USTN_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USTN_TAKING_ARMOR_TO_ARMORY:
                    *pResourceType = OpenSHC::Game::Resources::RT_LEATHERARMOR;
                    return 10;
                }
            case OpenSHC::Map::Units::UT_MINER:
                if (_state == OpenSHC::Map::Units::States::USMN_WORKING_IN_MINE) {
                    return 7;
                }
            case OpenSHC::Map::Units::UT_TRANSPORTMINER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USIF_CHECKING_MINE_FOR_IRON:
                case OpenSHC::Map::Units::States::USIF_WAITING_FOR_IRON:
                    return 1;
                case OpenSHC::Map::Units::States::USIF_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USIF_AWAITING_STORE_SPACE:
                    return 2;
                case OpenSHC::Map::Units::States::USIF_TAKING_IRON_TO_STOCKPILE:
                    return 10;
                default:
                    return 7;
                }
            case OpenSHC::Map::Units::UT_PRIEST:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                    return 1;
                case OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH:
                    return 5;
                case OpenSHC::Map::Units::States::USPR_INSIDE_CHURCH:
                case OpenSHC::Map::Units::States::USPR_VISITING_KEEP:
                case OpenSHC::Map::Units::States::USPR_INSIDE_INN:
                case OpenSHC::Map::Units::States::USPR_PRAYING_AFTER_INN:
                case OpenSHC::Map::Units::States::USPR_GOING_TO_BLESS:
                case OpenSHC::Map::Units::States::USPR_WORKING_UNUSED:
                case OpenSHC::Map::Units::States::USPR_PRAYING_OUTSIDE_CHURCH:
                    return 7;
                case OpenSHC::Map::Units::States::USPR_GOING_TO_KEEP:
                    return 43;
                case OpenSHC::Map::Units::States::USPR_GOING_TO_INN:
                    return 42;
                case OpenSHC::Map::Units::States::USPR_BLESSING:
                    return this->units[unitIndex].substate + 24;
                }
                break;
            case OpenSHC::Map::Units::UT_HEALER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                    return 1;
                case OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY:
                    return 5;
                case OpenSHC::Map::Units::States::USHL_INSIDE_APOTHECARY:
                    return 7;
                default:
                    return 7;
                case OpenSHC::Map::Units::States::USHL_WANDERING_GARDENS:
                    return 45;
                case OpenSHC::Map::Units::States::USHL_WANDERING:
                    return 46;
                case OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD:
                    return 47;
                case OpenSHC::Map::Units::States::USHL_CURING_PLAGUE:
                    return 48;
                }
            case OpenSHC::Map::Units::UT_DRUNK:
                return DAT_GameState.mapAndTime.drunkenManStatus + 117;
            case OpenSHC::Map::Units::UT_INNKEEPER:
                *pResourceType = OpenSHC::Game::Resources::RT_ALE;
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                case OpenSHC::Map::Units::States::USIK_WAITING_FOR_ALE:
                    return 1;
                case OpenSHC::Map::Units::States::USIK_GOING_TO_GET_ALE:
                    return 9;
                case OpenSHC::Map::Units::States::USIK_RETURNING_WITH_ALE:
                    return 6;
                case OpenSHC::Map::Units::States::USIK_GOING_TO_WORKPLACE:
                    return 5;
                case OpenSHC::Map::Units::States::USIK_SERVING_IN_INN:
                    return 7;
                }
                break;
            case OpenSHC::Map::Units::UT_TRADER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                    return 1;
                case OpenSHC::Map::Units::States::USMR_GOING_TO_MARKETPLACE:
                    return 55;
                case OpenSHC::Map::Units::States::USMR_TRADING_AT_MARKETPLACE:
                    return 7;
                case OpenSHC::Map::Units::States::USMR_GOING_HOME:
                    return 56;
                }
                break;
            case OpenSHC::Map::Units::UT_TRADERHORSE:
                switch (_state) {
                case OpenSHC::Map::Units::States::USMH_GOING_TO_MARKETPLACE:
                    return 55;
                case OpenSHC::Map::Units::States::USMH_GOING_HOME:
                    return 56;
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                }
                return 1;
            case OpenSHC::Map::Units::UT_COW:
                switch (_state) {
                case OpenSHC::Map::Units::States::USCW_FOLLOWING_TANNER_UNUSED:
                case OpenSHC::Map::Units::States::USCW_FOLLOWING_TANNER:
                case OpenSHC::Map::Units::States::USCW_WAITING_AT_TANNERY:
                    return 58;
                case OpenSHC::Map::Units::States::USCW_GIVING_MILK:
                    return 59;
                case OpenSHC::Map::Units::States::USCW_GRAZING:
                    if (this->units[unitIndex].substate != 102 && this->units[unitIndex].substate != 103) {
                        return 61;
                    }
                    return 60;
                default:
                    return 61;
                case OpenSHC::Map::Units::States::USCW_BEING_SLAUGHTERED:
                case OpenSHC::Map::Units::States::US_DISAPPEAR:
                    return 12;
                }
            case OpenSHC::Map::Units::UT_HUNTERDOG:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_WANDER_RANDOMLY:
                    return 67;
                case OpenSHC::Map::Units::States::USHD_SNIFFING_BESIDE_HUNTER:
                    return 63;
                case OpenSHC::Map::Units::States::USHD_TROTTING_AFTER_HUNTER:
                case OpenSHC::Map::Units::States::USHD_RUNNING_AFTER_HUNTER:
                    return 64;
                case OpenSHC::Map::Units::States::USHD_RUNNING_TO_KILL:
                case OpenSHC::Map::Units::States::USHD_CIRCLING_KILL:
                    return 65;
                case OpenSHC::Map::Units::States::USHD_RETURNING_HOME:
                    return 66;
                }
                return 1;
            case OpenSHC::Map::Units::UT_LADY:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USLA_CHATTING_WITH_PERSON:
                    return this->units[unitIndex].substate + 14;
                case OpenSHC::Map::Units::States::USLA_RETURNING_TO_KEEP:
                case OpenSHC::Map::Units::States::USLA_RETURNING_TO_KEEP_UNUSED:
                    return 18;
                case OpenSHC::Map::Units::States::USLA_RESTING_IN_KEEP:
                    return 4;
                case OpenSHC::Map::Units::States::USLA_GOING_TO_GARDEN:
                    return 19;
                case OpenSHC::Map::Units::States::USLA_THINKING_UNUSED:
                case OpenSHC::Map::Units::States::USLA_PRAYING_IN_CHURCH:
                    return 20;
                case OpenSHC::Map::Units::States::USLA_WALKING_TO_PERSON:
                    return 21;
                case OpenSHC::Map::Units::States::USLA_GOING_TO_CHURCH:
                    return 22;
                case OpenSHC::Map::Units::States::USLA_SILENT_UNUSED:
                    return 0;
                }
                return 4;
            case OpenSHC::Map::Units::UT_JESTER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP:
                    return 69;
                default:
                    return 73;
                case OpenSHC::Map::Units::States::USJE_GOING_TO_TEASE_PERSON:
                case OpenSHC::Map::Units::States::USJE_TEASING_PERSON:
                    return 70;
                case OpenSHC::Map::Units::States::USJE_GOING_TO_INN:
                    return 71;
                case OpenSHC::Map::Units::States::USJE_HOPPING_AROUND:
                case OpenSHC::Map::Units::States::USJE_JUGGLING:
                    return 72;
                }
            case OpenSHC::Map::Units::UT_CHICKEN:
                switch (_state) {
                case OpenSHC::Map::Units::States::USCH_FLAPPING_AWAY:
                    return 76;
                }
                return 75;
            case OpenSHC::Map::Units::UT_MOTHER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION: {
                    int const _buildingID = this->units[unitIndex].targetID_OR_targetBuildingID;
                    if (DAT_BuildingsState.buildings[_buildingID].buildingType != OpenSHC::Map::Buildings::BT_CHAPEL
                        && DAT_BuildingsState.buildings[_buildingID].buildingType != OpenSHC::Map::Buildings::BT_CHURCH
                        && DAT_BuildingsState.buildings[_buildingID].buildingType
                            != OpenSHC::Map::Buildings::BT_CATHEDRAL) {
                        return 79;
                    }
                    return 78;
                }
                case OpenSHC::Map::Units::States::USMO_TAKING_A_WALK_UNUSED:
                case OpenSHC::Map::Units::States::USMO_FLEEING_HOME:
                case OpenSHC::Map::Units::States::USMO_STROLLING_IN_GARDENS:
                case OpenSHC::Map::Units::States::USMO_WALKING_TO_OTHER_MOTHER:
                    return 79;
                case OpenSHC::Map::Units::States::USMO_CHATTING:
                    return 80;
                default:
                    return 81;
                }
            case OpenSHC::Map::Units::UT_CHILD:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME:
                case OpenSHC::Map::Units::States::USCI_STANDING_IDLE:
                    return 1;
                case OpenSHC::Map::Units::States::USCI_RUNNING_AROUND_UNUSED:
                    return 83;
                case OpenSHC::Map::Units::States::USCI_RUNNING_HOME:
                case OpenSHC::Map::Units::States::USCI_WALKING_HOME:
                    return 84;
                case OpenSHC::Map::Units::States::USCI_PLAYING_BALL_FIRST:
                case OpenSHC::Map::Units::States::USCI_PLAYING_BALL_SECOND:
                    return 85;
                case OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_FIRST:
                case OpenSHC::Map::Units::States::USCI_WALKING_TO_PATACAKE_PARTNER:
                case OpenSHC::Map::Units::States::USCI_LOOKING_FOR_PATACAKE_PARTNER:
                case OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_SECOND:
                    return 86;
                case OpenSHC::Map::Units::States::USCI_WALKING_TO_BALL_PARTNER:
                case OpenSHC::Map::Units::States::USCI_LOOKING_FOR_BALL_PARTNER:
                case OpenSHC::Map::Units::States::USCI_LEADING_GROUP:
                case OpenSHC::Map::Units::States::USCI_FOLLOWING_GROUP_LEADER:
                case OpenSHC::Map::Units::States::USCI_GATHERING_GROUP:
                case OpenSHC::Map::Units::States::USCI_CHASING_UNIT:
                case OpenSHC::Map::Units::States::USCI_FOLLOWING_LORD:
                    return 87;
                default:
                    return 87;
                }
            case OpenSHC::Map::Units::UT_JUGGLER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT:
                    return 1;
                case OpenSHC::Map::Units::States::USJU_WANDERING_AROUND_UNUSED:
                    return 89;
                case OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_1:
                case OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_2:
                case OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_3:
                case OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_4_STARTING:
                case OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_4_FINISHING:
                    return 90;
                }
                break;
            case OpenSHC::Map::Units::UT_FIREEATER:
                switch (_state) {
                case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
                    return 8;
                case OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT:
                    return 1;
                case OpenSHC::Map::Units::States::USFE_WANDERING_AROUND_UNUSED:
                    return 92;
                case OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_1:
                case OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_2:
                case OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_3:
                    return 93;
                }
                break;
            }
            return 0;
        }

    }
}
}
