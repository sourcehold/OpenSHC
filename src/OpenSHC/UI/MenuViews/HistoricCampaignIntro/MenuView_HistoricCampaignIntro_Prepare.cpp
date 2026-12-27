#include "../HistoricCampaignIntro.func.hpp"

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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DBE40
        // FUNCTION: STRONGHOLDCRUSADER 0x004DBAF0
        void HistoricCampaignIntro::MenuView_HistoricCampaignIntro_Prepare()
        {
            OpenSHC::UI::MenuItems::Campaign::PrepareHistoryBook();
            // the campaign's picture
            switch (DAT_GameCore.historicCampaignNumber) {
            case 1:
                // "c1pic.tgx"
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(s_c1pic_tgx_005ab0ec);
                break;
            case 2:
                // "c2pic.tgx"
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(s_c2pic_tgx_005ab0e0);
                break;
            case 3:
                // "c3pic.tgx"
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(s_c3pic_tgx_005ab0d4);
                break;
            case 4:
                // "c4pic.tgx"
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(s_c4pic_tgx_005ab0c8);
                break;
            }
            // the campaign's title and opening text, the first two of its six in TEXT_CAMPAIGN_INFO
            DAT_NumberOfStoredMenuStrings = 0;
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    DE::SHCDE::TEXT_CAMPAIGN_INFO, DAT_GameCore.historicCampaignNumber * 6 - 5));
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    DE::SHCDE::TEXT_CAMPAIGN_INFO, DAT_GameCore.historicCampaignNumber * 6 - 4));
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            FLOAT_00ec0834 = 0.0;
            DAT_00ed2780 = 1;
            OpenSHC::Util::Timing::TicksStartCounter();
        }

    }
}
}
