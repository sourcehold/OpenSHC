#include "../VideoOptions.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusPanel.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/UI/Enums/CursorType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/ScrollSpeed.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493F80
        // FUNCTION: STRONGHOLDCRUSADER 0x00493E20
        void VideoOptions::MenuItemActionHandler_VideoOptions_Main(int button)
        {
            switch (button) {
            case 11: { // resolution: the next one that the screen supports, in the menu's order
                int resolution = DAT_MenuTextInputState.menuCurrentlySelectedResolution;
                for (OpenSHC::WindowsHelper::Enums::BOOLEnum supported = FALSE; !supported;
                    supported = DAT_WindowAndDirectDraw.resolutionSupported_0x68.array[resolution]) {
                    if (resolution == OpenSHC::Rendering::SRE_800x600) {
                        resolution = OpenSHC::Rendering::SRE_1024x600;
                    } else if (resolution == OpenSHC::Rendering::SRE_1024x600) {
                        resolution = OpenSHC::Rendering::SRE_1024x768;
                    } else if (resolution == OpenSHC::Rendering::SRE_1280x1024) {
                        resolution = OpenSHC::Rendering::SRE_1360x768;
                    } else if (resolution == OpenSHC::Rendering::SRE_1360x768) {
                        resolution = OpenSHC::Rendering::SRE_1366x768;
                    } else {
                        resolution++;
                        if (resolution == OpenSHC::Rendering::SRE_1360x768) {
                            resolution = OpenSHC::Rendering::SRE_800x600;
                        }
                    }
                }
                DAT_MenuTextInputState.menuCurrentlySelectedResolution = resolution;
                return;
            }
            case 12: // zoomed out, on or off
                DAT_MenuTextInputState.pendingZoomedOut ^= 1;
                return;
            case 16: // scroll speed
                DAT_MenuTextInputState.menuScrollSpeedSetting++;
                // after the third speed comes the first again
                if (DAT_MenuTextInputState.menuScrollSpeedSetting >= 3) {
                    DAT_MenuTextInputState.menuScrollSpeedSetting = OpenSHC::UI::SS_NORMAL;
                }
                return;
            case 18: // apply the settings, then close
                if (DAT_MenuTextInputState.menuCurrentlySelectedResolution
                    != DAT_WindowAndDirectDraw.currentGameResolution) {
                    DAT_WindowAndDirectDraw.setDisplayModeAndReinitializeDirectDraw(
                        DAT_WindowAndDirectDraw.runGameAsExclusiveFullscreen,
                        (OpenSHC::Rendering::ScreenResolutionEnum)
                            DAT_MenuTextInputState.menuCurrentlySelectedResolution);
                    DAT_ViewportRenderState.resetupViewportAtCurrentZoom();
                    OpenSHC::UI::MenuItems::BuildingAndStatusPanel::
                        MenuItemActionHandler_BuildingAndStatusMenu_StopBuildingOrPeasantBinkPlayback();
                    DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                    if (DAT_MenuModalComposition3.activeModalDialogID == OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR) {
                        // the tactical power bar sits 55 pixels from the right edge of the new resolution
                        int const resolution = DAT_WindowAndDirectDraw.currentGameResolution;
                        if (resolution == OpenSHC::Rendering::SRE_800x600) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 745, 50);
                        } else if (resolution == OpenSHC::Rendering::SRE_1024x768) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 969, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1024x600) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 969, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1600x1200) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1545, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1280x1024) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1225, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1280x720) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1225, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1440x900) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1385, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1920x1080) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1865, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1920x1200) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1865, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_2560x1440) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 2505, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_2560x1600) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 2505, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1366x768) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1311, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1360x768) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1305, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1680x1050) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1625, 56);
                        } else if (resolution == OpenSHC::Rendering::SRE_1600x900) {
                            DAT_MenuModalComposition3.setExtraActiveModalDialog(
                                OpenSHC::UI::Enums::MMT_TACTICAL_POWER_BAR, 1545, 56);
                        }
                    }
                }
                if (DAT_MenuTextInputState.pendingZoomedOut != DAT_ViewportRenderState.viewportState.isZoomedOut) {
                    DAT_ViewportRenderState.resetupViewport(DAT_MenuTextInputState.pendingZoomedOut);
                    DAT_WindowAndDirectDraw.menuOverlayBltMode = 2;
                    DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                }
                if (DAT_MenuTextInputState.menuCursorType != DAT_MouseState.cursorType) {
                    DAT_MouseState.cursorType = DAT_MenuTextInputState.menuCursorType;
                    DAT_MouseState.makeSelectedCursorTypeCurrent();
                }
                DAT_ScrollingHandler.scrollSpeedSetting_0x38 = DAT_MenuTextInputState.menuScrollSpeedSetting;
                DAT_MenuTextInputState.popModalDialog();
                return;
            case 17: // close without applying
                DAT_MenuTextInputState.popModalDialog();
                return;
            case -10: // cursor type
                DAT_MenuTextInputState.menuCursorType = OpenSHC::UI::Enums::CT_WINDOWS_LIKE_CURSOR;
                return;
            case -20:
                DAT_MenuTextInputState.menuCursorType = OpenSHC::UI::Enums::CT_ANI_CURSOR;
                return;
            }
        }

    }
}
}
