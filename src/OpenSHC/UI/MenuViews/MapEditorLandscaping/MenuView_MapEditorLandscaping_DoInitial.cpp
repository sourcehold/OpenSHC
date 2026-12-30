#include "../MapEditorLandscaping.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00430D90
        // FUNCTION: STRONGHOLDCRUSADER 0x00430CE0
        void MapEditorLandscaping::MenuView_MapEditorLandscaping_DoInitial()
        {
            // the menu sits at the bottom of the screen, at its left edge at 640x480
            int const y = DAT_WindowAndDirectDraw.resolutionY - 600;
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_640x480) {
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->xPosition = 0;
                menu->yPosition = y;
                DAT_MenuHandlerState.x = 0;
                DAT_MenuHandlerState.y = y;
            } else {
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->xPosition = x;
                menu->yPosition = y;
                DAT_MenuHandlerState.x = x;
                DAT_MenuHandlerState.y = y;
                // a magenta box under the menu panel at 800x600 and 1024x768
                if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    DAT_PencilRenderCore.drawColorBox(0, 434, 799, 599, COL_MAGENTA.shortValue);
                }
                if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                    DAT_PencilRenderCore.drawColorBox(
                        DAT_MenuHandlerState.x, 602, DAT_MenuHandlerState.x + 799, 767, COL_MAGENTA.shortValue);
                }
            }
            if (DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                && DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD) {
                DAT_TextureRenderCoreObject.setActiveMenuTabIndex(2);
            }
            if (!DAT_WindowAndDirectDraw.pendingMenuRedraw) {
                return;
            }
            DAT_WindowAndDirectDraw.pendingMenuRedraw = FALSE;
            // the edge pictures left and right of the menu, for this resolution
            // fixme: the original loads the left edge picture for both sides (the r pictures exist, other views use
            // them)
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1024l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1024L_TGX_005A2388);
                // "edge1024l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1024L_TGX_005A2388);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 768 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 912, 768 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1024l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1024L_TGX_005A2388);
                // "edge1024l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1024L_TGX_005A2388);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 600 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 912, 600 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1280l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1280L_TGX_005A2378);
                // "edge1280l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1280L_TGX_005A2378);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 1024 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1040, 1024 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1600l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1600L_TGX_005A2368);
                // "edge1600l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1600L_TGX_005A2368);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 1200 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1200, 1200 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1280l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1280L_TGX_005A2378);
                // "edge1280l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1280L_TGX_005A2378);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 720 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1040, 720 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1440l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1440L_TGX_005A2358);
                // "edge1440l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1440L_TGX_005A2358);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 900 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1120, 900 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1920l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1920L_TGX_005A2348);
                // "edge1920l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1920L_TGX_005A2348);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 1080 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1360, 1080 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1920l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1920L_TGX_005A2348);
                // "edge1920l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1920L_TGX_005A2348);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 1200 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1360, 1200 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge2560l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE2560L_TGX_005A2338);
                // "edge2560l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE2560L_TGX_005A2338);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 1440 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1680, 1440 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge2560l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE2560L_TGX_005A2338);
                // "edge2560l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE2560L_TGX_005A2338);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 1600 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1680, 1600 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1366l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1366L_TGX_005A2328);
                // "edge1366l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1366L_TGX_005A2328);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 768 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1082, 768 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1360l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1360L_TGX_005A2318);
                // "edge1360l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1360L_TGX_005A2318);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 768 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1080, 768 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1680l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1680L_TGX_005A2308);
                // "edge1680l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1680L_TGX_005A2308);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 1050 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1240, 1050 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "edge1600l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1600L_TGX_005A2368);
                // "edge1600l.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(S_EDGE1600L_TGX_005A2368);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    0, 0, 900 - DAT_TextureRenderCoreObject.loadedGfxArray[0].height);
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, 1200, 900 - DAT_TextureRenderCoreObject.loadedGfxArray[1].height);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
        }

    }
}
}
