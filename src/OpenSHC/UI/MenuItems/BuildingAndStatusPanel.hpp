/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/BuildingAndStatusPanel.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusPanel {

            void __cdecl HandleBuildingSelectionSpeech(int buildingIndexUnk);

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_StopBuildingOrPeasantBinkPlayback();

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_ForceMenuRedraw();

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_BuildingHelpTextButton();

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_BuildingHelpTextButton(int param_1, ...);

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_BarracksAndMercenaryPostHelpText(
                int param_1, ...);

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_AvailablePeasantsTextUpperRight(int param_1, ...);

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_AvailablePeasantsTextDownRight(int param_1, ...);

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_StatusMenuButtons(int param_1, ...);

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_StatusMainMenuButtons(int param_1, ...);

            int __cdecl GetPopularityDescriptionTextIndex();

            int __cdecl GetFearFactorDescriptionTextIndex();

            int __cdecl GetPlayerMottoTextIndex();

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_PopularityMenuSwitchButton();

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_PopularityMenuSwitchButton(int param_1, ...);

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_DisableFoodType(int param_1, ...);

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_DisableFoodType(int foodType, ...);

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_ArmySwitchButton();

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusSwitchButton();

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusReturn(int param_1, ...);

            void __cdecl MenuItemActionHandler_BuildingAndStatusMenu_ReturnToBuildMenu(int param_1, ...);

            void __cdecl CountPlayerUnitsByType();

            void __cdecl MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus(int param_1, ...);

        } // namespace BuildingAndStatusPanel
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
