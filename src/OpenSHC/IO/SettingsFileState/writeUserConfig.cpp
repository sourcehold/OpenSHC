// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../SettingsFileState.func.hpp"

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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00496570
    // FUNCTION: STRONGHOLDCRUSADER 0x00496400
    void SettingsFileState::writeUserConfig()
    {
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
        FILE* _File = OS::_wfopen(configPath, TEXT(S_WB_005A5510));
#else
        FILE* _File = OS::_fopen(configPath, s_wb_005a5510);
#endif
        if (!_File) {
            return;
        }
#ifdef UNICODE
        // the texts are wide already
        OS::_fwrite(DAT_UserTextHandlerState.getTextArrayPointer(5), sizeof(WCHAR), 15, _File);
        OS::_fwrite(DAT_UserTextHandlerState.getTextArrayPointer(6), sizeof(WCHAR), 5, _File);
        OS::_fwrite(DAT_UserTextHandlerState.getTextArrayPointer(7), sizeof(WCHAR), 15, _File);
        OS::_fwrite(DAT_UserTextHandlerState.getTextArrayPointer(0), sizeof(WCHAR), 256, _File);

#else
        WCHAR _wideCharBuffer[265];

        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(
            _wideCharBuffer, DAT_UserTextHandlerState.getTextArrayPointer(5), 15);
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), 15, _File);

        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(
            _wideCharBuffer, DAT_UserTextHandlerState.getTextArrayPointer(6), 5);
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), 5, _File);

        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(
            _wideCharBuffer, DAT_UserTextHandlerState.getTextArrayPointer(7), 15);
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), 15, _File);

        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(
            _wideCharBuffer, DAT_UserTextHandlerState.getTextArrayPointer(0), 256);
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), 256, _File);

#endif
        OS::_fwrite(&DAT_GameCore.gameSpeedLevel, sizeof(DAT_GameCore.gameSpeedLevel), 1, _File);
        OS::_fwrite(&DAT_GameCore.settingBubbleHelp, sizeof(DAT_GameCore.settingBubbleHelp), 1, _File);

        OS::_fwrite(&DAT_WindowAndDirectDraw.currentGameResolution,
            sizeof(DAT_WindowAndDirectDraw.currentGameResolution), 1, _File);
        OS::_fwrite(&DAT_ViewportRenderState.viewportState.isZoomedOut,
            sizeof(DAT_ViewportRenderState.viewportState.isZoomedOut), 1, _File);
        OS::_fwrite(&DAT_ScrollingHandler.scrollSpeedSetting_0x38, sizeof(DAT_ScrollingHandler.scrollSpeedSetting_0x38),
            1, _File);

        OS::_fwrite(&DAT_SoundSystemState.isSoundEnabled, sizeof(DAT_SoundSystemState.isSoundEnabled), 1, _File);

        OS::_fwrite(&DAT_SoundSystemState.streamVolume[0], sizeof(DAT_SoundSystemState.streamVolume[0]), 1, _File);
        OS::_fwrite(&DAT_SoundSystemState.streamVolume[1], sizeof(DAT_SoundSystemState.streamVolume[1]), 1, _File);
        OS::_fwrite(&DAT_SoundSystemState.streamVolume[3], sizeof(DAT_SoundSystemState.streamVolume[3]), 1, _File);

        OS::_fwrite(&DAT_GameCore.scenarioProgress, sizeof(DAT_GameCore.scenarioProgress), 1, _File);
        OS::_fwrite(&DAT_GameCore.furthestMission, sizeof(DAT_GameCore.furthestMission), 1, _File);
        OS::_fwrite(&DAT_GameCore.unused1, sizeof(DAT_GameCore.unused1), 1, _File);
        OS::_fwrite(&DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes,
            sizeof(DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes), 1, _File);

        OS::_fwrite(&DAT_GameCore.missionDifficulty, sizeof(DAT_GameCore.missionDifficulty), 1, _File);
        OS::_fwrite(&DAT_GameCore.missionDifficulty2, sizeof(DAT_GameCore.missionDifficulty2), 1, _File);
        OS::_fwrite(&DAT_GameCore.missionDifficulty_2, sizeof(DAT_GameCore.missionDifficulty_2), 1, _File);
        OS::_fwrite(&DAT_GameCore.missionDifficulty_3, sizeof(DAT_GameCore.missionDifficulty_3), 1, _File);
        OS::_fwrite(&DAT_GameCore.missionDifficulty_1, sizeof(DAT_GameCore.missionDifficulty_1), 1, _File);
        OS::_fwrite(&DAT_GameCore.missionDifficulty_0, sizeof(DAT_GameCore.missionDifficulty_0), 1, _File);

        OS::_fwrite(&DAT_MouseState.cursorType, sizeof(DAT_MouseState.cursorType), 1, _File);

#ifdef UNICODE
        OS::_fwrite(DAT_GameSynchronyState.recentIPAddresses, sizeof(WCHAR),
            sizeof(DAT_GameSynchronyState.recentIPAddresses) / sizeof(WCHAR), _File);

#else
        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(_wideCharBuffer,
            DAT_GameSynchronyState.recentIPAddresses[0], sizeof(DAT_GameSynchronyState.recentIPAddresses[0]));
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), sizeof(DAT_GameSynchronyState.recentIPAddresses[0]), _File);

        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(_wideCharBuffer,
            DAT_GameSynchronyState.recentIPAddresses[1], sizeof(DAT_GameSynchronyState.recentIPAddresses[1]));
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), sizeof(DAT_GameSynchronyState.recentIPAddresses[1]), _File);

        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(_wideCharBuffer,
            DAT_GameSynchronyState.recentIPAddresses[2], sizeof(DAT_GameSynchronyState.recentIPAddresses[2]));
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), sizeof(DAT_GameSynchronyState.recentIPAddresses[2]), _File);

        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(_wideCharBuffer,
            DAT_GameSynchronyState.recentIPAddresses[3], sizeof(DAT_GameSynchronyState.recentIPAddresses[3]));
        OS::_fwrite(_wideCharBuffer, sizeof(WCHAR), sizeof(DAT_GameSynchronyState.recentIPAddresses[3]), _File);

#endif
        OS::_fwrite(
            &DAT_GameCore.furthestSkirmishTrailMission, sizeof(DAT_GameCore.furthestSkirmishTrailMission), 1, _File);

        OS::_fwrite(&DAT_GameCore.lordIcon, sizeof(DAT_GameCore.lordIcon), 1, _File);

        OS::_fwrite(&DAT_GameCore.skirmishTrailProgress, sizeof(DAT_GameCore.skirmishTrailProgress), 1, _File);

        OS::_fwrite(&DAT_GameCore.selectedLordType, sizeof(DAT_GameCore.selectedLordType), 1, _File);

        OS::_fwrite(&DAT_GameCore.skirmishTrailYearReached, sizeof(DAT_GameCore.skirmishTrailYearReached), 1, _File);

        OS::_fwrite(DAT_GameCore.skirmishTrailMonthsTakenOrChicken,
            sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken[0]),
            sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken)
                / sizeof(DAT_GameCore.skirmishTrailMonthsTakenOrChicken[0]),
            _File);

        OS::_fwrite(&DAT_GameCore.genieVoiceActive, sizeof(DAT_GameCore.genieVoiceActive), 1, _File);

        OS::_fwrite(
            &DAT_GameCore.furthestWarchestTrailMission, sizeof(DAT_GameCore.furthestWarchestTrailMission), 1, _File);
        OS::_fwrite(&DAT_GameCore.warchestTrailProgress, sizeof(DAT_GameCore.warchestTrailProgress), 1, _File);
        OS::_fwrite(&DAT_GameCore.warchestTrailYearReached, sizeof(DAT_GameCore.warchestTrailYearReached), 1, _File);
        OS::_fwrite(DAT_GameCore.warchestTrailMonthsTakenOrChicken,
            sizeof(DAT_GameCore.warchestTrailMonthsTakenOrChicken[0]), 30, _File);

        OS::_fwrite(
            &DAT_GameCore.furthestExtremeTrailMission, sizeof(DAT_GameCore.furthestExtremeTrailMission), 1, _File);
        OS::_fwrite(&DAT_GameCore.extremeTrailProgress, sizeof(DAT_GameCore.extremeTrailProgress), 1, _File);
        OS::_fwrite(&DAT_GameCore.extremeTrailYearReached, sizeof(DAT_GameCore.extremeTrailYearReached), 1, _File);
        OS::_fwrite(DAT_GameCore.extremeTrailMonthsTakenOrChicken,
            sizeof(DAT_GameCore.extremeTrailMonthsTakenOrChicken[0]), 30, _File);

        OS::_fwrite(&DAT_GameCore.tacticalPowersDisplayFlag, sizeof(DAT_GameCore.tacticalPowersDisplayFlag), 1, _File);
        OS::_fwrite(&DAT_GameCore.unusedOption1, sizeof(DAT_GameCore.unusedOption1), 1, _File);
        OS::_fwrite(&DAT_WindowAndDirectDraw.currentGameResolution,
            sizeof(DAT_WindowAndDirectDraw.currentGameResolution), 1, _File);

        OS::_fclose(_File);
    }

}
}
