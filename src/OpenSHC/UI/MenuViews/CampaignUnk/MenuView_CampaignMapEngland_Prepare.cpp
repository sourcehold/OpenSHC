#include "../CampaignUnk.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/Unknown27CampaignUnk.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00ec02f4.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/INT_00eb9b44.hpp"
#include "OpenSHC/Globals/INT_00eb9b4c.hpp"
#include "OpenSHC/Globals/INT_00ec0838.hpp"
#include "OpenSHC/Globals/INT_00ed2778.hpp"
#include "OpenSHC/Globals/INT_00ed277c.hpp"
#include "OpenSHC/Globals/INT_00ed27b0.hpp"
#include "OpenSHC/Globals/INT_00ed3068.hpp"
#include "OpenSHC/Globals/INT_00ed3110.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb9afc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DD020
        // FUNCTION: STRONGHOLDCRUSADER 0x004DCC90
        void CampaignUnk::MenuView_CampaignMapEngland_Prepare()
        {
            OpenSHC::UI::MenuViews::Campaign::ColorEntireScreen(COL_BLACK.shortValue);
            // INT_00ed3110: set by ParseCampaignMapHotspotBitmap, so the hotspot picture is read only once
            if (!INT_00ed3110) {
                OpenSHC::UI::MenuItems::Unknown27CampaignUnk::ParseCampaignMapHotspotBitmap();
            }
            INT_00ed27b0 = 0;
            INT_00eb9b4c = 0;
            INT_00eb9b44 = 0;
            if (DAT_GameCore.missionNumber1to20 > 1) {
                // field_0x28 is the first of one row per mission, each holding the state of the 20 map regions
                Game::CampaignInfoStruct1 const* rows;
                // Match-driven: both arms are the same and the test leaves no code. Its two compares of memory with 3
                // make the constant 3 a register candidate that is live while the mission number is, and that wants
                // ecx (it is copied into the loop counter there), so the mission number gets edx as in the original.
                if (INT_00ed3068 == 3 || INT_00ed277c == 3) {
                    rows = &(&DAT_MissionDefinedData.campaignMapRegionStates)[DAT_GameCore.missionNumber1to20 - 2];
                } else {
                    rows = &(&DAT_MissionDefinedData.campaignMapRegionStates)[DAT_GameCore.missionNumber1to20 - 2];
                }
                // collect the regions (1 to 20) that change from the previous mission's row to this one's
                for (int region = 1; region <= countof(rows->sub.regionStates); region++) {
                    if (rows[1].sub.regionStates[region - 1] != rows[0].sub.regionStates[region - 1]) {
                        INT_ARRAY_00eb9afc[INT_00ed27b0] = region;
                        INT_00ed27b0++;
                    }
                }
                // the copy names the row from the mission index again (through `rows` the row base is formed with add)
                for (int region = 0; region < countof(DAT_00ec02f4.regionStates); region++) {
                    DAT_00ec02f4.regionStates[region]
                        = (&DAT_MissionDefinedData.campaignMapRegionStates)[DAT_GameCore.missionNumber1to20 - 2]
                              .sub.regionStates[region];
                }
            } else {
                for (int region = 0; region < countof(DAT_00ec02f4.regionStates); region++) {
                    DAT_00ec02f4.regionStates[region]
                        = DAT_MissionDefinedData.campaignMapRegionStates.sub.regionStates[region];
                }
            }
            INT_00ed2778 = 0;
            if (!INT_00ed27b0) {
                INT_00eb9b4c = 100;
                INT_00eb9b44 = timeGetTime();
            }
            INT_00ed277c = 0;
            INT_00ed3068 = 0;
            INT_00ec0838 = 0;
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            DAT_TextureRenderCoreObject.loadGfxFile(s_campaign_map_england_tgx_005ab494);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_01_TGX_005AB478);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_02_TGX_005AB45C);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_03_TGX_005AB440);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_04_TGX_005AB424);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_05_TGX_005AB408);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_06_TGX_005AB3EC);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_07_TGX_005AB3D0);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_08_TGX_005AB3B4);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_09_TGX_005AB398);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_10_TGX_005AB37C);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_11_TGX_005AB360);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_12_TGX_005AB344);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_13_TGX_005AB328);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_14_TGX_005AB30C);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_15_TGX_005AB2F0);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_16_TGX_005AB2D4);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_17_TGX_005AB2B8);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_18_TGX_005AB29C);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_19_TGX_005AB280);
            DAT_TextureRenderCoreObject.loadGFX8(S_CAMPAIGN_MAP_ENGLAND_20_TGX_005AB264);
            DAT_TextureRenderCoreObject.loadGfxFile(s_map_pig_tgx_005ab258);
            DAT_TextureRenderCoreObject.loadGfxFile(s_map_rat_tgx_005ab24c);
            DAT_TextureRenderCoreObject.loadGfxFile(s_map_snake_tgx_005ab23c);
            DAT_TextureRenderCoreObject.loadGfxFile(s_map_wolf_tgx_005ab22c);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            OpenSHC::Util::Timing::TicksStartCounter();
        }

    }
}
}
