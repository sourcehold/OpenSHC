// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../GameStartEnterName.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/UI/MenuViews/MainMenu.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuView_TriggerPrepare.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004407A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00440560
        void GameStartEnterName::MenuView_GameStartEnterName_Prepare()
        {
            // the original reads the local time and drops it
            __time64_t now;
            OpenSHC::OS::__time64(&now);
            OpenSHC::OS::_localtime(&now);
#ifndef OPENSHC_LOCALIZED
            // the lord's name, spoken when the game has a recording of it, otherwise the start-game line (the
            // language versions say neither)
            char lordName[250];
            strcpy(lordName, DAT_UserTextHandlerState.getTextArrayPointer(0));
            BOOLEnum named = FALSE;
            for (int lord = 0; lord < countof(DAT_SpeechDefinedData.LordNameToCall); ++lord) {
                if (DAT_LowLevelMemory.isLordNameCallable(lordName, DAT_SpeechDefinedData.LordNameToCall[lord].name)) {
                    DAT_SoundSystemState.playSoundOnSpeechStream1(DAT_SpeechDefinedData.LordNameToCall[lord].source, 1);
                    named = TRUE;
                    break;
                }
            }
            if (!named) {
                DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_GENERAL_STARTGAME);
            }
#endif
            // a name already entered: straight on to the main menu
            if (_tcslen(DAT_UserTextHandlerState.getTextArrayPointer(0)) != 0) {
                DAT_GameCore.isNameEntryActive = TRUE;
                DAT_GameCore.nameEntryStartTime = timeGetTime();
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                DAT_GameCore.processMenuViewSwitch();
                OpenSHC::UI::MenuViews::MainMenu::MenuView_MainMenu_Prepare();
                OpenSHC::UI::MenuViews::MainMenu::MenuView_MainMenu_DoInitial();
                OpenSHC::UI::MenuViews::MainMenu::MenuView_MainMenu_DoEveryFrame();
                DAT_UIDragDropDefinedData.MenuView_TriggerInitial = FALSE;
                DAT_MenuView_TriggerPrepare = FALSE;
                return;
            }
            // otherwise the name entry dialog, filled in with "Lord Crusader"
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_combat3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat3_tgx_005a2134);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            DAT_GameCore.isNameEntryActive = FALSE;
            DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_ZERO);
            // "Lord Crusader"
            DAT_UserTextHandlerState.copyIntoTextArray(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 48));
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ENTER_TITLE_ON_GAME_START, FALSE);
        }

    }
}
}
