#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047F0A0
    // FUNCTION: STRONGHOLDCRUSADER 0x0047EED0
    void GameSynchronyState::renderDebugDataSplitInfo(int x, int y, int width, int height)
    {
        int const left = x + 2;
        // "Splinter box "
        DAT_TextManagerObject.renderTextToScreen(
            S_SPLINTER_BOX_005A725C, left, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        if (this->splinterType == 0) {
            // " - Chimps"
            DAT_TextManagerObject.renderTextToScreen(
                S___CHIMPS_005A7250, left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, TRUE, 0);
        } else if (this->splinterType == 1) {
            // " - Structures"
            DAT_TextManagerObject.renderTextToScreen(
                S___STRUCTURES_005A7240, left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, TRUE, 0);
        } else if (this->splinterType == 2) {
            // " - Vegetation"
            DAT_TextManagerObject.renderTextToScreen(
                S___VEGETATION_005A7230, left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, TRUE, 0);
        } else if (this->splinterType == 3) {
            // " - Tribes"
            DAT_TextManagerObject.renderTextToScreen(
                S___TRIBES_005A7224, left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, TRUE, 0);
        } else if (this->splinterType == 4) {
            // " - Players"
            DAT_TextManagerObject.renderTextToScreen(
                S___PLAYERS_005A7218, left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, TRUE, 0);
        } else if (this->splinterType == 5) {
            // " - Game elements"
            DAT_TextManagerObject.renderTextToScreen(
                S___GAME_ELEMENTS_005A7204, left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, TRUE, 0);
        }
        // "Total split data items:  "
        DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_DATA_ITEMS__005A71E8, left, y + 28, Text::TTA_LEFT,
            Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->totalSplitDataItems, left + 10, y + 28, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        if (this->splinterType == 0) {
            // "Total split chimps:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_CHIMPS__005A71D0, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                this->totalSplitChimps, left + 10, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            // "First split chimp:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_CHIMP__005A71B8, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                this->firstSplitChimps, left + 210, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            // The first ten unit hashes of players 1 and 2, red where they differ.
            // The column lives only here and steps after the unit, in the for header: other forms swap y and the
            // column.
            int column = left + 10;
            for (int unit = 1; unit < 11; ++unit, column += 40) {
                uint color;
                if (this->HASH_Units[1][unit] == this->HASH_Units[2][unit]) {
                    color = Rendering::Colors::COL_FFFFFF;
                } else {
                    color = Rendering::Colors::COL_0000FF;
                }
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    this->HASH_Units[1][unit], column, y + 70, Text::TTA_LEFT, color, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    this->HASH_Units[2][unit], column, y + 84, Text::TTA_LEFT, color, 18, FALSE, 0);
            }
        } else if (this->splinterType == 1) {
            // "Total split structures:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_STRUCTURES__005A719C, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->totalSplitStructures, left + 10, y + 42,
                Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            // "First split structure:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_STRUCTURE__005A7180, left + 200, y + 42,
                Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->firstSplitStructures, left + 210, y + 42,
                Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        } else if (this->splinterType == 2) {
            // "Total split veg:  "
            DAT_TextManagerObject.renderTextToScreen(
                S_TOTAL_SPLIT_VEG__005A716C, left, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                this->totalSplitVeg, left + 10, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            // "First split veg:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_VEG__005A7158, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                this->firstSplitVeg, left + 210, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        } else if (this->splinterType == 3) {
            // "Total split tribes:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_TRIBES__005A7140, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                this->totalSplitTribes, left + 10, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            // "First split tribe:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_TRIBE__005A7128, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                this->firstSplitTribe, left + 210, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        } else if (this->splinterType == 4) {
            // "Total split players:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_PLAYERS__005A7110, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitPlayers, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split player:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_PLAYER__005A70F8, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitPlayer, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        } else if (this->splinterType == 5) {
            // "Total split elements:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_ELEMENTS__005A70E0, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitElements, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split element:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_ELEMENT__005A70C8, left + 200, y + 42,
                Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitElement, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        } else if (this->splinterType == 6) {
            // "Total split layers:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_LAYERS__005A70B0, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitLayers, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split layer:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_LAYER__005A7098, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitLayer, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        } else if (this->splinterType == 7) {
            // "Total split flies:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_FLIES__005A7080, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitFlies, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split fly:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_FLY__005A706C, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitFly, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        } else if (this->splinterType == 8) {
            // "Total split moats:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_MOATS__005A7054, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitMoats, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split moat:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_MOAT__005A7040, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitMoat, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        } else if (this->splinterType == 9) {
            // "Total split teleports:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_TELEPORTS__005A7024, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitTeleports, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split teleport:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_TELEPORT__005A700C, left + 200, y + 42,
                Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitTeleports, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        } else if (this->splinterType == 10) {
            // "Total split pitch ditchs:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_PITCH_DITCHS__005A6FF0, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitPitchDitches, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split pitch ditch:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_PITCH_DITCH__005A6FD4, left + 200, y + 42,
                Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitPitchDitch, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        } else if (this->splinterType == 11) {
            // "Total split zones:  "
            DAT_TextManagerObject.renderTextToScreen(S_TOTAL_SPLIT_ZONES__005A6FBC, left, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->totalSplitZones, left + 10, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
            // "First split zone:  "
            DAT_TextManagerObject.renderTextToScreen(S_FIRST_SPLIT_ZONE__005A6FA8, left + 200, y + 42, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                this->firstSplitZone, left + 210, y + 42, Rendering::Colors::COL_0080FF, 18, TRUE);
        }
    }

}
}
