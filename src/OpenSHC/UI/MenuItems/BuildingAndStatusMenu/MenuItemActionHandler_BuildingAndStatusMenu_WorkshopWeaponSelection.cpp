#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Game::Resources::ResourceType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465410
        // FUNCTION: STRONGHOLDCRUSADER 0x00465200
        void BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_WorkshopWeaponSelection(
            ResourceType weapon)
        {
            if (weapon == OpenSHC::Game::Resources::RT_CROSSBOW) {
                if (DAT_GameCore.xbowProducible_logic == 0) {
                    return;
                }
            } else if (weapon == OpenSHC::Game::Resources::RT_BOW) {
                if (DAT_GameCore.bowProducible_logic == 0) {
                    return;
                }
            } else if (weapon == OpenSHC::Game::Resources::RT_PIKE) {
                if (DAT_GameCore.pikeProducible_logic == 0) {
                    return;
                }
            } else if (weapon == OpenSHC::Game::Resources::RT_SPEAR) {
                if (DAT_GameCore.spearProducible_logic == 0) {
                    return;
                }
            } else if (weapon == OpenSHC::Game::Resources::RT_SWORD) {
                if (DAT_GameCore.swordProducible_logic == 0) {
                    return;
                }
            } else if (weapon == OpenSHC::Game::Resources::RT_MACE) {
                if (DAT_GameCore.maceProducible_logic == 0) {
                    return;
                }
            }
            DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_BuildingsState.menuSelectedBuildingID;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = weapon;
            DAT_GameSynchronyState.DAT_GameCommandParam2
                = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].uid;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SET_BUILDING_PRODUCTION_TYPE);
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].workshopSelectedWeapon = weapon;
        }

    }
}
}
