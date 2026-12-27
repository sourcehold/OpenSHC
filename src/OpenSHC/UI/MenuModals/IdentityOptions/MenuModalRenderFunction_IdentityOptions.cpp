#include "../IdentityOptions.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"

#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/TIME_IdentityOptions.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491C20
        // FUNCTION: STRONGHOLDCRUSADER 0x00491AC0
        void IdentityOptions::MenuModalRenderFunction_IdentityOptions(int x, int y, int width, int height)
        {
            uint animFrame = (timeGetTime() - TIME_IdentityOptions) / 100;
            if (animFrame > 15) {
                animFrame = 0;
                TIME_IdentityOptions = timeGetTime();
            }
            // "Set-up Identity"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 45, x, y, width, height);
            int const xPos = x + 310;
            // "Crusader or Arabic Lord"
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 50), xPos,
                y + 110, 165, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
            // "Choose Portrait"
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 51), xPos,
                y + 210, 165, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
            DAT_CurrentlyRenderedSpriteID = OpenSHC::DE::SHCDE::GM_BODY_LORD;
            if (DAT_GameCore.selectedLordType != 0) {
                DAT_CurrentlyRenderedSpriteID = OpenSHC::DE::SHCDE::GM_BODY_ARABIC_LORD;
            }
            DAT_RenderedUnitOwner = 1;
            if (DAT_CurrentlyRenderedSpriteID == OpenSHC::DE::SHCDE::GM_BODY_LORD) {
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_BODY_LORD, animFrame * 8 + 131, x + 115, y + 75);
            }
            if (DAT_CurrentlyRenderedSpriteID == OpenSHC::DE::SHCDE::GM_BODY_ARABIC_LORD) {
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_BODY_ARABIC_LORD, animFrame * 8 + 5, x + 120, y + 75);
            }
        }

    }
}
}
