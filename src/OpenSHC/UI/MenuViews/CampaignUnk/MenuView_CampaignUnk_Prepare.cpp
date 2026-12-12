#include "../CampaignUnk.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"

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
            MACRO_CALL(UI::Helpers_Func::ColorEntireScreen)(COL_BLACK::instance.shortValue);
            if (!INT_00ed3110::instance) {
                MACRO_CALL(UI::Helpers_Func::ParseCampaignMapHotspotBitmap)();
            }
            INT_00ed27b0::instance = 0;
            INT_00eb9b4c::instance = 0;
            INT_00eb9b44::instance = 0;
            if (DAT_GameCore::instance.missionNumber1to20 > 1) {
                int prev = DAT_GameCore::instance.missionNumber1to20 - 2;
                for (int i = 1; i <= 20; i++) {
                    if ((&DAT_MissionDefinedData::instance.field_0x28)[prev + 1].sub.field_0x0[i - 1]
                        != (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[i - 1]) {
                        INT_ARRAY_00eb9afc::instance[INT_00ed27b0::instance] = i;
                        INT_00ed27b0::instance = INT_00ed27b0::instance + 1;
                    }
                }
                DAT_00ec02f4::instance.field_0x0[0]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[0];
                DAT_00ec02f4::instance.field_0x0[1]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[1];
                DAT_00ec02f4::instance.field_0x0[2]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[2];
                DAT_00ec02f4::instance.field_0x0[3]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[3];
                DAT_00ec02f4::instance.field_0x0[4]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[4];
                DAT_00ec02f4::instance.field_0x0[5]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[5];
                DAT_00ec02f4::instance.field_0x0[6]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[6];
                DAT_00ec02f4::instance.field_0x0[7]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[7];
                DAT_00ec02f4::instance.field_0x0[8]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[8];
                DAT_00ec02f4::instance.field_0x0[9]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[9];
                DAT_00ec02f4::instance.field_0x0[10]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[10];
                DAT_00ec02f4::instance.field_0x0[11]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[11];
                DAT_00ec02f4::instance.field_0x0[12]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[12];
                DAT_00ec02f4::instance.field_0x0[13]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[13];
                DAT_00ec02f4::instance.field_0x0[14]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[14];
                DAT_00ec02f4::instance.field_0x0[15]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[15];
                DAT_00ec02f4::instance.field_0x0[16]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[16];
                DAT_00ec02f4::instance.field_0x0[17]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[17];
                DAT_00ec02f4::instance.field_0x0[18]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[18];
                DAT_00ec02f4::instance.field_0x0[19]
                    = (&DAT_MissionDefinedData::instance.field_0x28)[prev].sub.field_0x0[19];
            } else {
                DAT_00ec02f4::instance.field_0x0[0] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[0];
                DAT_00ec02f4::instance.field_0x0[1] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[1];
                DAT_00ec02f4::instance.field_0x0[2] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[2];
                DAT_00ec02f4::instance.field_0x0[3] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[3];
                DAT_00ec02f4::instance.field_0x0[4] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[4];
                DAT_00ec02f4::instance.field_0x0[5] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[5];
                DAT_00ec02f4::instance.field_0x0[6] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[6];
                DAT_00ec02f4::instance.field_0x0[7] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[7];
                DAT_00ec02f4::instance.field_0x0[8] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[8];
                DAT_00ec02f4::instance.field_0x0[9] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[9];
                DAT_00ec02f4::instance.field_0x0[10] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[10];
                DAT_00ec02f4::instance.field_0x0[11] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[11];
                DAT_00ec02f4::instance.field_0x0[12] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[12];
                DAT_00ec02f4::instance.field_0x0[13] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[13];
                DAT_00ec02f4::instance.field_0x0[14] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[14];
                DAT_00ec02f4::instance.field_0x0[15] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[15];
                DAT_00ec02f4::instance.field_0x0[16] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[16];
                DAT_00ec02f4::instance.field_0x0[17] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[17];
                DAT_00ec02f4::instance.field_0x0[18] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[18];
                DAT_00ec02f4::instance.field_0x0[19] = DAT_MissionDefinedData::instance.field_0x28.sub.field_0x0[19];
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
                "campaign_map_england.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_01.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_02.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_03.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_04.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_05.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_06.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_07.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_08.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_09.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_10.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_11.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_12.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_13.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_14.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_15.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_16.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_17.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_18.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_19.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGFX8, DAT_TextureRenderCoreObject::ptr)(
                "campaign_map_england_20.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                "map_pig.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                "map_rat.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                "map_snake.tgx");
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                "map_wolf.tgx");
            MACRO_CALL(UI::Helpers_Func::LoadTGX_shc_back)();
            MACRO_CALL(Rendering_Func::TicksStartCounter)();
            return;
        }

    }
}
}
