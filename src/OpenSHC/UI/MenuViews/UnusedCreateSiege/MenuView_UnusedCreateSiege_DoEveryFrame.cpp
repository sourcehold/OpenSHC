#include "../UnusedCreateSiege.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b95f68.hpp"
#include "OpenSHC/Globals/INT_00b960e4.hpp"
#include "OpenSHC/Globals/INT_00b960ec.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace UnusedCreateSiege {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00430780
            // FUNCTION: STRONGHOLDCRUSADER 0x004306D0
            void MenuView_UnusedCreateSiege_DoEveryFrame()
            {
                DAT_MapPropertiesState.SEC_U3_MapType2_1 = OpenSHC::Map::MT_SIEGE;
                DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                    (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                    (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_PencilRenderCore.drawHeaderBanner(DAT_MenuHandlerState.x + 48, DAT_MenuHandlerState.y + 6, 704, 50);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                if (!DAT_BottomLeftTextDisplayState.displayedMessageType) {
                    // "Use the pre-built map and fixed amounts of stone and gold to build the strongest castle ..."
                    DAT_TextManagerObject.firstCharIconEnabled = 1;
                    // the text positions are named locals, y first: that gives the original's register order
                    int const textY = DAT_MenuHandlerState.y + 118;
                    int const textX = DAT_MenuHandlerState.x + 18;
                    DAT_TextManagerObject.renderMultilineTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, 37), textX,
                        textY, 456, Rendering::Colors::COL_CCFAFF, OpenSHC::Rendering::Colors::COL_000000, 17, 0);
                }
                // "'Siege That' Builder - " and the map's name
                int const titleY = DAT_MenuHandlerState.y + 35;
                int const titleX = DAT_MenuHandlerState.x + 140;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, 34), titleX,
                    titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 17, FALSE, 0);
                // " - "
                DAT_TextManagerObject.renderTextToScreen(s___005a2304, DAT_MenuHandlerState.x + 140,
                    DAT_MenuHandlerState.y + 35, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 17,
                    TRUE, 0);
                if (INT_00b960e4 == 0) {
                    // "Untitled"
                    int const untitledY = DAT_MenuHandlerState.y + 35;
                    int const untitledX = DAT_MenuHandlerState.x + 140;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, 24),
                        untitledX, untitledY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 17, TRUE,
                        0);
                } else {
                    int const nameY = DAT_MenuHandlerState.y + 35;
                    int const nameX = DAT_MenuHandlerState.x + 140;
                    TCHAR* const name = DAT_UserTextHandlerState.getTextArrayPointer(2);
                    DAT_TextManagerObject.renderTextToScreen(name, nameX, nameY, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 17, TRUE, 0);
                }

                if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
                    // the minimap preview, centred on (x, y)
                    int x = DAT_MenuHandlerState.x + 600;
                    int y = DAT_MenuHandlerState.y + 240;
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
                    case OpenSHC::Map::MC_MAP_SIZE_100:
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

                    // the size label at the top right; a local for its x, not x += previewSize, as in the original
                    int const labelX = x + previewSize;
                    DAT_PencilRenderCore.dimBox(
                        labelX - DAT_TextManagerObject.computeTextWidth(sizeText, 19) - 15, y - 15, labelX, y);
                    DAT_TextManagerObject.renderInGameTextWithShadow(sizeText, labelX - 5, y - 11,
                        OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB,
                        OpenSHC::Rendering::Colors::COL_000000, 19, FALSE, 0);
                }
                if (DAT_MenuTextInputState.field_0xa4 != 0) {
                    INT_00b95f68 = 0;
                    DAT_MenuTextInputState.field_0xa4 = 0;
                }
                INT_00b960ec
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].buildingEntryInfos[0].id
                    != 0;
            }

        }
    }
}
}
