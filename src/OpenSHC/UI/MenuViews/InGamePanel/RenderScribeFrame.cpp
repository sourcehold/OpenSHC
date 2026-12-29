#include "../InGamePanel.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004334A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00433260
        void InGamePanel::RenderScribeFrame()
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            if (DAT_GameCore.scribeAnimationFrame <= 0) {
                DAT_GameCore.scribeAnimationFrame = 1;
            } else if (DAT_GameCore.scribeAnimationFrame > 44) {
                DAT_GameCore.scribeAnimationFrame = 44;
            }
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_SCRIBE, DAT_GameCore.scribeAnimationFrame,
                DAT_MenuHandlerState.x + 704, DAT_MenuHandlerState.y + 399);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_BUILD_MENU
                || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM
                || DAT_GameCore.isTimeHalted
                || OpenSHC::UI::DisplayElements::GetIfDisplayElementStateNotZero(
                    OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO)) {
                return;
            }
#ifdef OPENSHC_CJK
            // the year before the month
            DAT_TextManagerObject.renderNumberWithShadow(DAT_GameState.mapAndTime.year, DAT_MenuHandlerState.x + 292,
                DAT_WindowAndDirectDraw.resolutionY - 20, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
            int const monthY = DAT_WindowAndDirectDraw.resolutionY - 20;
            int const monthX = DAT_MenuHandlerState.x + 298;
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameState.mapAndTime.month),
                monthX, monthY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
#else
            int const textY = DAT_WindowAndDirectDraw.resolutionY - 20;
            int const textX = DAT_MenuHandlerState.x + 292;
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameState.mapAndTime.month),
                textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberWithShadow(DAT_GameState.mapAndTime.year, DAT_MenuHandlerState.x + 296,
                DAT_WindowAndDirectDraw.resolutionY - 20, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
#endif
        }

    }
}
}
