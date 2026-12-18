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

        // FUNCTION: STRONGHOLDCRUSADER 0x004DCC90
        void CampaignUnk::MenuView_CampaignUnk_Prepare()
        {
            MACRO_CALL(OpenSHC::UI::MenuViews::Campaign_Func::ColorEntireScreen)(COL_BLACK::instance.shortValue);
            // INT_00ed3110: set by ParseCampaignMapHotspotBitmap, so the hotspot picture is read only once
            if (!INT_00ed3110::instance) {
                MACRO_CALL(OpenSHC::UI::MenuItems::Unknown27CampaignUnk_Func::ParseCampaignMapHotspotBitmap)();
            }
            INT_00ed27b0::instance = 0;
            INT_00eb9b4c::instance = 0;
            INT_00eb9b44::instance = 0;
            if (DAT_GameCore::instance.missionNumber1to20 > 1) {
                // field_0x28 is the first of one row per mission, each holding the state of the 20 map regions
                Game::CampaignInfoStruct1 const* rows
                    = &(&DAT_MissionDefinedData::instance.field_0x28)[DAT_GameCore::instance.missionNumber1to20 - 2];
                // collect the regions (1 to 20) that change from the previous mission's row to this one's (counted from
                // 1: a 0-based counter moves the loop registers). The loop names both rows from the mission index
                // rather than through `rows`, with the next row as [1] of the current one; that is what makes MSVC give
                // the row pointer esi and the loop pointer edx as the original does.
                for (int region = 1; region <= countof(rows->sub.field_0x0); region++) {
                    if ((&(&DAT_MissionDefinedData::instance
                                .field_0x28)[DAT_GameCore::instance.missionNumber1to20 - 2])[1]
                            .sub.field_0x0[region - 1]
                        != (&DAT_MissionDefinedData::instance.field_0x28)[DAT_GameCore::instance.missionNumber1to20 - 2]
                            .sub.field_0x0[region - 1]) {
                        INT_ARRAY_00eb9afc::instance[INT_00ed27b0::instance] = region;
                        INT_00ed27b0::instance++;
                    }
                }
                for (int region = 0; region < countof(DAT_00ec02f4::instance.field_0x0); region++) {
                    DAT_00ec02f4::instance.field_0x0[region] = rows->sub.field_0x0[region];
                }
            } else {
                for (int region = 0; region < countof(DAT_00ec02f4::instance.field_0x0); region++) {
                    DAT_00ec02f4::instance.field_0x0[region]
                        = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[region];
                }
            }
            INT_00ed2778::instance = 0;
            if (!INT_00ed27b0::instance) {
                INT_00eb9b4c::instance = 100;
                INT_00eb9b44::instance = timeGetTime();
            }
            INT_00ed277c::instance = 0;
            INT_00ed3068::instance = 0;
            INT_00ec0838::instance = 0;
            DAT_TextureRenderCoreObject::instance.totalLoadedGfx = 0;
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_campaign_map_england_tgx_005ab494);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_01_TGX_005AB478);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_02_TGX_005AB45C);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_03_TGX_005AB440);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_04_TGX_005AB424);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_05_TGX_005AB408);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_06_TGX_005AB3EC);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_07_TGX_005AB3D0);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_08_TGX_005AB3B4);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_09_TGX_005AB398);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_10_TGX_005AB37C);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_11_TGX_005AB360);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_12_TGX_005AB344);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_13_TGX_005AB328);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_14_TGX_005AB30C);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_15_TGX_005AB2F0);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_16_TGX_005AB2D4);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_17_TGX_005AB2B8);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_18_TGX_005AB29C);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_19_TGX_005AB280);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                S_CAMPAIGN_MAP_ENGLAND_20_TGX_005AB264);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_map_pig_tgx_005ab258);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_map_rat_tgx_005ab24c);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_map_snake_tgx_005ab23c);
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_map_wolf_tgx_005ab22c);
            MACRO_CALL(OpenSHC::UI::MenuViews::General_Func::LoadTGX_shc_back)();
            MACRO_CALL(OpenSHC::Util::Timing_Func::TicksStartCounter)();
        }

    }
}
}
