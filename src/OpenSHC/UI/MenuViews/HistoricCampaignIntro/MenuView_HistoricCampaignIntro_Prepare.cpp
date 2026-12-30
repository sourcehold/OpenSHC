#include "../HistoricCampaignIntro.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/Campaign.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/string-macros.hpp"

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
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(S_C1PIC_TGX_005AB0EC);
                break;
            case 2:
                // "c2pic.tgx"
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(S_C2PIC_TGX_005AB0E0);
                break;
            case 3:
                // "c3pic.tgx"
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(S_C3PIC_TGX_005AB0D4);
                break;
            case 4:
                // "c4pic.tgx"
                DAT_00eb0b20 = DAT_TextureRenderCoreObject.loadGfxFile(S_C4PIC_TGX_005AB0C8);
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
