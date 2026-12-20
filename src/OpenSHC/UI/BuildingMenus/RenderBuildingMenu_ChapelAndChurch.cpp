#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00b98428.hpp"
#include "OpenSHC/Globals/DAT_00b9842c.hpp"
#include "OpenSHC/Globals/DAT_00b98430.hpp"
#include "OpenSHC/Globals/DAT_00b9843c.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_HusbandID.hpp"
#include "OpenSHC/Globals/DAT_HusbandUnitType.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WifeID.hpp"
#include "OpenSHC/Globals/DAT_WifeUnitType.hpp"
#include "OpenSHC/Globals/INT_0061824c.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Map::Buildings::BuildingTypeShort;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x0043C1E0
    void BuildingMenus::RenderBuildingMenu_ChapelAndChurch()
    {
        int const buildingID = DAT_BuildingsState.menuSelectedBuildingID;
        BuildingTypeShort const buildingType
            = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType;
        // the title
        if (buildingType == OpenSHC::Map::Buildings::BT_CHAPEL) {
            int titleY = DAT_MenuHandlerState.y + 467;
            int titleX = DAT_MenuHandlerState.x + 25;
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 16;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            // "Chapel"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_CHURCH, 0), titleX,
                titleY, alignment, color, fontSize, keepOffsetX, blendStrength);
        } else if (buildingType == OpenSHC::Map::Buildings::BT_CHURCH) {
            int titleY = DAT_MenuHandlerState.y + 467;
            int titleX = DAT_MenuHandlerState.x + 25;
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 16;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            // "Church"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_CHURCH, 3), titleX,
                titleY, alignment, color, fontSize, keepOffsetX, blendStrength);
        } else if (buildingType == OpenSHC::Map::Buildings::BT_CATHEDRAL) {
            int titleY = DAT_MenuHandlerState.y + 467;
            int titleX = DAT_MenuHandlerState.x + 25;
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 16;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            // "Cathedral"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_CHURCH, 4), titleX,
                titleY, alignment, color, fontSize, keepOffsetX, blendStrength);
        }

        // a wedding needs a priest
        if (DAT_BuildingsState.buildings[buildingID].currentEmployeeCount == 0) {
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 18;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            int noticeY = DAT_MenuHandlerState.y + 517;
            int noticeX = DAT_MenuHandlerState.x + 175;
            // "No Wedding this month"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, 34), noticeX,
                noticeY, alignment, color, fontSize, keepOffsetX, blendStrength);
            return;
        }
        // a new month picks a new couple, and the next line of the wife's profession's wedding texts
        // (DAT_00b9843c: a couple was found; DAT_00b98428/2c/30: text counters for brewer, tanner and other wives)
        if (DAT_GameState.mapAndTime.month != INT_0061824c) {
            INT_0061824c = DAT_GameState.mapAndTime.month;
            DAT_00b9843c = DAT_UnitsState.chooseHusbandAndWife((int*)&DAT_HusbandID, (int*)&DAT_WifeID);
            if (DAT_00b9843c == 0) {
                int blendStrength = 0;
                BOOLEnum keepOffsetX = FALSE;
                int fontSize = 18;
                BGR24 color = 0;
                TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
                int noticeY = DAT_MenuHandlerState.y + 517;
                int noticeX = DAT_MenuHandlerState.x + 175;
                // "No Wedding this month"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, 34), noticeX,
                    noticeY, alignment, color, fontSize, keepOffsetX, blendStrength);
                return;
            }
            DAT_HusbandUnitType = (UnitTypeInt)(short)DAT_UnitsState.units[DAT_HusbandID].unitType;
            DAT_WifeUnitType = (UnitTypeInt)(short)DAT_UnitsState.units[DAT_WifeID].unitType;
            switch (DAT_WifeUnitType) {
            case OpenSHC::Map::Units::UT_BREWER:
                ++DAT_00b98428;
                if (DAT_00b98428 > 9) {
                    DAT_00b98428 = 0;
                }
                break;
            case OpenSHC::Map::Units::UT_TANNER:
                ++DAT_00b9842c;
                if (DAT_00b9842c > 9) {
                    DAT_00b9842c = 0;
                }
                break;
            default:
                ++DAT_00b98430;
                if (DAT_00b98430 > 9) {
                    DAT_00b98430 = 0;
                }
            }
        }
        if (DAT_00b9843c != 0) {
            // the couple is off when either of them changed profession since
            if (DAT_UnitsState.units[DAT_HusbandID].unitType != DAT_HusbandUnitType) {
                DAT_00b9843c = 0;
            }
            if (DAT_UnitsState.units[DAT_WifeID].unitType != DAT_WifeUnitType) {
                DAT_00b9843c = 0;
            }
            if (DAT_00b9843c != 0) {
                DAT_TextureRenderCoreObject.renderLoadedGfx(
                    1, DAT_MenuHandlerState.x + 371, DAT_MenuHandlerState.y + 480);
                int blendStrength = 0;
                int fontSize = 18;
                uint color = 0;
                int maxWidth = 350;
                // the wedding text: TEXT_MARRIAGE 1-10 for a brewer's, 12-21 for a tanner's and 23-32 for any other
                // wedding ("Who would have thought it ever possible.", "A dangerous liaison, I'd say.", ...)
                switch (DAT_WifeUnitType) {
                case OpenSHC::Map::Units::UT_BREWER: {
                    int textY = DAT_MenuHandlerState.y + 559;
                    int textX = DAT_MenuHandlerState.x + 180;
                    DAT_TextManagerObject.renderMultilineText(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                  OpenSHC::DE::SHCDE::TEXT_MARRIAGE, DAT_00b98428 + 1),
                        textX, textY, maxWidth, color, fontSize, blendStrength);
                    break;
                }
                case OpenSHC::Map::Units::UT_TANNER:
                    DAT_TextManagerObject.renderMultilineTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_MARRIAGE,
                        DAT_00b9842c + 12, DAT_MenuHandlerState.x + 180, DAT_MenuHandlerState.y + 559, 350, 0, 18, 0);
                    break;
                default:
                    DAT_TextManagerObject.renderMultilineTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_MARRIAGE,
                        DAT_00b98430 + 23, DAT_MenuHandlerState.x + 180, DAT_MenuHandlerState.y + 559, 350, 0, 18, 0);
                }
                // the couple's portraits and names
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                // each sprite ID waits in a local: the original stores the owner first
                int const husbandGm = DAT_UnitsState.getPeasantGmID(DAT_HusbandID);
                DAT_RenderedUnitOwner = 0;
                DAT_CurrentlyRenderedSpriteID = husbandGm;
                DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)DAT_CurrentlyRenderedSpriteID, 3,
                    DAT_MenuHandlerState.x + 130, DAT_MenuHandlerState.y + 452);
                int const wifeGm = DAT_UnitsState.getPeasantGmID(DAT_WifeID);
                DAT_RenderedUnitOwner = 0;
                DAT_CurrentlyRenderedSpriteID = wifeGm;
                DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)DAT_CurrentlyRenderedSpriteID, 3,
                    DAT_MenuHandlerState.x + 145, DAT_MenuHandlerState.y + 477);
                int unitID = DAT_HusbandID;
                char name = DAT_UnitsState.units[DAT_HusbandID].firstNameIndex;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                if (name > 0) {
                    int nameBlendStrength = 0;
                    BOOLEnum keepOffsetX = FALSE;
                    int nameFontSize = 18;
                    BGR24 nameColor = 0;
                    TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
                    int nameY = DAT_MenuHandlerState.y + 492;
                    int nameX = DAT_MenuHandlerState.x + 215;
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_PEASANT_NAMES, name),
                        nameX, nameY, alignment, nameColor, nameFontSize, keepOffsetX, nameBlendStrength);
                    name = DAT_UnitsState.units[unitID].rng1_to_70;
                    if (name != 0) {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_PEASANT_SURNAMES,
                            name, DAT_MenuHandlerState.x + 220, DAT_MenuHandlerState.y + 492, OpenSHC::Text::TTA_LEFT,
                            0, 18, TRUE);
                    }
                }
                unitID = DAT_WifeID;
                name = DAT_UnitsState.units[DAT_WifeID].firstNameIndex;
                if (name > 0) {
                    int nameBlendStrength = 0;
                    BOOLEnum keepOffsetX = FALSE;
                    int nameFontSize = 18;
                    BGR24 nameColor = 0;
                    TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
                    int nameY = DAT_MenuHandlerState.y + 517;
                    int nameX = DAT_MenuHandlerState.x + 230;
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_PEASANT_NAMES, name),
                        nameX, nameY, alignment, nameColor, nameFontSize, keepOffsetX, nameBlendStrength);
                    name = DAT_UnitsState.units[unitID].rng1_to_70;
                    if (name != 0) {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_PEASANT_SURNAMES,
                            name, DAT_MenuHandlerState.x + 235, DAT_MenuHandlerState.y + 517, OpenSHC::Text::TTA_LEFT,
                            0, 18, TRUE);
                    }
                }
                // a wedding is on: don't show "No Wedding this month"
                if (DAT_00b9843c != 0) {
                    return;
                }
            }
        }
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSize = 18;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int noticeY = DAT_MenuHandlerState.y + 517;
        int noticeX = DAT_MenuHandlerState.x + 175;
        // "No Wedding this month"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, 34), noticeX, noticeY,
            alignment, color, fontSize, keepOffsetX, blendStrength);
    }

}
}
