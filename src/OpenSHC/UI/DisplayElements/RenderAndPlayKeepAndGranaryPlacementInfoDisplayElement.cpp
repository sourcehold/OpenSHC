#include "../DisplayElements.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/BOOL_RelatedToInitialGranaryAndKeepPlacement.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1DA0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B1C30
        void RenderAndPlayKeepAndGranaryPlacementInfoDisplayElement(int posX, int posY, DWORD whichBuildingIsMissing)
        {
            if (!DAT_GameCore.getAreWeInAInGameMenu()
                || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL)) {
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 0);
                return;
            }
            // "Place a keep to site your castle" (10) or "Site your granary" (11)
            int numInGroup = whichBuildingIsMissing + 9;
            TCHAR* text
                = DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_FEEDBACK, numInGroup);
            int const textHeight
                = DAT_TextManagerObject.fontSizeClassArray[18].renderOrMeasureMultilineText(text, 0, 0, 580, 0, 0, 1);
            text = DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_FEEDBACK, numInGroup);
            int const textWidth
                = DAT_TextManagerObject.fontSizeClassArray[18].renderOrMeasureMultilineText(text, 0, 0, 580, 0, 0, 2);
            DAT_TextManagerObject.renderMultilineTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_FEEDBACK, numInGroup),
                posX - textWidth, posY - textHeight, 580, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 18, 0);
            if (whichBuildingIsMissing == 1 && !BOOL_RelatedToInitialGranaryAndKeepPlacement) {
                // "other_warning1.wav"
                DAT_SFXState.playWAVSFX(s_other_warning1_wav_005a77c0);
                BOOL_RelatedToInitialGranaryAndKeepPlacement = TRUE;
            }

            if (whichBuildingIsMissing == 2 && !BOOL_RelatedToInitialGranaryAndKeepPlacement) {
                // "other_warning2.wav"
                DAT_SFXState.playWAVSFX(s_other_warning2_wav_005a77ac);
                BOOL_RelatedToInitialGranaryAndKeepPlacement = TRUE;
            }
        }

    }
}
}
