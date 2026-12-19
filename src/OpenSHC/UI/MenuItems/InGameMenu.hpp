/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/InGameMenu.hpp'
*/

#pragma once

#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace InGameMenu {

            using OpenSHC::Map::Buildings::BuildingFailReasonEnum;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            void __cdecl MenuItemActionHandler_InGameMenu_RedrawMenuWhileBinkPlays(int param_1, ...);

            void __cdecl MenuItemActionHandler_InGameMenu_ProcessScribeAnimationChange(int param_1, ...);

            void __cdecl StartScribeAnimationSequence(int taxesSettingUnk);

            void __cdecl MenuItemActionHandler_InGameMenu_ViewToKeeps(int param_1, ...);

            void __cdecl MenuItemActionHandler_InGameMenu_Scrolling();

            void __cdecl MenuItemActionHandler_InGameMenu_MiniMapInteraction(int param_1, ...);

            void __cdecl SetTribesPatrolButtonPressed(BOOLEnum param_1);

            void __cdecl MenuItemActionHandler_InGameMenu_PeasantBuildAndRightClickMenuSelection(int param_1, ...);

            BOOLEnum __cdecl IsUnitNotBehindHoveredWallTile(int unitID);

            void __cdecl MenuItemActionHandler_InGameMenu_UnitSelectionAndControls(int param_1, ...);

            void __cdecl HandleWallTerrainMouseDrag();

            void __cdecl MenuItemActionHandler_InGameMenu_TriggerPlaceWallCommand();

            void __cdecl PlayPlacementWarning(BuildingFailReasonEnum param_1);

            void __cdecl MenuItemActionHandler_InGameMenu_RightDragCameraGestures(int param_1, ...);

            void __cdecl MenuItemActionHandler_InGameMenu_MainButtons(int param_1, ...);

            void __cdecl MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand(int param_1, ...);

        } // namespace InGameMenu
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
