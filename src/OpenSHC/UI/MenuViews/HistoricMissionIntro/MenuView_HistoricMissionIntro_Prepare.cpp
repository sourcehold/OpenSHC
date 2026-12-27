#include "../HistoricMissionIntro.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/Campaign.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00eb0b20.hpp"
#include "OpenSHC/Globals/DAT_00ed2780.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_NumberOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/FLOAT_00ec0834.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::DE::SHCDE::eTextSections;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DBB00
        // FUNCTION: STRONGHOLDCRUSADER 0x004DB7B0
        void HistoricMissionIntro::MenuView_HistoricMissionIntro_Prepare()
        {
            OpenSHC::UI::MenuItems::Campaign::PrepareHistoryBook();
            // the mission's map
            char fileName[16];
            // "m%dmap.tgx"
            OpenSHC::OS::_sprintf(fileName, s_m_dmap_tgx_005ab0b8, DAT_GameCore.missionNumber1to20);
            DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(fileName);
            // the mission's story group: "Mission N", its title and the story
            DAT_NumberOfStoredMenuStrings = 0;
            // three calls (a loop over the text number: quick_diff 0.9677 -> 0.6903)
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    (eTextSections)((DAT_GameCore.missionNumber1to20 - 1) * 4
                        + OpenSHC::DE::SHCDE::TEXT_MISSION1_STORY),
                    0));
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    (eTextSections)((DAT_GameCore.missionNumber1to20 - 1) * 4
                        + OpenSHC::DE::SHCDE::TEXT_MISSION1_STORY),
                    1));
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    (eTextSections)((DAT_GameCore.missionNumber1to20 - 1) * 4
                        + OpenSHC::DE::SHCDE::TEXT_MISSION1_STORY),
                    2));
            FLOAT_00ec0834 = 0.0;
            DAT_00ed2780 = 1;
            // the story (stored text 2), 740 wide in font size 17
            OpenSHC::UI::MenuItems::Campaign::TrimStoredMenuString(2, 30, 380, 740, 0, 17);
            OpenSHC::Util::Timing::TicksStartCounter();
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
        }

    }
}
}
