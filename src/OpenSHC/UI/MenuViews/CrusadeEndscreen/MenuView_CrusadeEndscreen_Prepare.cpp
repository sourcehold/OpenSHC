#include "../CrusadeEndscreen.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/Campaign.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_NumberOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DF670
        // FUNCTION: STRONGHOLDCRUSADER 0x004DF2E0
        void CrusadeEndscreen::MenuView_CrusadeEndscreen_Prepare()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "sktrail_win.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_SKTRAIL_WIN_TGX_005AB768);
            // "endframe1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME1_TGX_005AB758);
            // "endframe2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME2_TGX_005AB748);
            // "endframe3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME3_TGX_005AB738);
            // "endframe4.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME4_TGX_005AB728);
            // "endframe5.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME5_TGX_005AB718);
            // "endframe6.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME6_TGX_005AB708);
            // "endframe7.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME7_TGX_005AB6F8);
            // "endframe8.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_ENDFRAME8_TGX_005AB6E8);
            // "jesterlast.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_JESTERLAST_TGX_005AB6D8);
            UI::Credits::ResetCredits();
            DAT_NumberOfStoredMenuStrings = 0;
            // the five texts are written out: a loop over them loses (quick_diff 0.9985 -> 0.9718)
            // "Congratulations!"
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKTRAIL_WIN, 0));
            // "Many have set out..."
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKTRAIL_WIN, 1));
            // "...but few will have survived this journey."
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKTRAIL_WIN, 2));
            // "You have bested the Crusader Trail!"
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKTRAIL_WIN, 3));
            // "You have bested the Crusader Extreme Trail!"
            OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKTRAIL_WIN, 4));
            UI::Credits::AppendCreditsSoundEntry(1, 0);
            // the repeated blocks are written out: the original has no loop here
            UI::Credits::AppendCreditsShowImageCommand(41, 0, 230, 203, 336, 168, 0, 1);
            UI::Credits::AppendCreditsTextCommand(15, 0, 15, 1, 402, 234, 0, 1);
            UI::Credits::AppendCreditsTextCommand(15, 0, 15, 0, 400, 232, 0, 1);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 1, 106, 53, 4);
            // "rt_vict1.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_RT_VICT1_BIK_005A78FC, 106, 53, 0, 0);
            // "fx\\speech\\rt_anger_04.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand((char*)S_FX_SPEECH_RT_ANGER_04_WAV_005AB6BC, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 2, 331, 24, 4);
            // "sn_vict2.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_SN_VICT2_BIK_005A78EC, 331, 24, 0, 0);
            // "fx\\speech\\sn_add_player.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand(
                (char*)S_FX_SPEECH_SN_ADD_PLAYER_WAV_005AB6A0, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 3, 557, 53, 4);
            // "pg_taunt2.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_PG_TAUNT2_BIK_005A7C44, 557, 53, 0, 0);
            // "fx\\speech\\pg_add_player.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand(
                (char*)S_FX_SPEECH_PG_ADD_PLAYER_WAV_005AB684, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 4, 640, 223, 4);
            // "wf_anger1.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_WF_ANGER1_BIK_005A7B20, 640, 223, 0, 0);
            // "fx\\speech\\wf_anger_04.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand((char*)S_FX_SPEECH_WF_ANGER_04_WAV_005AB668, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 5, 557, 394, 4);
            // "saladin_angry.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_SALADIN_ANGRY_BIK_005A7B0C, 557, 394, 0, 0);
            // "fx\\speech\\sa_extra_01.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand((char*)S_FX_SPEECH_SA_EXTRA_01_WAV_005AB64C, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 6, 332, 436, 4);
            // "sultan_natural.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_SULTAN_NATURAL_BIK_005A78A4, 332, 436, 0, 0);
            // "fx\\speech\\su_congrats_01.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand(
                (char*)S_FX_SPEECH_SU_CONGRATS_01_WAV_005AB62C, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 7, 106, 394, 4);
            // "richard_taunting.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_RICHARD_TAUNTING_BIK_005A7D00, 106, 394, 0, 0);
            // "fx\\speech\\ri_congrats_01.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand(
                (char*)S_FX_SPEECH_RI_CONGRATS_01_WAV_005AB60C, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 8, 35, 223, 4);
            // "bad_arab_taunt.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_BAD_ARAB_TAUNT_BIK_005A7D2C, 35, 223, 0, 0);
            // "fx\\speech\\ca_add_player_01.wav"
            UI::Credits::AppendCreditsBinkVideoWithAudioCommand(
                (char*)S_FX_SPEECH_CA_ADD_PLAYER_01_WAV_005AB5EC, 3, 0, 100);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(4, 3);
            // 17 in Italian, 16 otherwise
            int fontSizeUnk = 16;
            if (DAT_TextManagerObject.gameLanguage == Text::GL_ITALIAN) {
                fontSizeUnk = 17;
            }
            UI::Credits::AppendCreditsTextEndCommand(16, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 0);
            UI::Credits::AppendCreditsTextCommand(15, 1, fontSizeUnk, 1, 262, 238, 282, 0);
            UI::Credits::AppendCreditsTextCommand(15, 1, fontSizeUnk, 0, 260, 236, 282, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 1);
            UI::Credits::AppendCreditsSoundStreamCommand(1, 90);
            UI::Credits::AppendCreditsTextEndCommand(16, 1);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 1);
            UI::Credits::AppendCreditsTextCommand(15, 2, fontSizeUnk, 1, 262, 238, 282, 0);
            UI::Credits::AppendCreditsTextCommand(15, 2, fontSizeUnk, 0, 260, 236, 282, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 2);
            UI::Credits::AppendCreditsSoundStreamCommand(1, 90);
            UI::Credits::AppendCreditsTextEndCommand(16, 2);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 2);
            if (DAT_GameCore.currentTrailType == Game::TT_EXTREME) {
                UI::Credits::AppendCreditsTextCommand(15, 4, fontSizeUnk, 1, 262, 238, 282, 0);
                UI::Credits::AppendCreditsTextCommand(15, 4, fontSizeUnk, 0, 260, 236, 282, 0);
                UI::Credits::AppendCreditsSoundStreamCommand(3, 4);
            } else {
                UI::Credits::AppendCreditsTextCommand(15, 3, fontSizeUnk, 1, 262, 238, 282, 0);
                UI::Credits::AppendCreditsTextCommand(15, 3, fontSizeUnk, 0, 260, 236, 282, 0);
                UI::Credits::AppendCreditsSoundStreamCommand(3, 3);
            }
            // Written out too: the original has no loop here.
            UI::Credits::AppendCreditsSoundStreamCommand(8, 1);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 106, 53, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 106, 53, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(8, 2);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 331, 24, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 331, 24, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(8, 3);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 557, 53, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 557, 53, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(8, 4);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 640, 223, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 640, 223, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(8, 5);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 557, 394, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 557, 394, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(8, 6);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 332, 436, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 332, 436, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(8, 7);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 106, 394, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 106, 394, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(8, 8);
            UI::Credits::AppendCreditsImageTransitionCommand(5, 9, 35, 223, 4);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 35, 223, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsImageEndCommand(42, 0);
            UI::Credits::AppendCreditsTextEndCommand(16, 3);
            UI::Credits::AppendCreditsSegmentEndCommand();
            // Written out too: the original has no loop here.
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 106, 53, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 331, 24, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 557, 53, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 640, 223, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 557, 394, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 332, 436, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 106, 394, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            // "action_jester.bik"
            UI::Credits::AppendCreditsBinkVideoCommand(12, (char*)S_ACTION_JESTER_BIK_005AA504, 35, 223, 0, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(24, 0);
            UI::Credits::AppendCreditsClearImageCommand();
            OpenSHC::Util::Timing::TicksStartCounter();
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
        }

    }
}
}
