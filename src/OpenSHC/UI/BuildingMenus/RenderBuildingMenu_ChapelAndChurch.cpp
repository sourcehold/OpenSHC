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
        int const buildingID = DAT_BuildingsState::instance.menuSelectedBuildingID;
        BuildingTypeShort const buildingType
            = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID].buildingType;
        // the title
        if (buildingType == OpenSHC::Map::Buildings::BT_CHAPEL) {
            int titleY = DAT_MenuHandlerState::instance.y + 467;
            int titleX = DAT_MenuHandlerState::instance.x + 25;
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 16;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            // "Chapel"
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_IN_CHURCH, 0),
                titleX, titleY, alignment, color, fontSize, keepOffsetX, blendStrength);
        } else if (buildingType == OpenSHC::Map::Buildings::BT_CHURCH) {
            int titleY = DAT_MenuHandlerState::instance.y + 467;
            int titleX = DAT_MenuHandlerState::instance.x + 25;
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 16;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            // "Church"
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_IN_CHURCH, 3),
                titleX, titleY, alignment, color, fontSize, keepOffsetX, blendStrength);
        } else if (buildingType == OpenSHC::Map::Buildings::BT_CATHEDRAL) {
            int titleY = DAT_MenuHandlerState::instance.y + 467;
            int titleX = DAT_MenuHandlerState::instance.x + 25;
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 16;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            // "Cathedral"
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_IN_CHURCH, 4),
                titleX, titleY, alignment, color, fontSize, keepOffsetX, blendStrength);
        }

        // a wedding needs a priest
        if (DAT_BuildingsState::instance.buildings[buildingID].currentEmployeeCount == 0) {
            int blendStrength = 0;
            BOOLEnum keepOffsetX = FALSE;
            int fontSize = 18;
            BGR24 color = 0;
            TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
            int noticeY = DAT_MenuHandlerState::instance.y + 517;
            int noticeX = DAT_MenuHandlerState::instance.x + 175;
            // "No Wedding this month"
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, 34),
                noticeX, noticeY, alignment, color, fontSize, keepOffsetX, blendStrength);
            return;
        }
        // a new month picks a new couple, and the next line of the wife's profession's wedding texts
        // (DAT_00b9843c: a couple was found; DAT_00b98428/2c/30: text counters for brewer, tanner and other wives)
        if (DAT_GameState::instance.mapAndTime.month != INT_0061824c::instance) {
            INT_0061824c::instance = DAT_GameState::instance.mapAndTime.month;
            DAT_00b9843c::instance = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::chooseHusbandAndWife,
                DAT_UnitsState::ptr)((int*)DAT_HusbandID::ptr, (int*)DAT_WifeID::ptr);
            if (DAT_00b9843c::instance == 0) {
                int blendStrength = 0;
                BOOLEnum keepOffsetX = FALSE;
                int fontSize = 18;
                BGR24 color = 0;
                TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
                int noticeY = DAT_MenuHandlerState::instance.y + 517;
                int noticeX = DAT_MenuHandlerState::instance.x + 175;
                // "No Wedding this month"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, 34),
                    noticeX, noticeY, alignment, color, fontSize, keepOffsetX, blendStrength);
                return;
            }
            DAT_HusbandUnitType::instance
                = (UnitTypeInt)(short)DAT_UnitsState::instance.units[DAT_HusbandID::instance].unitType;
            DAT_WifeUnitType::instance
                = (UnitTypeInt)(short)DAT_UnitsState::instance.units[DAT_WifeID::instance].unitType;
            switch (DAT_WifeUnitType::instance) {
            case OpenSHC::Map::Units::UT_BREWER:
                ++DAT_00b98428::instance;
                if (DAT_00b98428::instance > 9) {
                    DAT_00b98428::instance = 0;
                }
                break;
            case OpenSHC::Map::Units::UT_TANNER:
                ++DAT_00b9842c::instance;
                if (DAT_00b9842c::instance > 9) {
                    DAT_00b9842c::instance = 0;
                }
                break;
            default:
                ++DAT_00b98430::instance;
                if (DAT_00b98430::instance > 9) {
                    DAT_00b98430::instance = 0;
                }
            }
        }
        if (DAT_00b9843c::instance != 0) {
            // the couple is off when either of them changed profession since
            if (DAT_UnitsState::instance.units[DAT_HusbandID::instance].unitType != DAT_HusbandUnitType::instance) {
                DAT_00b9843c::instance = 0;
            }
            if (DAT_UnitsState::instance.units[DAT_WifeID::instance].unitType != DAT_WifeUnitType::instance) {
                DAT_00b9843c::instance = 0;
            }
            if (DAT_00b9843c::instance != 0) {
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::Drawing::TextureRenderCore_Func::renderLoadedGfx, DAT_TextureRenderCoreObject::ptr)(
                    1, DAT_MenuHandlerState::instance.x + 371, DAT_MenuHandlerState::instance.y + 480);
                int blendStrength = 0;
                int fontSize = 18;
                uint color = 0;
                int maxWidth = 350;
                // the wedding text: TEXT_MARRIAGE 1-10 for a brewer's, 12-21 for a tanner's and 23-32 for any other
                // wedding ("Who would have thought it ever possible.", "A dangerous liaison, I'd say.", ...)
                switch (DAT_WifeUnitType::instance) {
                case OpenSHC::Map::Units::UT_BREWER: {
                    int textY = DAT_MenuHandlerState::instance.y + 559;
                    int textX = DAT_MenuHandlerState::instance.x + 180;
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, DAT_00b98428::instance + 1),
                        textX, textY, maxWidth, color, fontSize, blendStrength);
                    break;
                }
                case OpenSHC::Map::Units::UT_TANNER:
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineTextUnk,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, DAT_00b9842c::instance + 12,
                        DAT_MenuHandlerState::instance.x + 180, DAT_MenuHandlerState::instance.y + 559, 350, 0, 18, 0);
                    break;
                default:
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineTextUnk,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, DAT_00b98430::instance + 23,
                        DAT_MenuHandlerState::instance.x + 180, DAT_MenuHandlerState::instance.y + 559, 350, 0, 18, 0);
                }
                // the couple's portraits and names
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_CurrentlyRenderedSpriteID::instance = MACRO_CALL_MEMBER(
                    OpenSHC::Map::Units::UnitsState_Func::getPeasantGmID, DAT_UnitsState::ptr)(DAT_HusbandID::instance);
                DAT_RenderedUnitOwner::instance = 0;
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)DAT_CurrentlyRenderedSpriteID::instance,
                    3, DAT_MenuHandlerState::instance.x + 130, DAT_MenuHandlerState::instance.y + 452);
                DAT_CurrentlyRenderedSpriteID::instance = MACRO_CALL_MEMBER(
                    OpenSHC::Map::Units::UnitsState_Func::getPeasantGmID, DAT_UnitsState::ptr)(DAT_WifeID::instance);
                DAT_RenderedUnitOwner::instance = 0;
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)DAT_CurrentlyRenderedSpriteID::instance,
                    3, DAT_MenuHandlerState::instance.x + 145, DAT_MenuHandlerState::instance.y + 477);
                int unitID = DAT_HusbandID::instance;
                char name = DAT_UnitsState::instance.units[DAT_HusbandID::instance].firstNameIndex;
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                if (name > 0) {
                    int nameBlendStrength = 0;
                    BOOLEnum keepOffsetX = FALSE;
                    int nameFontSize = 18;
                    BGR24 nameColor = 0;
                    TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
                    int nameY = DAT_MenuHandlerState::instance.y + 492;
                    int nameX = DAT_MenuHandlerState::instance.x + 215;
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PEASANT_NAMES, name),
                        nameX, nameY, alignment, nameColor, nameFontSize, keepOffsetX, nameBlendStrength);
                    name = DAT_UnitsState::instance.units[unitID].rng1_to_70;
                    if (name != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                            OpenSHC::DE::SHCDE::TEXT_PEASANT_SURNAMES, name, DAT_MenuHandlerState::instance.x + 220,
                            DAT_MenuHandlerState::instance.y + 492, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE);
                    }
                }
                unitID = DAT_WifeID::instance;
                name = DAT_UnitsState::instance.units[DAT_WifeID::instance].firstNameIndex;
                if (name > 0) {
                    int nameBlendStrength = 0;
                    BOOLEnum keepOffsetX = FALSE;
                    int nameFontSize = 18;
                    BGR24 nameColor = 0;
                    TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
                    int nameY = DAT_MenuHandlerState::instance.y + 517;
                    int nameX = DAT_MenuHandlerState::instance.x + 230;
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PEASANT_NAMES, name),
                        nameX, nameY, alignment, nameColor, nameFontSize, keepOffsetX, nameBlendStrength);
                    name = DAT_UnitsState::instance.units[unitID].rng1_to_70;
                    if (name != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                            OpenSHC::DE::SHCDE::TEXT_PEASANT_SURNAMES, name, DAT_MenuHandlerState::instance.x + 235,
                            DAT_MenuHandlerState::instance.y + 517, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE);
                    }
                }
                // a wedding is on: don't show "No Wedding this month"
                if (DAT_00b9843c::instance != 0) {
                    return;
                }
            }
        }
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSize = 18;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int noticeY = DAT_MenuHandlerState::instance.y + 517;
        int noticeX = DAT_MenuHandlerState::instance.x + 175;
        // "No Wedding this month"
        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MARRIAGE, 34),
            noticeX, noticeY, alignment, color, fontSize, keepOffsetX, blendStrength);
    }

}
}
