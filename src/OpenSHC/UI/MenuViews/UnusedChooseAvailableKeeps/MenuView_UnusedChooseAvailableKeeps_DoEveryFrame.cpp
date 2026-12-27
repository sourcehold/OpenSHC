#include "../UnusedChooseAvailableKeeps.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace UnusedChooseAvailableKeeps {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042FB70
            // FUNCTION: STRONGHOLDCRUSADER 0x0042FAC0
            void MenuView_UnusedChooseAvailableKeeps_DoEveryFrame()
            {
                DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                    (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                    (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_PencilRenderCore.drawHeaderBanner(
                    DAT_MenuHandlerState.x + 100, DAT_MenuHandlerState.y + 30, 600, 50);
                // "Select Keep Types"; its position named, y first (inline: quick_diff 0.9760 -> 0.7200)
                int const titleY = DAT_MenuHandlerState.y + 59;
                int const titleX = DAT_MenuHandlerState.x + 400;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, 21), titleX,
                    titleY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 16, FALSE, 0);

                // the minimap preview, centred on (x, y)
                int x = DAT_MenuHandlerState.x + 600;
                int y = DAT_MenuHandlerState.y + 290;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                int mapSize = DAT_TileMapState.mapSize;
                if (mapSize == 0) {
                    mapSize = OpenSHC::Map::MC_MAP_SIZE_400;
                }
                int const centerX = x;
                int const centerY = y;
                DAT_MinimapViewState.needsRedraw = TRUE;
                char sizeText[20];
                // "%dx%d"
                OpenSHC::OS::_sprintf(sizeText, s__dx_d_005a22fc, mapSize, mapSize);
                // x and y move to the preview's top left corner
                int previewSize;
                switch (mapSize) {
                case 100:
                    x -= 50;
                    y -= 50;
                    DAT_MinimapViewState.renderMinimapEditor(x, y, mapSize, mapSize);
                    previewSize = 100;
                    break;
                case OpenSHC::Map::MC_MAP_SIZE_160:
                    x -= 80;
                    y -= 80;
                    DAT_MinimapViewState.renderMinimapEditor(x, y, mapSize, mapSize);
                    previewSize = 160;
                    break;
                case OpenSHC::Map::MC_MAP_SIZE_200:
                    x -= 100;
                    y -= 100;
                    DAT_MinimapViewState.renderMinimapEditor(x, y, mapSize, mapSize);
                    previewSize = 200;
                    break;
                case OpenSHC::Map::MC_MAP_SIZE_300:
                    // drawn at half size
                    x -= 75;
                    y -= 75;
                    DAT_MinimapViewState.renderMinimapEditor(x, y, 150, 150);
                    previewSize = 150;
                    break;
                default:
                    // 400 is drawn at half size
                    x -= 100;
                    y -= 100;
                    DAT_MinimapViewState.renderMinimapEditor(x, y, 200, 200);
                    previewSize = 200;
                    break;
                }

                // a two-pixel black frame around the preview
                // default first, as the original lays the arms out; a 100 map gets the default 200 frame
                switch (mapSize) {
                default:
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 100, centerY - 100, centerX + 99, centerY + 100, COL_BLACK.shortValue);
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 101, centerY - 101, centerX + 100, centerY + 101, COL_BLACK.shortValue);
                    break;
                case OpenSHC::Map::MC_MAP_SIZE_300:
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 75, centerY - 75, centerX + 73, centerY + 74, COL_BLACK.shortValue);
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 76, centerY - 76, centerX + 74, centerY + 75, COL_BLACK.shortValue);
                    break;
                case OpenSHC::Map::MC_MAP_SIZE_200:
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 98, centerY - 99, centerX + 99, centerY + 99, COL_BLACK.shortValue);
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 99, centerY - 100, centerX + 100, centerY + 100, COL_BLACK.shortValue);
                    break;
                case OpenSHC::Map::MC_MAP_SIZE_160:
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 78, centerY - 79, centerX + 78, centerY + 77, COL_BLACK.shortValue);
                    DAT_PencilRenderCore.drawBorderBox(
                        centerX - 79, centerY - 80, centerX + 79, centerY + 78, COL_BLACK.shortValue);
                    break;
                }

                // the size label at the top right (x += previewSize: quick_diff 0.9760 -> 0.8617)
                int const labelX = x + previewSize;
                DAT_PencilRenderCore.dimBox(
                    labelX - DAT_TextManagerObject.computeTextWidth(sizeText, 19) - 15, y - 15, labelX, y);
                DAT_TextManagerObject.renderInGameTextWithShadow(sizeText, labelX - 5, y - 11, OpenSHC::Text::TTA_RIGHT,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, OpenSHC::Rendering::Colors::COL_000000, 19, FALSE, 0);
            }

        }
    }
}
}
