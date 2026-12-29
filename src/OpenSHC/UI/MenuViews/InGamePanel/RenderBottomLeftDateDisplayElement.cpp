#include "../InGamePanel.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00433F40
        // FUNCTION: STRONGHOLDCRUSADER 0x00433D00
        void InGamePanel::RenderBottomLeftDateDisplayElement(int posX, int posY, DWORD elementState)
        {
            if (DAT_GameCore.isTimeHalted
                || DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                return;
            }
            BOOLEnum const placementInfoShown = OpenSHC::UI::DisplayElements::GetIfDisplayElementStateNotZero(
                OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO);
            if (placementInfoShown
                || (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU
                    && (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM
                        || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_MERCENARYPOST))) {
                return;
            }
#ifdef OPENSHC_CJK
            // the year before the month
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.mapAndTime.year, posX, posY,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_000000, 18, FALSE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameState.mapAndTime.month),
                posX + 6, posY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_000000, 18, TRUE, 0);
#else
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameState.mapAndTime.month),
                posX, posY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_000000, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.mapAndTime.year, posX + 4, posY,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_000000, 18, TRUE, 0);
#endif
        }

    }
}
}
