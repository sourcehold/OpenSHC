#include "../WildlifeState.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Rendering/PencilRenderCore.func.hpp"
#include "OpenSHC/Map/Enums/DebugDataMapDataDisplayType.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_BLUE.hpp"
#include "OpenSHC/Globals/COL_BRIGHT_YELLOW.hpp"
#include "OpenSHC/Globals/COL_DARK_CYAN_GREY.hpp"
#include "OpenSHC/Globals/COL_DARK_GREEN.hpp"
#include "OpenSHC/Globals/COL_LIME.hpp"
#include "OpenSHC/Globals/COL_MODERATE_GREEN.hpp"
#include "OpenSHC/Globals/COL_RED.hpp"
#include "OpenSHC/Globals/COL_VERY_DARK_GREY.hpp"
#include "OpenSHC/Globals/COL_VIVID_BLUE.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052BF40
    void WildlifeState::renderDebugDataMapData(int x, int y, int width, int height)
    {
        int const x1 = x + 2;
        if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_CONNECT) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Connect_005abbcc, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_CHIMPS) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Chimps_005abbc0, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_FARMLAND) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Farmland_005abbb4, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_HUMANS) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Humans_005abba8, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_MANKIND) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Mankind_005abb9c, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_DEER) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Deer_005abb94, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_ROUTE) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Route_005abb8c, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_PANIC) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Panic_005abb84, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_SIEGE) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Siege_005abb7c, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_SLINK) {
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                s_Slink_005abb74, x1 + 420, y + 4, Text::TTA_LEFT, 0xffffff, 17, FALSE, 0);
        }
        // render the squares
        for (int line = 0; line < countof(this->grid) + 1; line++) {
            MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                x1, y + line * 10, x1 + 400, y + line * 10, COL_WHITE::instance.shortValue);
        }
        for (int line = 0; line < countof(this->grid) + 1; line++) {
            MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                x1 + line * 10, y, x1 + line * 10, y + 400, COL_WHITE::instance.shortValue);
        }
        for (int row = 0; row < countof(this->grid[0]); row++) {
            for (int column = 0; column < countof(this->grid); column++) {
                if (this->grid[column][row].firstMember <= 0) {
                    continue;
                }
                if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_CONNECT) {
                    int const areaColour = this->grid[column][row].separateAreaID & 7;
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (areaColour == 1) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (areaColour == 2) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW::instance.shortValue);
                    } else if (areaColour == 3) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_MODERATE_GREEN::instance.shortValue);
                    } else if (areaColour == 4) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE::instance.shortValue);
                    } else if (areaColour == 5) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_DARK_CYAN_GREY::instance.shortValue);
                    } else if (areaColour == 6) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    } else if (areaColour == 7) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VERY_DARK_GREY::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_CHIMPS) {
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].chimps) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_FARMLAND) {
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].farmFieldTiles) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_DARK_GREEN::instance.shortValue);
                    } else if (this->grid[column][row].rabbitCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].field_0x3c) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE::instance.shortValue);
                    } else if (this->grid[column][row].field_0x50) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_DARK_CYAN_GREY::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_HUMANS) {
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].unstalkedUnitCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_MANKIND) {
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].unstalkedUnitCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].buildingTiles) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].field_0x34) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_DEER) {
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].unstalkedUnitCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].buildingTiles) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].lionCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK::instance.shortValue);
                    } else if (this->grid[column][row].camelCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK::instance.shortValue);
                    } else if (this->grid[column][row].deerCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_MODERATE_GREEN::instance.shortValue);
                    } else if (this->grid[column][row].field_0x34) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_ROUTE) {
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].deerCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].lionCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].field_0x3c) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE::instance.shortValue);
                    } else if (this->grid[column][row].casDisRelated2) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW::instance.shortValue);
                    } else if (this->grid[column][row].field_0x34) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_PANIC) {
                    if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].field_0x48) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE::instance.shortValue);
                    } else if (this->grid[column][row].deerCount) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].field_0x34) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_SIEGE) {
                    if (this->grid[column][row].field_0x60) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE::instance.shortValue);
                    } else if (this->grid[column][row].field_0x64) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK::instance.shortValue);
                    } else if (this->grid[column][row].castlebuildings) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW::instance.shortValue);
                    } else if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].unknownNonZero01) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE::instance.shortValue);
                    } else if (this->grid[column][row].field_0x6c) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == Enums::DDMDDT_SLINK) {
                    if (this->grid[column][row].field_0x74) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED::instance.shortValue);
                    } else if (this->grid[column][row].unknownNonZero01) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE::instance.shortValue);
                    } else if (!this->grid[column][row].separateAreaID) {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE::instance.shortValue);
                    } else {
                        MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawColorBox,
                            DAT_PencilRenderCore::ptr)(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME::instance.shortValue);
                    }
                }
            }
        }
    }

} // namespace Map
} // namespace OpenSHC
