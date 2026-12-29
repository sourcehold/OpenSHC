// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../SettingsFileState.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00495B90
    // FUNCTION: STRONGHOLDCRUSADER 0x00495A30
    void SettingsFileState::readUserConfig()
    {
        DAT_GameCore.missionDifficulty = 1;
        DAT_GameCore.missionDifficulty2 = 1;
        DAT_GameCore.missionDifficulty_2 = 1;
        DAT_GameCore.missionDifficulty_3 = 1;
        DAT_GameCore.missionDifficulty_1 = 1;
        DAT_GameCore.missionDifficulty_0 = 1;

#ifdef UNICODE
        // every character of the four addresses cleared one by one
        for (int address = 0; address < 4; ++address) {
            for (int i = 0; i < 20; ++i) {
                DAT_GameSynchronyState.recentIPAddresses[address][i] = 0;
            }
        }
#else
        OS::_memset(DAT_GameSynchronyState.recentIPAddresses, 0, sizeof(DAT_GameSynchronyState.recentIPAddresses));
#endif

        DAT_GameCore.furthestSkirmishTrailMission = 0;
        DAT_GameCore.furthestWarchestTrailMission = 0;
        DAT_GameCore.furthestExtremeTrailMission = 0;

        DAT_GameCore.skirmishTrailProgress = 0;
        DAT_GameCore.warchestTrailProgress = 0;
        DAT_GameCore.extremeTrailProgress = 0;

        DAT_GameCore.lordIcon = 2;
        DAT_GameCore.selectedLordType = 0;

        DAT_GameCore.genieVoiceActive = TRUE;
        DAT_GameCore.tacticalPowersDisplayFlag = 0;
        DAT_GameCore.unusedOption1 = 0;

        DAT_GameCore.skirmishTrailYearReached = 13200;
        DAT_GameCore.warchestTrailYearReached = 13560;
        DAT_GameCore.extremeTrailYearReached = 13920;

        for (int i = 0; i < sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken)
                / sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken[0]);
            ++i) {
            DAT_GameCore.skirmishTrailMonthsTakenOrChicken[i] = -1;
        }

        for (int i = 0; i < 30; ++i) {
            DAT_GameCore.warchestTrailMonthsTakenOrChicken[i] = -1;
        }

        for (int i = 0; i < 20; ++i) {
            DAT_GameCore.extremeTrailMonthsTakenOrChicken[i] = -1;
        }

        TCHAR configPath[1000];
        // NOTE: Requires direct, non-resolved call due to copy elision.
        _tcscpy(configPath, DAT_ResourceManager.paths_getDocumentsFolderString(true).c_str());
#ifdef OPENSHC_EXTREME
        // Crusader Extreme keeps its settings apart from the original's
        _tcscat(configPath, TEXT(S_CRUSADEREXTREME_CFG_005A75F4));
#elif defined(UNICODE)
        _tcscat(configPath, TEXT(S_CRUSADER_CFG_005A75BC));
#else
        strcat(configPath, s_crusader_cfg_005a75bc);
#endif
#ifdef UNICODE
        FILE* _File = OS::_wfopen(configPath, TEXT(S_RB_005A4E18));
#else
        FILE* _File = OS::_fopen(configPath, s_rb_005a4e18);
#endif

        unsigned int configVersionUnk = 0xffffffff;

        // NOTE: Weird stack sizes. No idea if this were truly the sizes or if something is missing here, but the
        // function fits.
        WCHAR wideCharBuffer[266];
#ifdef UNICODE
        WCHAR charBuffer[512];
#else
        char charBuffer[512];
#endif
        if (_File) {
            OS::_fseek(_File, 0, FILE_END);
            long _fileLength = OS::_ftell(_File);
            OS::_fseek(_File, 0, FILE_BEGIN);

#ifdef UNICODE
            char multiByteBuffer[268];
            if (_fileLength < 1000) {

                memset(multiByteBuffer, 0, 20);
                OS::_fread(multiByteBuffer, sizeof(char), 15, _File);
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideCharBuffer, multiByteBuffer, 15);
                DAT_UserTextHandlerState.resetToTextIndex(5);
                DAT_UserTextHandlerState.copyIntoTextArray(wideCharBuffer);

                memset(multiByteBuffer, 0, 20);
                OS::_fread(multiByteBuffer, sizeof(char), 5, _File);
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideCharBuffer, multiByteBuffer, 5);
                DAT_UserTextHandlerState.resetToTextIndex(6);
                DAT_UserTextHandlerState.copyIntoTextArray(wideCharBuffer);

                memset(multiByteBuffer, 0, 20);
                OS::_fread(multiByteBuffer, sizeof(char), 15, _File);
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideCharBuffer, multiByteBuffer, 15);
                DAT_UserTextHandlerState.resetToTextIndex(7);
                DAT_UserTextHandlerState.copyIntoTextArray(wideCharBuffer);

                memset(multiByteBuffer, 0, 20);
                OS::_fread(multiByteBuffer, sizeof(char), 256, _File);
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideCharBuffer, multiByteBuffer, 256);
                DAT_UserTextHandlerState.resetToTextIndex(0);

                DAT_UserTextHandlerState.copyIntoTextArray(wideCharBuffer);
            } else {

                memset(charBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(charBuffer, sizeof(WCHAR), 15, _File);
                DAT_UserTextHandlerState.resetToTextIndex(5);
                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);

                memset(charBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(charBuffer, sizeof(WCHAR), 5, _File);
                DAT_UserTextHandlerState.resetToTextIndex(6);
                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);

                memset(charBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(charBuffer, sizeof(WCHAR), 15, _File);
                DAT_UserTextHandlerState.resetToTextIndex(7);
                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);

                memset(charBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(charBuffer, sizeof(WCHAR), 256, _File);
                DAT_UserTextHandlerState.resetToTextIndex(0);

                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);
            }

#else
            char multiByteBuffer[268];
            if (_fileLength < 1000) {

                memset(charBuffer, 0, 20);
                OS::_fread(charBuffer, sizeof(char), 15, _File);
                DAT_UserTextHandlerState.resetToTextIndex(5);
                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);

                memset(charBuffer, 0, 20);
                OS::_fread(charBuffer, sizeof(char), 5, _File);
                DAT_UserTextHandlerState.resetToTextIndex(6);
                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);

                memset(charBuffer, 0, 20);
                OS::_fread(charBuffer, sizeof(char), 15, _File);
                DAT_UserTextHandlerState.resetToTextIndex(7);
                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);

                memset(charBuffer, 0, 20);
                OS::_fread(charBuffer, sizeof(char), 256, _File);
                DAT_UserTextHandlerState.resetToTextIndex(0);

                DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);
            } else {

                memset(wideCharBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(wideCharBuffer, sizeof(WCHAR), 15, _File);
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(multiByteBuffer, wideCharBuffer, 15);
                DAT_UserTextHandlerState.resetToTextIndex(5);
                DAT_UserTextHandlerState.copyIntoTextArray(multiByteBuffer);

                memset(wideCharBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(wideCharBuffer, sizeof(WCHAR), 5, _File);
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(multiByteBuffer, wideCharBuffer, 5);
                DAT_UserTextHandlerState.resetToTextIndex(6);
                DAT_UserTextHandlerState.copyIntoTextArray(multiByteBuffer);

                memset(wideCharBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(wideCharBuffer, sizeof(WCHAR), 15, _File);
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(multiByteBuffer, wideCharBuffer, 15);
                DAT_UserTextHandlerState.resetToTextIndex(7);
                DAT_UserTextHandlerState.copyIntoTextArray(multiByteBuffer);

                memset(wideCharBuffer, 0, 20 * sizeof(WCHAR));
                OS::_fread(wideCharBuffer, sizeof(WCHAR), 256, _File);
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(multiByteBuffer, wideCharBuffer, 256);
                DAT_UserTextHandlerState.resetToTextIndex(0);

                DAT_UserTextHandlerState.copyIntoTextArray(multiByteBuffer);
            }

#endif
            OS::_fread(&DAT_GameCore.gameSpeedLevel, sizeof(DAT_GameCore.gameSpeedLevel), 1, _File);

            OS::_fread(&DAT_GameCore.settingBubbleHelp, sizeof(DAT_GameCore.settingBubbleHelp), 1, _File);
            OS::_fread(&configVersionUnk, sizeof(configVersionUnk), 1, _File);
            OS::_fread(&DAT_ViewportRenderState.viewportState.isZoomedOut,
                sizeof(DAT_ViewportRenderState.viewportState.isZoomedOut), 1, _File);
            OS::_fread(&DAT_ScrollingHandler.scrollSpeedSetting_0x38,
                sizeof(DAT_ScrollingHandler.scrollSpeedSetting_0x38), 1, _File);

            OS::_fread(&DAT_SoundSystemState.isSoundEnabled, sizeof(DAT_SoundSystemState.isSoundEnabled), 1, _File);
            OS::_fread(&DAT_SoundSystemState.streamVolume[0], sizeof(DAT_SoundSystemState.streamVolume[0]), 1, _File);
            OS::_fread(&DAT_SoundSystemState.streamVolume[1], sizeof(DAT_SoundSystemState.streamVolume[1]), 1, _File);
            OS::_fread(&DAT_SoundSystemState.streamVolume[3], sizeof(DAT_SoundSystemState.streamVolume[3]), 1, _File);
            DAT_SoundSystemState.streamVolume[4] = DAT_SoundSystemState.streamVolume[3];
            DAT_SoundSystemState.sampleVolume = DAT_SoundSystemState.streamVolume[3];

            OS::_fread(&DAT_GameCore.scenarioProgress, sizeof(DAT_GameCore.scenarioProgress), 1, _File);
            OS::_fread(&DAT_GameCore.furthestMission, sizeof(DAT_GameCore.furthestMission), 1, _File);

            OS::_fread(&DAT_GameCore.unused1, sizeof(DAT_GameCore.unused1), 1, _File);

            OS::_fread(&DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes,
                sizeof(DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes), 1, _File);

            OS::_fread(&DAT_GameCore.missionDifficulty, sizeof(DAT_GameCore.missionDifficulty), 1, _File);

            OS::_fread(&DAT_GameCore.missionDifficulty2, sizeof(DAT_GameCore.missionDifficulty2), 1, _File);
            OS::_fread(&DAT_GameCore.missionDifficulty_2, sizeof(DAT_GameCore.missionDifficulty_2), 1, _File);
            OS::_fread(&DAT_GameCore.missionDifficulty_3, sizeof(DAT_GameCore.missionDifficulty_3), 1, _File);
            OS::_fread(&DAT_GameCore.missionDifficulty_1, sizeof(DAT_GameCore.missionDifficulty_1), 1, _File);
            OS::_fread(&DAT_GameCore.missionDifficulty_0, sizeof(DAT_GameCore.missionDifficulty_0), 1, _File);

            OS::_fread(&DAT_MouseState.cursorType, sizeof(DAT_MouseState.cursorType), 1, _File);

#ifdef UNICODE
            if (_fileLength < 1000) {
                char ipAddressesMultiByte[4][20];

                OS::_fread(ipAddressesMultiByte, 1, sizeof(ipAddressesMultiByte), _File);
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(DAT_GameSynchronyState.recentIPAddresses[0],
                    ipAddressesMultiByte[0], sizeof(ipAddressesMultiByte[0]));
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(DAT_GameSynchronyState.recentIPAddresses[1],
                    ipAddressesMultiByte[1], sizeof(ipAddressesMultiByte[1]));
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(DAT_GameSynchronyState.recentIPAddresses[2],
                    ipAddressesMultiByte[2], sizeof(ipAddressesMultiByte[2]));
                DAT_WideCharMultiByteState.multiByteToWideCharWithSize(DAT_GameSynchronyState.recentIPAddresses[3],
                    ipAddressesMultiByte[3], sizeof(ipAddressesMultiByte[3]));
            } else {
                OS::_fread(DAT_GameSynchronyState.recentIPAddresses, sizeof(WCHAR),
                    sizeof(DAT_GameSynchronyState.recentIPAddresses) / sizeof(WCHAR), _File);
            }

#else
            if (_fileLength < 1000) {
                OS::_fread(DAT_GameSynchronyState.recentIPAddresses, 1,
                    sizeof(DAT_GameSynchronyState.recentIPAddresses), _File);
            } else {
                WCHAR ipRelatedArrayWideChar[4][20];

                OS::_fread(
                    ipRelatedArrayWideChar, sizeof(WCHAR), sizeof(ipRelatedArrayWideChar) / sizeof(WCHAR), _File);
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.recentIPAddresses[0],
                    ipRelatedArrayWideChar[0], sizeof(DAT_GameSynchronyState.recentIPAddresses[0]));
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.recentIPAddresses[1],
                    ipRelatedArrayWideChar[1], sizeof(DAT_GameSynchronyState.recentIPAddresses[1]));
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.recentIPAddresses[2],
                    ipRelatedArrayWideChar[2], sizeof(DAT_GameSynchronyState.recentIPAddresses[2]));
                DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.recentIPAddresses[3],
                    ipRelatedArrayWideChar[3], sizeof(DAT_GameSynchronyState.recentIPAddresses[3]));
            }

#endif
            OS::_fread(&DAT_GameCore.furthestSkirmishTrailMission, sizeof(DAT_GameCore.furthestSkirmishTrailMission), 1,
                _File);

            OS::_fread(&DAT_GameCore.lordIcon, sizeof(DAT_GameCore.lordIcon), 1, _File);
            if (DAT_GameCore.lordIcon < 2) {
                DAT_GameCore.lordIcon = 2;
            }

            OS::_fread(&DAT_GameCore.skirmishTrailProgress, sizeof(DAT_GameCore.skirmishTrailProgress), 1, _File);
            OS::_fread(&DAT_GameCore.selectedLordType, sizeof(DAT_GameCore.selectedLordType), 1, _File);
            OS::_fread(&DAT_GameCore.skirmishTrailYearReached, sizeof(DAT_GameCore.skirmishTrailYearReached), 1, _File);

            OS::_fread(DAT_GameCore.skirmishTrailMonthsTakenOrChicken,
                sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken[0]),
                sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken)
                    / sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken[0]),
                _File);

            OS::_fread(&DAT_GameCore.genieVoiceActive, sizeof(DAT_GameCore.genieVoiceActive), 1, _File);

            OS::_fread(&DAT_GameCore.furthestWarchestTrailMission, sizeof(DAT_GameCore.furthestWarchestTrailMission), 1,
                _File);
            OS::_fread(&DAT_GameCore.warchestTrailProgress, sizeof(DAT_GameCore.warchestTrailProgress), 1, _File);
            OS::_fread(&DAT_GameCore.warchestTrailYearReached, sizeof(DAT_GameCore.warchestTrailYearReached), 1, _File);
            OS::_fread(DAT_GameCore.warchestTrailMonthsTakenOrChicken,
                sizeof(DAT_GameCore.warchestTrailMonthsTakenOrChicken[0]), 30, _File);

            OS::_fread(
                &DAT_GameCore.furthestExtremeTrailMission, sizeof(DAT_GameCore.furthestExtremeTrailMission), 1, _File);
            OS::_fread(&DAT_GameCore.extremeTrailProgress, sizeof(DAT_GameCore.extremeTrailProgress), 1, _File);
            OS::_fread(&DAT_GameCore.extremeTrailYearReached, sizeof(DAT_GameCore.extremeTrailYearReached), 1, _File);
            OS::_fread(DAT_GameCore.extremeTrailMonthsTakenOrChicken,
                sizeof(DAT_GameCore.extremeTrailMonthsTakenOrChicken[0]), 30, _File);

            OS::_fread(
                &DAT_GameCore.tacticalPowersDisplayFlag, sizeof(DAT_GameCore.tacticalPowersDisplayFlag), 1, _File);
            OS::_fread(&DAT_GameCore.unusedOption1, sizeof(DAT_GameCore.unusedOption1), 1, _File);

            OS::_fread(&DAT_WindowAndDirectDraw.currentGameResolution,
                sizeof(DAT_WindowAndDirectDraw.currentGameResolution), 1, _File);

            OS::_fclose(_File);
            DAT_SoundSystemState.streamVolume[2] = DAT_SoundSystemState.streamVolume[1];
        } else {
            OS::_memset(charBuffer, 0, 256);

            DAT_UserTextHandlerState.resetToTextIndex(5);
            DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);
            DAT_UserTextHandlerState.resetToTextIndex(6);
            DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);
            DAT_UserTextHandlerState.resetToTextIndex(7);
            DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);
            DAT_UserTextHandlerState.resetToTextIndex(0);
            DAT_UserTextHandlerState.copyIntoTextArray(charBuffer);

            DAT_SoundSystemState.streamVolume[2] = 80;
            DAT_SoundSystemState.streamVolume[1] = 80;
            DAT_SoundSystemState.streamVolume[0] = 90;
            DAT_SoundSystemState.streamVolume[3] = 85;
            DAT_SoundSystemState.streamVolume[4] = 85;
            DAT_SoundSystemState.sampleVolume = 100;

            DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes = 10;
            DAT_MouseState.cursorType = 0;
            DAT_SoundSystemState.isSoundEnabled = 1;
        }
        DAT_GameCore.unusedOption1 = 0;
        DAT_UserTextHandlerState.resetToTextIndex(9);
        DAT_ViewportRenderState.viewportState.isZoomedOut = 0;
        DAT_GameCore.recomputeTrailMissionStartDates(0);
    }

}
}
