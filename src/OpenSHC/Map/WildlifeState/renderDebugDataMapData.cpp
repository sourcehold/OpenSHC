#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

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

    using Text::TextAlignment;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052C360
    // FUNCTION: STRONGHOLDCRUSADER 0x0052BF40
    void WildlifeState::renderDebugDataMapData(int x, int y, int width, int height)
    {
        int const x1 = x + 2;
        if (this->DAT_DebugDataMapDataDisplayType == 0) {
            DAT_TextManagerObject.renderTextToScreen(
                "Connect ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 1) {
            DAT_TextManagerObject.renderTextToScreen(
                "Chimps  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 2) {
            DAT_TextManagerObject.renderTextToScreen(
                "Farmland   ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 3) {
            DAT_TextManagerObject.renderTextToScreen(
                "Humans  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 4) {
            DAT_TextManagerObject.renderTextToScreen(
                "Mankind  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 5) {
            DAT_TextManagerObject.renderTextToScreen(
                "Deer  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 6) {
            DAT_TextManagerObject.renderTextToScreen(
                "Route  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 7) {
            DAT_TextManagerObject.renderTextToScreen(
                "Panic  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 8) {
            DAT_TextManagerObject.renderTextToScreen(
                "Siege  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        } else if (this->DAT_DebugDataMapDataDisplayType == 9) {
            DAT_TextManagerObject.renderTextToScreen(
                "Slink  ", x1 + 420, y + 4, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        }
        // render the squares
        for (int line = 0; line < 41; line++) {
            DAT_PencilRenderCore.drawLine(x1, y + line * 10, x1 + 400, y + line * 10, COL_WHITE.shortValue);
        }
        for (int line = 0; line < 41; line++) {
            DAT_PencilRenderCore.drawLine(x1 + line * 10, y, x1 + line * 10, y + 400, COL_WHITE.shortValue);
        }
        for (int row = 0; row < 40; row++) {
            for (int column = 0; column < 40; column++) {
                if (this->grid[column][row].firstMember <= 0) {
                    continue;
                }
                if (this->DAT_DebugDataMapDataDisplayType == 0) {
                    int const areaColour = this->grid[column][row].separateAreaID & 7;
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (areaColour == 1) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (areaColour == 2) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW.shortValue);
                    } else if (areaColour == 3) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_MODERATE_GREEN.shortValue);
                    } else if (areaColour == 4) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE.shortValue);
                    } else if (areaColour == 5) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_DARK_CYAN_GREY.shortValue);
                    } else if (areaColour == 6) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    } else if (areaColour == 7) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VERY_DARK_GREY.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 1) {
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].campgroundAreaTiles) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 2) {
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].farmFieldTiles) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_DARK_GREEN.shortValue);
                    } else if (this->grid[column][row].rabbitCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].isOnRallyPath) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE.shortValue);
                    } else if (this->grid[column][row].farmFieldProximity) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_DARK_CYAN_GREY.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 3) {
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].unstalkedUnitCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 4) {
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].unstalkedUnitCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].buildingTiles) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].dangerProximity) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 5) {
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].unstalkedUnitCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].buildingTiles) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].lionCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK.shortValue);
                    } else if (this->grid[column][row].camelCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK.shortValue);
                    } else if (this->grid[column][row].deerCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_MODERATE_GREEN.shortValue);
                    } else if (this->grid[column][row].dangerProximity) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 6) {
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].deerCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].lionCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE.shortValue);
                    } else if (this->grid[column][row].isOnRallyPath) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE.shortValue);
                    } else if (this->grid[column][row].floodLevel) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW.shortValue);
                    } else if (this->grid[column][row].dangerProximity) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 7) {
                    if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].field_0x48) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE.shortValue);
                    } else if (this->grid[column][row].deerCount) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].dangerProximity) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 8) {
                    if (this->grid[column][row].castleCoreLevel) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_WHITE.shortValue);
                    } else if (this->grid[column][row].castleExtent) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLACK.shortValue);
                    } else if (this->grid[column][row].castlebuildings) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BRIGHT_YELLOW.shortValue);
                    } else if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else if (this->grid[column][row].castleProximity) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE.shortValue);
                    } else if (this->grid[column][row].isAttackStagingCandidate) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                } else if (this->DAT_DebugDataMapDataDisplayType == 9) {
                    if (this->grid[column][row].isReachedFromSignpost) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_RED.shortValue);
                    } else if (this->grid[column][row].castleProximity) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_VIVID_BLUE.shortValue);
                    } else if (!this->grid[column][row].separateAreaID) {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_BLUE.shortValue);
                    } else {
                        DAT_PencilRenderCore.drawColorBox(x1 + column * 10 + 1, y + row * 10 + 1, x1 + column * 10 + 9,
                            y + row * 10 + 9, COL_LIME.shortValue);
                    }
                }
            }
        }
    }

}
}
