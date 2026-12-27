#include "../HistoricMissionPicture.func.hpp"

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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB880
        // FUNCTION: STRONGHOLDCRUSADER 0x004DB4F0
        void HistoricMissionPicture::MenuView_HistoricMissionPicture_Prepare()
        {
            // the picture of the mission's campaign, five missions each: missions 1 to 5 show m1pic.tgx
            char fileName[16];
            // "m%dpic.tgx"
            OpenSHC::OS::_sprintf(fileName, s_m_dpic_tgx_005ab0a0, (DAT_GameCore.missionNumber1to20 - 1) / 5 + 1);
            OpenSHC::UI::MenuItems::Campaign::PrepareHistoryBook();
            DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(fileName);
            // the mission's story group: "Mission N" and its title
            DAT_NumberOfStoredMenuStrings = 0;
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
            FLOAT_00ec0834 = 0.0;
            DAT_00ed2780 = 1;
            OpenSHC::Util::Timing::TicksStartCounter();
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
        }

    }
}
}
