// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../ProgressBarBox.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuModals/ProgressBarBox.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuOptionsAction.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/INT_00b95b64.hpp"
#include "OpenSHC/Globals/INT_00b960e4.hpp"

#ifdef UNICODE
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#endif

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00495210
        // FUNCTION: STRONGHOLDCRUSADER 0x004950B0
        void ProgressBarBox::MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic(int button)
        {
            // in multiplayer only while saveRelated is not set
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                && DAT_GameSynchronyState.isSaveInProgress) {
                return;
            }
            // The original copies the name and appends the extension inline, so the macros are used here.
            TCHAR fileName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
            switch (DAT_MenuTextInputState.DAT_MenuOptionsActionParameter) {
            case OpenSHC::UI::Enums::MOA_SAVING:
            case OpenSHC::UI::Enums::MOA_AUTO_SAVING:
                DAT_UserTextHandlerState.allowUserTextInput = 0;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_TWO__FILTER_A);
                DAT_UserTextHandlerState.allowUserTextInput = 1;
                if (DAT_MenuTextInputState.DAT_ArrayOfMapU3EndInt2) {
                    _tcscpy(fileName, DAT_UserTextHandlerState.getCurrentText());
                    // ".tmp"
                    _tcscat(fileName, TEXT(S__TMP_005A75A8));
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                } else if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES
                    || DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_UNUSED_CREATE_SIEGE) {
                    _tcscpy(fileName, DAT_UserTextHandlerState.getCurrentText());
                    // ".map"
                    _tcscat(fileName, TEXT(S__MAP_005A2294));
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                } else if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                    || DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    _tcscpy(fileName, DAT_UserTextHandlerState.getCurrentText());
                    // ".sav"
                    _tcscat(fileName, TEXT(S__SAV_005A75A0));
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                } else if (DAT_GameSynchronyState.isHost) {
                    // host and client save under the same name
                    _tcscpy(fileName, DAT_GameSynchronyState.shortMapName);
                    // ".msv"
                    _tcscat(fileName, TEXT(S__MSV_005A7498));
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                } else {
                    _tcscpy(fileName, DAT_GameSynchronyState.shortMapName);
                    // ".msv"
                    _tcscat(fileName, TEXT(S__MSV_005A7498));
#ifdef UNICODE
                    // the language versions keep the client's copy of the host's code apart
                    _ReadWriteBarrier();
#endif
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                }
                DAT_UserTextHandlerState.allowUserTextInput = 0;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_NINE__FILTER_B);
                DAT_UserTextHandlerState.allowUserTextInput = 1;
                DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_GENERAL_SAVING);
                FilePackagerObj.loadAndSaveBarFunc = OpenSHC::UI::MenuModals::ProgressBarBox::RenderLoadAndSaveBar;
                FilePackagerObj.writeMapOrSaveFile(DAT_MapDefinedData.MapSectionAddressArray);
                INT_00b95b64 = 1;
                DAT_WallAndPitchState.countdown = 0;
                DAT_MenuTextInputState.field_0xa4 = 1;
                if ((DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY)
                    || (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER)) {
                    DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                }
                if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES) {
                    DAT_ResourceManager.loadMapHeaders(FALSE);
                }
                break;
            case OpenSHC::UI::Enums::MOA_LOADING: {
                int const index = DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex
                    + DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                DAT_VideoBikQueue.storedMessages_0x924 = 0;
                DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_UNUSED_CREATE_SIEGE) {
                    _tcscpy(fileName,
                        DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[index]));
                    DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(OpenSHC::Text::TAIT_TWO__FILTER_A, fileName);
                    // ".tmp"
                    _tcscat(fileName, TEXT(S__TMP_005A75A8));
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                } else if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_CUSTOM_SCENARIOS) {
                    // in multiplayer only while saveRelated is not set
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        if (DAT_GameSynchronyState.isHost) {
                            _tcscpy(fileName, DAT_GameSynchronyState.shortMapName);
                            DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(
                                OpenSHC::Text::TAIT_TWO__FILTER_A, fileName);
                            // ".msv"
                            _tcscat(fileName, TEXT(S__MSV_005A7498));
                        } else {
                            _tcscpy(fileName, DAT_GameSynchronyState.shortMapName);
                            DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(
                                OpenSHC::Text::TAIT_TWO__FILTER_A, fileName);
                            // ".msv"
                            _tcscat(fileName, TEXT(S__MSV_005A7498));
                        }
                        DAT_TileMapState.setupAllMapSections();
                    } else {
                        _tcscpy(fileName,
                            DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[index]));
                        DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(
                            OpenSHC::Text::TAIT_TWO__FILTER_A, fileName);
                        // ".sav"
                        _tcscat(fileName, TEXT(S__SAV_005A75A0));
                    }
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                } else {
                    _tcscpy(fileName,
                        DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[index]));
                    DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(OpenSHC::Text::TAIT_TWO__FILTER_A, fileName);
                    // ".map"
                    _tcscat(fileName, TEXT(S__MAP_005A2294));
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                }
                DAT_SoundSystemState.streamFlagsAndLoopCount[OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_2] = 0;
                DAT_SoundSystemState.streamFlagsAndLoopCount[OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_1] = 0;
                DAT_SoundSystemState.endSoundStream(OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_1);
                DAT_SoundSystemState.endSoundStream(OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_2);
                DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_GENERAL_LOADING);
                FilePackagerObj.loadAndSaveBarFunc = OpenSHC::UI::MenuModals::ProgressBarBox::RenderLoadAndSaveBar;
                FilePackagerObj.readMapOrSavFile(DAT_MapDefinedData.MapSectionAddressArray);
                INT_00b95b64 = 1;
                DAT_GameCore.isBinkVideoPlaying = FALSE;
                DAT_BuildingsState.DAT_IsBuildingOrPeasantBinkPlaying = FALSE;
                DAT_BinkControlState.stopAllBinkPlayback();
                DAT_SoundSystemState.pendingMusicID = -1;
                DAT_SoundSystemState.fadeOutMusic();
                if (DAT_SoundSystemState.playingMusicID < 0) {
                    DAT_SoundSystemState.playingMusicID = 0;
                }
                DAT_SoundSystemState.setupVolumeAndSoundID(
                    (OpenSHC::DE::SHCDE::eMusicIDs)(DAT_SoundSystemState.playingMusicID));
                DAT_TileMapState.prepareMap();
                DAT_VideoBikQueue.playNextStoredBinkVideo();
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                DAT_MenuTextInputState.dialogResult = 1;
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 0);
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_PLAYER_INFO_ON_HOVER, 0);
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_WIN_DEFEAT_WINDOW, 0);
                if (DAT_MenuModalComposition2.activeModalDialogID == OpenSHC::UI::Enums::MMT_DISPLAY_AI_LORD_MESSAGE) {
                    DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                }
                DAT_UnitsState.lastSelectedUnitID = 0;
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.clearSelectionCountsAndPlayerIDs();
                if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_UNUSED_CREATE_SIEGE) {
                    if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_CUSTOM_SCENARIOS) {
                        // in multiplayer only while saveRelated is not set
                        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                            && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                            DAT_GameCore.gameMode_2 = OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER;
                            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_WAIT_FOR_PLAYERS_AFTER_LOAD, 0);
                        } else {
                            int const soundID = DAT_SoundSystemState.pendingMusicID;
                            DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = OpenSHC::UI::Enums::BASMTT_HUNTERSHUT;
                            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                            if (soundID > 0) {
                                DAT_SoundSystemState.pendingMusicID = soundID;
                            }
                            for (int i = 0; i < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++i) {
                                DAT_GameSynchronyState.currentPlayerFullIDArray[i] = -1;
                            }
                            if (DAT_GameSynchronyState.currentPlayerSlotID == 0) {
                                DAT_GameSynchronyState.currentPlayerSlotID = 1;
                            }
                            DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                = 1;
                            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                                DAT_GameCore.lordIcons[1] = DAT_GameCore.lordIcon;
                                if (DAT_GameCore.lordIcon >= 2) {
                                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_AIV_HASH);
                                }
                            }
                        }
                    } else {
                        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES, 0);
                        for (int i = 0; i < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++i) {
                            DAT_GameSynchronyState.currentPlayerFullIDArray[i] = -1;
                        }
                        if (DAT_GameSynchronyState.currentPlayerSlotID == 0) {
                            DAT_GameSynchronyState.currentPlayerSlotID = 1;
                        }
                        DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.currentPlayerSlotID] = 1;
                        INT_00b960e4 = 1;
                        DAT_GameCore.gameMode_2 = OpenSHC::Game::GM_EDITOR;
                        for (int i = 1; i < countof(DAT_GameState.playerDataArray); ++i) {
                            DAT_GameState.playerDataArray[i].gameEndState = 0;
                        }
                    }
                }
                break;
            }
            }
            DAT_MouseState.resetMouseButtonStates();
        }

    }
}
}
