#include "../Tutorial.func.hpp"

#include "OpenSHC/Game/Enums/TutorialActionType.hpp"
#include "OpenSHC/Game/Player/Enums/RationsSettingEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00df5558.hpp"
#include "OpenSHC/Globals/DAT_00df5560.hpp"
#include "OpenSHC/Globals/DAT_DisableTutorialRestrictions.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TutorialCurrentStep.hpp"
#include "OpenSHC/Globals/INT_00df5590.hpp"

namespace OpenSHC {
namespace UI {

    using Game::Enums::TAT_CHANGE_RATIONS;
    using Game::Enums::TAT_CHANGE_TAXES;
    using Game::Enums::TAT_SELECT_BUILDING;
    using Game::Enums::TAT_UNKNOWN_2;
    using Map::Buildings::BT_GRANARY;
    using Map::Buildings::BT_HOVEL;
    using Map::Buildings::BT_HUNTERSHUT;
    using Map::Buildings::BT_MANORHOUSE;
    using Map::Buildings::BT_WOODCUTTERSHUT;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004BD800
    BOOLEnum Tutorial::Tutorial_IsActionAllowed(undefined4 actionType, int actionParam)
    {
        if (DAT_DisableTutorialRestrictions::instance) {
            return TRUE;
        }
        // the numbers compared with DAT_TutorialCurrentStep are tutorial steps
        switch (actionType) {
        case TAT_SELECT_BUILDING:
            if (DAT_TutorialCurrentStep::instance == 2) {
                if (DAT_00df5558::instance < 2 && actionParam == BT_MANORHOUSE) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 5) {
                if (DAT_00df5558::instance == 0 && actionParam == BT_GRANARY) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 17) {
                if (actionParam == BT_WOODCUTTERSHUT && DAT_00df5560::instance == 0) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 21) {
                if (actionParam == BT_HUNTERSHUT) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 24) {
                if (actionParam == BT_HOVEL) {
                    return TRUE;
                }
            }
            return FALSE;
        case TAT_UNKNOWN_2:
            if (DAT_TutorialCurrentStep::instance == 2) {
                if (DAT_00df5558::instance < 2 && actionParam == BT_MANORHOUSE) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 5) {
                if (DAT_00df5558::instance == 0 && actionParam == BT_GRANARY && DAT_00df5560::instance == 0) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 17) {
                if (actionParam == BT_WOODCUTTERSHUT && INT_00df5590::instance < 4) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 21) {
                if (actionParam == BT_HUNTERSHUT && INT_00df5590::instance < 4) {
                    return TRUE;
                }
            } else if (DAT_TutorialCurrentStep::instance == 24) {
                if (actionParam == BT_HOVEL && DAT_00df5560::instance == 0) {
                    return TRUE;
                }
            }
            return FALSE;
        case TAT_CHANGE_RATIONS:
            if (DAT_TutorialCurrentStep::instance != 8) {
                return FALSE;
            }
            if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .rationsSetting
                    == Game::Player::Enums::RSE_DOUBLE_RATIONS
                && actionParam != Game::Player::Enums::RSE_DOUBLE_RATIONS) {
                return FALSE;
            }
            break;
        case TAT_CHANGE_TAXES:
            if (DAT_TutorialCurrentStep::instance != 10) {
                return FALSE;
            }
            if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .taxesSetting
                    == 7 // the tax level this tutorial step asks for
                && actionParam != 7) {
                return FALSE;
            }
            break;
        }
        return TRUE;
    }

}
}
